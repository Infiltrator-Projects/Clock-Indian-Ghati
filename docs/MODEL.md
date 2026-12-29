# Reading time from sunrise

The provider accepts UTC microseconds, a latitude from 90 degrees south to 90 north and a longitude from 180 west to 180 east. East is positive. Both coordinates must be finite. The civil offset, language and seconds switch leave the reading unchanged. The stable ID is `indian-ghati`.

## Finding the origin

For each candidate UTC date, evaluate the compact NOAA fractional-year model at noon. The denominator is the actual Gregorian year length. Let E be the equation of time in minutes, L the longitude in degrees, φ the latitude and δ the solar declination. At altitude −0.833 degrees compute the geometric hour angle H.

$$
\cos H = \frac{\sin(-0.833^\circ)-\sin\varphi\sin\delta}{\cos\varphi\cos\delta}
$$

When the denominator is below 10⁻¹² or the cosine lies outside [−1,1], that date has no usable crossing. Otherwise the sunrise displacement from midnight is `720 − 4L − E − 4H` minutes, with H in degrees, rounded to the nearest microsecond. This displacement can be negative or exceed one day.

Take the most recent event at or before the supplied instant in the five UTC dates centred on it. Even at 180 degrees east, the second future date cannot contribute an event within the next minute. Older candidates are needed only until the most recent valid event is found. A horizon without a usable event displays `N/A GH`, vertically `N/A` above `GH`. An invalid input instead fails without writing any output. As in the earlier version, the first and last three days of signed 64-bit microsecond space are excluded.

## Reading and scheduling

For elapsed microseconds A, the count of completed pala is `A / 24,000,000` rounded down. Dividing that integer by 60 gives whole ghaṭī and the remainder gives pala. One hour after sunrise, the horizontal reading is **2 ghaṭī · 30 pala**. In vertical mode the two quantities occupy separate lines. The whole count can exceed 59.

When a sunrise exists, the timer uses the earliest of the next pala, the next sunrise and the expiry of an origin on the oldest date at UTC midnight. When unavailable, the retry is capped at one minute and shortened for a known upcoming sunrise. Round a positive delay up to whole milliseconds from the supplied instant. Leave the delay output unchanged if the next wake would be outside the supported range.

The horizon assumes sea level and standard refraction. A local ridge, weather or a different observing practice can change an observed sunrise. These fixed units and the compact calculation represent one modern interpretation of traditional Indian time.

[NOAA, General Solar Position Calculations](https://gml.noaa.gov/grad/solcalc/solareqns.PDF) · [Guide text](GUIDE.json) · [Independent tests](../tests/reference.hpp)
