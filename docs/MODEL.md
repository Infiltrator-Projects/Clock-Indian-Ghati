# Traditional Indian Ghati Clock · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

Ghaṭī, also called ghaṭikā, belongs to a family of Indian time measures associated with water clocks. Sixty ghaṭī divide a nominal day. A pala is one sixtieth of a ghaṭī. The origin here is the most recent local sunrise. The arithmetic measures elapsed uniform time.

Use the fixed-event calculation for sunrise. Apply the noon model to each UTC candidate date, select the latest usable event ≤U and subtract it from U. The base ghaṭī is fixed. Never rescale the elapsed time by the length of the actual day. Never take elapsed hours modulo 24. An inverse reading needs the particular event date and location as well as the printed units.
