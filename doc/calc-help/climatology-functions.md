# Climatology functions

## ClimatologyLibrary

The Climatology section of the library holds a record of the climate and the
tools that read it: the abundance of carbon dioxide measured at the Mauna Loa
Observatory since 1959, year by year. The equations are in the Climatology
section of the Equation Library.

* [MaunaLoaCO2](#maunaloaco2): the annual means of the CO₂ of Mauna Loa, from
  1959 to 2025;
* [ReadAnnual](#readannual): reads a file of annual means of the NOAA;
* [YearValue](#yearvalue): the value of one year;
* [YearGrowth](#yeargrowth): the mean growth per year between two years;
* [YearSpan](#yearspan): the part of a series between two years;
* [ExcessFit](#excessfit): the exponential growth of the excess over a base
  value.

**The series.** A series is an array with one row per year: the year, the
annual mean and its standard uncertainty. The four tools take it either as
such an array, like the one that MaunaLoaCO2 returns, or as the name of a CSV
file of the NOAA in the directory named data of the calculator, such as
"co2_annmean_mlo.csv", prepared as ReadAnnual says. They work as well for the
annual means of methane, of nitrous oxide or of sulfur hexafluoride, which the
NOAA publishes in the same form.

**Uncertainties.** The values come out with their standard uncertainty, and
the results combine them: a growth between two years has the uncertainty of a
difference.

## MaunaLoaCO2

The annual mean abundance of carbon dioxide at the Mauna Loa Observatory, in
Hawaii, from 1959 to 2025. Charles David Keeling began these measurements in
March 1958; they are the longest direct record of the CO₂ of the atmosphere.

Stack: ▶ the array of the rows [ year ppm σ ]: the year, the mean mole
fraction of CO₂ in dry air, in ppm, and its standard uncertainty, 0.12 ppm.

The values are those of the file of annual means of the NOAA Global Monitoring
Laboratory created on 2026-11-19. The NOAA revises the last year, and
sometimes earlier ones, by small amounts: ReadAnnual reads a newer file.

The size of the record, 67 years and three columns:

```rpl
ⓁMaunaLoaCO2 Size
@ Expecting { 67 3 }
```

Source: Dr. Xin Lan, NOAA/GML (gml.noaa.gov/ccgg/trends/) and Dr. Ralph
Keeling, Scripps Institution of Oceanography (scrippsco2.ucsd.edu/). The
values before May 1974 are those of C. D. Keeling, of the Scripps Institution
of Oceanography.

## YearValue

The value of one year of a series, with its standard uncertainty.

Stack: the series and the year ▶ the value of that year, as value±σu.

The abundance of CO₂ in 1988, the year when the Intergovernmental Panel on
Climate Change was founded:

```rpl
ⓁMaunaLoaCO2 1988 ⓁYearValue
@ Expecting 351.69±σ0.12
```

The first and the last year of the record, gathered in a list:

```rpl
ⓁMaunaLoaCO2 1959 ⓁYearValue
ⓁMaunaLoaCO2 2025 ⓁYearValue
2 →List
@ Expecting { 315.98±σ0.12 427.35±σ0.12 }
```

## YearGrowth

The mean growth per year of a series between two years, with its standard
uncertainty: the difference of the two values, divided by the number of years.

Stack: the series, the first year and the last year ▶ the growth per year, as
growth±σu.

The growth of the CO₂ in the first ten years of the record, in ppm per year:

```rpl
ⓁMaunaLoaCO2 1959 1969 ⓁYearGrowth
@ Expecting 0.864±σ1.69705 62748 5⁳⁻²
```

In the last ten years, three times faster:

```rpl
ⓁMaunaLoaCO2 2015 2025 ⓁYearGrowth
@ Expecting 2.634±σ1.69705 62748 5⁳⁻²
```

## YearSpan

The part of a series between two years, to study one period.

Stack: the series, the first year and the last year ▶ the array of the rows
of these years, both included.

The record of this century has 25 rows:

```rpl
ⓁMaunaLoaCO2 2001 2025 ⓁYearSpan Size
@ Expecting { 25 3 }
```

## ExcessFit

The exponential growth of the excess of a series over a base value. For
carbon dioxide, the excess over the 278.3 ppm of 1750 is what human activities
have added to the atmosphere, and it has grown nearly as an exponential.

Stack: the series and the base value ▶ the growth rate of the excess, in
percent per year, and its doubling time, in years, both with their standard
uncertainty, tagged Rate and Doubling.

A straight line is fitted by least squares to the logarithm of the excess
against the year. The slope is the growth rate. Its standard uncertainty comes
from the scatter of the points about the line; it measures how well an
exponential describes the record, not what the future will be.

The whole record, the two results gathered in a list to show both: the excess
of CO₂ grows by 2.1 % per year, and doubles every 33 years.

```rpl
ⓁMaunaLoaCO2 278.3 ⓁExcessFit 2 →List
@ Expecting { Rate:2.11102 74598 1±σ1.25869 68826⁳⁻² Doubling:32.83458 85477±σ0.19577 57302 23 yr }
```

Since 2000, the growth is a little slower:

```rpl
ⓁMaunaLoaCO2 2000 2025 ⓁYearSpan 278.3 ⓁExcessFit 2 →List
@ Expecting { Rate:1.94224 99608 4±σ9.67810 59168 6⁳⁻³ Doubling:35.68784 62884±σ0.17783 02295 21 yr }
```

With a base of 0, the abundance itself is fitted: it grows by less than half
a percent per year, and an exponential fits it less well.

```rpl
ⓁMaunaLoaCO2 0 ⓁExcessFit 2 →List
@ Expecting { Rate:0.45992 13731 2±σ5.81383 56552 3⁳⁻³ Doubling:150.70993 0234±σ1.90511 42590 9 yr }
```

## ReadAnnual

Reads a file of annual means of the NOAA Global Monitoring Laboratory, to
work on values newer than those of MaunaLoaCO2, or on another gas.

Stack: the name of the CSV file ▶ the array of the rows [ year mean σ ].

The files are on the page gml.noaa.gov/ccgg/trends/data.html:
co2_annmean_mlo.csv for Mauna Loa, co2_annmean_gl.csv for the mean of the
globe, and likewise ch4_annmean_gl.csv for methane. Each begins with lines of
comments, with a # in front, that the calculator cannot read: delete them
first with a text editor, down to the line of titles year,mean,unc, which may
stay. Then put the file in the directory named data of the calculator. On a
phone, this directory is under Android/data, in the files of the application,
and is reached from a computer through the USB cable.

With the file of Mauna Loa in the data directory, the last year that it
holds is read by:

```
"co2_annmean_mlo.csv" ⓁReadAnnual Dup Size 1 Get Get
```

The other tools take the name of the file directly:

```
"co2_annmean_mlo.csv" 2015 2025 ⓁYearGrowth
```
