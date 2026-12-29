// SPDX-License-Identifier: GPL-3.0-or-later
// Black-box tests for the actual loadable clock. The reference does not
// include any production source, and the test host can use libc and libm.
#include "reference.hpp"
#include <infiltratr/temporal_clock_resource.h>
#include <array>
#include <atomic>
#include <cstring>
#include <dlfcn.h>
#include <memory>
#include <thread>
#include <vector>

namespace {
using ref::Time;
using ref::second;
using ref::day;
using Module=InfiltratrTemporalClockModule;
using Provider=InfiltratrTemporalClockProvider;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"line %d failed %s\n", __LINE__,#x); std::exit(1); } } while (false)

struct Test {
    const Module *m;
    const Provider *p;
    unsigned labels{}, timers{}, buffers{}, regressions{};

    bool matches(Time t,double lat,double lon,bool fine,bool vertical,
                 const std::string &expected,int offset=39600) const
    {
        char b[96]{};
        std::size_t n=SIZE_MAX;
        return infiltratr_temporal_clock_format(m,vertical?"hi_IN":"en_AU",t,offset,
                   fine,vertical,lat,lon,b,sizeof b,&n)
               && n==expected.size() && b[n]=='\0' && b==expected;
    }

    void check_labels(Time t,double lat,double lon,const ref::Value &v)
    {
        for (bool fine:{false,true}) for (bool vertical:{false,true}) {
            const auto expected=v.display(fine,vertical);
            if (!matches(t,lat,lon,fine,vertical,expected,vertical?-43200:39600)) {
                std::fprintf(stderr,"At %lld (%.8f, %.8f), expected %s\n",
                    static_cast<long long>(t),lat,lon,expected.c_str());
                std::exit(1);
            }
            ++labels;
        }
    }

    void storage(Time t,double lat,double lon)
    {
        const ref::Value v(t,lat,lon);
        for (bool fine:{false,true}) for (bool vertical:{false,true}) {
            const auto expected=v.display(fine,vertical);
            for (std::size_t cap=0; cap<=expected.size()+1; ++cap) for (bool direct:{false,true}) {
                std::array<char,96> b;
                b.fill('X');
                const auto original=b;
                std::size_t n=777;
                const bool ok=direct
                  ? p->format(p,nullptr,t,0,fine,vertical,lat,lon,b.data(),cap,&n)
                  : infiltratr_temporal_clock_format(m,nullptr,t,0,fine,vertical,lat,lon,b.data(),cap,&n);
                if (cap<=expected.size()) {
                    CHECK(!ok && n==777 && b==original);
                    ++buffers;
                } else {
                    CHECK(ok && n==expected.size() && expected==b.data());
                    CHECK(!std::memcmp(b.data()+cap,original.data()+cap,b.size()-cap));
                }
            }
        }
    }

    void basic()
    {
        const auto *info=infiltratr_temporal_clock_module_metadata(m);
        CHECK(info && !std::strcmp(info->id,ref::id) && !std::strcmp(info->name,ref::name));
        CHECK(info->supports_seconds==!ref::location && info->requires_latitude==ref::location);
        CHECK(info->requires_longitude==ref::location && p && !std::strcmp(p->clock_id,ref::id));
        storage(0,0,0); storage(ref::epoch,90,0); storage(-1,-36.4,145.4);
        char b[96]="untouched";
        std::size_t n=888;
        std::uint32_t ms=777;
        CHECK(!p->format(p,nullptr,0,0,false,false,0,0,nullptr,32,&n));
        CHECK(!p->next_tick(p,0,0,false,0,0,nullptr));
        CHECK(!p->next_tick(nullptr,0,0,false,0,0,&ms));
        CHECK(!p->format(nullptr,nullptr,0,0,false,false,0,0,b,sizeof b,&n));
        CHECK(!p->format(p,nullptr,0,0,false,false,NAN,0,b,sizeof b,&n));
        CHECK(!p->next_tick(p,0,0,false,0,INFINITY,&ms));
        CHECK(!p->next_tick(p,ref::last,0,true,0,0,&ms));
        CHECK(ms==777 && n==888 && !std::strcmp(b,"untouched"));
        CHECK(p->format(p,nullptr,0,0,false,false,0,0,b,sizeof b,nullptr));
        CHECK(ref::Value(0,0,0).display(false,false)==b);
        std::atomic<bool> good{true};
        std::vector<std::thread> workers;
        for (int i=0;i<8;i++) workers.emplace_back([&,i]{
            const auto t=ref::epoch+(i-4)*day;
            const double lon=45*i-180;
            const auto text=ref::Value(t,35,lon).display(i&1,i&2);
            std::uint32_t want=0;
            if (!p->next_tick(p,t,0,i&1,35,lon,&want)) good=false;
            for (int k=0;k<4096;++k) {
                std::uint32_t delay=0;
                if (!matches(t,35,lon,i&1,i&2,text,k) ||
                    !p->next_tick(p,t,k,i&1,35,lon,&delay) || delay!=want) good=false;
            }
        });
        for (auto &worker:workers) worker.join();
        CHECK(good);
    }
    void sample(Time t,double lat,double lon)
    {
        const ref::Value v(t,lat,lon);
        check_labels(t,lat,lon,v);
        for (bool fine:{false,true}) {
            std::uint32_t ms=777;
            const auto want=(v.change+999)/1000;
            const bool available=t<=ref::last-want*1000;
            const bool ok=infiltratr_temporal_clock_next_tick(m,t,39600,fine,lat,lon,&ms);
            if (ok!=available || ms!=(available ? want : 777)) {
                std::fprintf(stderr,"At %lld %.9f %.9f expected %lld ms got %u\n",
                    static_cast<long long>(t),lat,lon,static_cast<long long>(want),ms);
                std::exit(1);
            }
            if (ok && v.age>=0) {
                const auto end=t+ms*Time{1000};
                const auto start=v.display(fine,false);
                CHECK(matches(end-1000,lat,lon,fine,false,start));
                CHECK(!matches(end,lat,lon,fine,false,start));
            }
            ++timers;
        }
    }

    void limits()
    {
        char b[64]="original";
        std::uint32_t ms=999;
        std::size_t n=123;
        for (int i=0;i<6;++i) {
            const double lat=i==0 ? -90.01 : i==1 ? 90.01 : 0;
            const double lon=i==2 ? -180.01 : i==3 ? 180.01 : 0;
            const Time t=i==4 ? ref::first-1 : i==5 ? ref::last+1 : 0;
            CHECK(!p->format(p,nullptr,t,0,false,false,lat,lon,b,sizeof b,&n));
            CHECK(!p->next_tick(p,t,0,false,lat,lon,&ms));
        }
        CHECK(n==123 && ms==999 && !std::strcmp(b,"original"));
        for (const Time t : {ref::first,ref::first+1,Time{-1},Time{0},ref::last-1,ref::last})
            sample(t,0,0);
        // Last pala transition before the upper supported instant, with
        // less than 25 s remaining. Find it from the independent model.
        const auto age=ref::Value(ref::last,0,0).age;
        CHECK(age>=0);
        sample(ref::last-age%ref::step-1000,0,0);
        for (const double lat:{-90.0,-89.99999,89.99999,90.0}) sample(ref::epoch,lat,0);
    }

    void model(bool full)
    {
        limits();
        constexpr double locations[][2]{
            {-36.4,145.4},{28.61,77.21},{0,0},{51.5,-0.1},{64.15,-21.94},
            {0,-180},{0,180},{69.65,18.96},{78.22,15.65},{-77.84,166.68},{70,0}
        };
        unsigned returns=0, events=0;
        for (auto [lat,lon]:locations) {
            for (Time d=ref::epoch; d<ref::epoch+1096*day; d+=day) {
                const auto r=ref::rise(d,lat,lon);
                if (!r) {
                    if (full) sample(d,lat,lon);
                    continue;
                }
                const Time sunrise=d+*r;
                const Time early=sunrise-30*second;
                if (ref::Value(early,lat,lon).age<0) {
                    for (int seconds:{60,35,30,26,25,1}) {
                        std::uint32_t delay{};
                        CHECK(p->next_tick(p,sunrise-seconds*second,0,false,lat,lon,&delay));
                        CHECK(delay==static_cast<unsigned>(seconds*1000));
                        ++regressions;
                    }
                    ++returns;
                }
                if (!full && (d-ref::epoch)/day%19!=0) continue;
                ++events;
                for (int seconds:{-30,0,23,24,1439,1440,3600,86390})
                    sample(sunrise+seconds*second+1234,lat,lon);
                // Verify sunrise and the first two unit changes at the
                // microsecond immediately on either side of the boundary.
                for (int seconds:{0,24,1440}) for (int delta:{-1,0,1})
                    sample(sunrise+seconds*second+delta,lat,lon);
            }
        }
        CHECK(returns==24);
        std::printf("Sunrises sampled %u, polar returns %u\n",events,returns);
    }
};
} // namespace

int main(int argc,char **argv)
{
    if (argc<2 || argc>3 || (argc==3 && std::strcmp(argv[2],"--model"))) return 2;
    using Handle=std::unique_ptr<Module,decltype(&infiltratr_temporal_clock_module_free)>;
    const Handle module(infiltratr_temporal_clock_module_open(argv[1]),infiltratr_temporal_clock_module_free);
    CHECK(module);
    auto *lib=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);
    CHECK(lib);
    auto *symbol=dlsym(lib,INFILTRATR_TEMPORAL_CLOCK_PROVIDER_SYMBOL);
    InfiltratrTemporalClockProviderEntry entry=nullptr;
    static_assert(sizeof entry==sizeof symbol);
    CHECK(symbol);
    std::memcpy(&entry,&symbol,sizeof entry);
    Test t{module.get(),entry()};
    t.basic();
    t.model(argc==3);
    std::printf("%s passed: %u labels, %u timers, %u short buffers, %u transition checks\n",
                ref::id,t.labels,t.timers,t.buffers,t.regressions);
    CHECK(t.labels && t.timers && dlclose(lib)==0);
}
