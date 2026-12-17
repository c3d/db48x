# Meteorology functions

## MeteorologyLibrary

The Meteorology section of the library holds two calculations of the weather
observer that do not fit the equation solver: an index that is defined by
pieces, and an empirical fit that needs angles in radians. The equations are in
the Meteorology section of the Equation Library.

* [HeatIndex](#heatindex): the heat index of the U.S. National Weather Service,
  from the temperature and the relative humidity;
* [WetBulb](#wetbulb): the wet-bulb temperature, from the temperature and the
  relative humidity.

**Conventions.** The relative humidity is a fraction, as in the Equation
Library: 0.65 for 65 %. A temperature with a unit gives a result in the same
unit.

## HeatIndex

The heat index of the U.S. National Weather Service: the temperature that the
body feels in the shade, when the humidity of the air adds to its heat.

Stack: the air temperature and the relative humidity, as a fraction ▶ the heat
index, in the unit of the temperature. A temperature without unit is a number
of °F, as in the formula, and so is the result.

The program follows the algorithm of the Weather Prediction Center. A simple
formula, averaged with the temperature, is tried first. If it gives 80 °F or
more, the regression of Rothfusz replaces it, with one adjustment for a dry
air, below 13 %, and one for a very humid air, above 85 %. The regression is
within 1.3 °F of the table of Steadman, which it summarizes; it is not valid
for conditions beyond that table. In full sun, the heat index is up to 15 °F
higher.

At 100 °F and 55 % of relative humidity. The source gives 124 °F (National
Weather Service, *Heat Index*, weather.gov/ama/heatindex):

```rpl
100_°F 0.55 ⓁHeatIndex
@ Expecting 123.63829 86 °F
```

At 96 °F and 65 %, without unit. The table of the source gives 121 °F:

```rpl
96 0.65 ⓁHeatIndex
@ Expecting 121.03162 93
```

In a dry air, at 100 °F and 15 %, the heat index is lower than the
temperature. The source gives 96 °F:

```rpl
100_°F 0.15 ⓁHeatIndex
@ Expecting 95.84916 38 °F
```

At 32 °C and 70 %:

```rpl
32_°C 0.7 ⓁHeatIndex
@ Expecting 40.40927 36796 °C
```

On a mild day, at 75 °F and 50 %, the simple formula applies:

```rpl
75_°F 0.5 ⓁHeatIndex
@ Expecting 74.775 °F
```

References: L. P. Rothfusz, *The Heat Index "Equation"*, National Weather
Service, Technical Attachment SR 90-23, 1990; Weather Prediction Center, *The
Heat Index Equation*, wpc.ncep.noaa.gov/html/heatindex_equation.shtml;
R. G. Steadman, *The assessment of sultriness, Part I*, J. Appl. Meteor. 18
(1979) 861-873.

## WetBulb

The wet-bulb temperature: the temperature of a thermometer whose bulb is kept
wet, which the evaporation cools. It is the lowest temperature that the
evaporation of water can give to the air, and the limit of the cooling of the
body by sweat.

Stack: the air temperature and the relative humidity, as a fraction ▶ the
wet-bulb temperature, in the unit of the temperature. A temperature without
unit is a number of °C, as in the formula, and so is the result.

The program uses the empirical formula of Stull, fitted at the pressure of
1013.25 hPa. It is valid from 5 to 99 % of relative humidity and from −20 to
50 °C, where its error lies between −1 and +0.65 °C. At another pressure, the
Psychrometer entry of the Equation Library solves the equation of the
psychrometer. The angle mode and the angle units setting are left as they were
found.

At 20 °C and 50 % of relative humidity. The source gives 13.7 °C:

```rpl
20_°C 0.5 ⓁWetBulb
@ Expecting 13.69934 1969 °C
```

The same without unit:

```rpl
20 0.5 ⓁWetBulb
@ Expecting 13.69934 1969
```

On a hot and humid day, at 95 °F and 60 %:

```rpl
95_°F 0.6 ⓁWetBulb
@ Expecting 83.27892 0243 °F
```

In a cold and dry air, at −10 °C and 30 %:

```rpl
-10_°C 0.3 ⓁWetBulb
@ Expecting -11.85906 18225 °C
```

Reference: R. Stull, *Wet-Bulb Temperature from Relative Humidity and Air
Temperature*, J. Appl. Meteor. Climatol. 50 (2011),
doi:10.1175/JAMC-D-11-0143.1.
