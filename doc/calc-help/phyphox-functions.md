# Phyphox functions

## PhyphoxLibrary

The Phyphox section of the Function Library works on measurements recorded
by the sensors of a phone. The free application phyphox, of the RWTH Aachen
University, records the accelerometer, the gyroscope, the magnetometer, the
barometer, the microphone and others, and exports each recording as a CSV
file: one line of titles, then one line per sample, the time in seconds
followed by one column per axis of the sensor. The calculator reads such a
file as it is, and treats the recording as a series of repeated measurements:
the result comes with a standard uncertainty of type A, found from the
scatter of the data, which then combines with the uncertainties of the other
quantities of the experiment.

![PendulumG](img/PhonePendulum.bmp)

* PendulumG: the acceleration of gravity, from the swing of a pendulum
  whose bob is the phone.
* SensorPeriod: the period of any recorded oscillation, with its standard
  uncertainty.
* PendulumData: a real recording, to try the two others.
* CompassHeading: the true heading of the phone, second by second, from its
  magnetometer and its accelerometer, as on a walk.
* WalkData: a real recording of a walk, to try CompassHeading.

**The recording.** It is given either as an array of rows, time first, or as
the name of a CSV file, such as "Pendulum.csv". The file must be in the
directory named data of the calculator. On a phone, this directory is under
Android/data, in the files of the application, and is reached from a computer
through the USB cable. In phyphox, the menu Export Data writes the CSV file;
choose the comma as separator and the point as decimal mark.

**How long a recording.** A recording of 30 to 60 seconds is a good
choice: the uncertainty of a period falls quickly with the number of
oscillations, and the file stays quick to read. The experiment Pendulum of
phyphox only keeps the last 500 samples, about 10 seconds; the experiment
Gyroscope, among the raw sensors, keeps them all. The array must fit several
times in the free memory: with one megabyte free, as on a phone, that is a
recording of about three minutes at 50 samples per second; a calculator
holds much less.


## PendulumG

![PendulumG](img/PhonePendulum.bmp)

A laboratory exercise of mechanics that needs no other instrument than a phone
and a tape measure: the acceleration of gravity g, from a pendulum whose bob
is the phone itself. Hung so that it swings freely, the phone records its own
swing with its gyroscope, which measures the rotation rate about its three
axes, in rad/s. The figure shows the pendulum, and the rotation rate recorded
about the main axis: its zero crossings, marked by circles, give the period.

PendulumG takes the recording, as an array or as the name of a CSV file, then
the length L of the pendulum, from the pivot to the centre of the phone, with
its unit and its standard uncertainty. It returns three tagged results:

* Treal, the period of the swing, found by SensorPeriod from the zero
  crossings of the rotation rate, with its standard uncertainty of type A;
* θmax, the amplitude of the swing: for an amplitude θmax and a period T, the
  mean square of the rotation rate is θmax²·(2π/T)²/2, whatever the axes of
  the phone;
* g = 4·π²·L/T², where T = Treal/(1 + θmax²/16 + 11·θmax⁴/3072) is the
  period for small amplitudes, as in the equation Simple Pendulum of the
  Equation Library. The uncertainties of Treal and of L are combined.

The recording of PendulumData was made on 2026-11-23, with a pendulum of
length L = 56.0 cm, measured with a tape to about 1.0 cm.

**1)** The whole exercise: g is on the first level.

```rpl
ⓁPendulumData 56±σ1_cm ⓁPendulumG
@ Expecting g:9.90452 62239 8±σ0.17714 73988 21 m/s↑2
```

**2)** The period, with its standard uncertainty of type A, on the third level:

```rpl
ⓁPendulumData 56±σ1_cm ⓁPendulumG Drop2
@ Expecting Treal:1.49563 32968 2±σ7.52862 83614 5⁳⁻⁴ s
```

**3)** The amplitude of the swing, on the second level:

```rpl
ⓁPendulumData 56±σ1_cm ⓁPendulumG Drop
@ Expecting θmax:7.52247 59321 4 °
```

**4)** The result as it should be written, its uncertainty rounded to two
significant digits, by SciRngText:

```rpl
ⓁPendulumData 56±σ1_cm ⓁPendulumG DeleteTag ⓁSciRngText
@ Expecting "9.90±σ0.18 m/s↑2"
```

**5)** The same recording, had the length been measured to one millimetre:
the uncertainty of g is nine times smaller.

```rpl
ⓁPendulumData 56±σ0.1_cm ⓁPendulumG
@ Expecting g:9.90452 62239 8±σ2.03038 36270 8⁳⁻² m/s↑2
```

**6)** The other way round: the length that the period gives, for the
standard acceleration of gravity of the constants library, the amplitude
being left aside. It is known to half a millimetre, and lies within the
centimetre of the tape.

```rpl
ⓁPendulumData ⓁSensorPeriod → per « Ⓒg →Num per 2 ^ * 4 π →Num 2 ^ * / 1_cm Convert »
@ Expecting 55.56626 28747±σ0.05594 12181 46 cm
```

With a recording of your own, exported by phyphox and copied into the data
directory under the name Pendulum.csv:

```
"Pendulum.csv" 56±σ1_cm ⓁPendulumG
```

Three lessons. The tape leads the budget of uncertainty: its 1.8 % on L
give 1.8 % on g, against 0.1 % for the period. Measuring the period better
would change nothing; measuring the length to a millimetre leaves 0.2 %, and
then the length itself has to be defined that well: the phone is not a point,
and the distance that counts runs from the pivot to its centre of mass, plus
a few millimetres for its size. Then, the amplitude: a swing of 7.5° lengthens
the period by 0.11 %, twice its uncertainty; ignoring it would lower g by
0.2 %. At 20° the period would be 0.8 % longer: swing gently, or correct, as
PendulumG does. Last, the evaluation of type A: the 13 zero crossings of
these ten seconds give the period to 0.05 %. The uncertainty of the slope of
a line falls as the power 3/2 of the number of points: a recording four times
longer would give the period eight times better.

See also: [SensorPeriod](#sensorperiod), [PendulumData](#pendulumdata),
[Simple Pendulum](#Simple Pendulum), [SciRngText](#scirngtext).


## SensorPeriod

The period of an oscillation recorded by a sensor, with its standard
uncertainty of type A: a pendulum seen by the gyroscope, a mass on a spring
seen by the accelerometer, a magnet seen by the magnetometer.

SensorPeriod takes the recording, as an array of rows, the time in seconds
then one column per axis of the sensor, or as the name of a CSV file of that
form in the data directory. It returns the period as T±σu, in seconds.

The axis with the largest signal is kept. Its zero crossings are located by
linear interpolation between two samples, and confirmed once the signal has
left the band of ±0.3 times its rms value, so that noise near zero adds none.
Two straight lines of the same slope are then fitted to the times of the
crossings, one for the rising crossings and one for the falling ones. A
constant offset of the sensor, or a slow drift, moves the two lines apart and
leaves their slope, the period, unchanged. The standard uncertainty of the
period comes from the scatter of the crossings about these two lines, with
N − 3 degrees of freedom for N crossings. Four crossings at least are needed,
two periods: with fewer, the error is Too few oscillations.

**1)** The period of the recording of PendulumData:

```rpl
ⓁPendulumData ⓁSensorPeriod
@ Expecting 1.49563 32968 2±σ7.52862 83614 5⁳⁻⁴ s
```

**2)** A computed signal of period 1.5 s, sampled at 50 Hz for 6 s, with an
offset of a sixth of its amplitude: the period is found exactly, the offset
has no effect.

```rpl
0 299 For spn spn 0.02 * Dup 240 * 1_° * Sin 0.3 * 0.05 + Next { 300 2 } →Array
ⓁSensorPeriod
@ Expecting 1.5±σ2.53546 27641 9⁳⁻¹¹ s
```

**3)** The same signal with only one axis out of three in motion, as when the
phone is not aligned with the swing: the right axis is chosen.

```rpl
0 299 For spn spn 0.02 * Dup 240 * 1_° * Sin 0.3 * 0.05 + 0.01 Swap 0.02 Next { 300 4 } →Array
ⓁSensorPeriod
@ Expecting 1.5±σ2.53546 27641 9⁳⁻¹¹ s
```

See also: [PendulumG](#pendulumg), [PendulumData](#pendulumdata).


## PendulumData

A real recording, for PendulumG and SensorPeriod: the swing of a pendulum
whose bob is a phone, measured by its gyroscope with the experiment Pendulum
of phyphox, on 2026-11-23. It holds the last 500 samples of the recording,
9.5 s at 52.7 samples per second. Each row gives the time in seconds, from the
first sample, then the rotation rates about the x, y and z axes of the phone,
in rad/s, rounded to four decimals. The length of the pendulum, from the pivot
to the centre of the phone, was 56.0 cm, measured to about 1.0 cm.

**1)** The size of the recording, 500 rows of four numbers:

```rpl
ⓁPendulumData Size
@ Expecting { 500 4 }
```

**2)** Its last row:

```rpl
ⓁPendulumData 500 Get
@ Expecting [ 9.4716 0.0302 -0.1644 0.0372 ]
```

See also: [PendulumG](#pendulumg), [SensorPeriod](#sensorperiod).


## CompassHeading

The compass of a walk: the true heading of a phone, second by second, from
the recordings of its magnetometer and of its accelerometer. With the steps
counted, the headings give the path that was walked without any GPS, as in
dead reckoning at sea.

CompassHeading takes six arguments: the recording of the magnetometer, in µT,
then that of the accelerometer, in m/s², each as an array of rows [ t x y z ]
or as the name of a CSV file exported by phyphox; then the magnetic field of
the place, as WMM returns it in the Navigation section: the declination D,
the inclination I, the horizontal intensity H and the total intensity F.
Plain numbers are degrees and µT. It returns an array of rows
[ t heading ΔB ], one per second of the recording:

* t, the time in seconds, at the middle of that second;
* the true heading of the top edge of the phone, in degrees from 0 to 360,
  clockwise from the geographic north;
* ΔB, in µT, the distance between the field measured and that of the model,
  which tells how much that second is disturbed.

**The recording.** In phyphox, a simple experiment with the magnetometer and
the accelerometer, at 20 samples per second, records the two sensors
together, and exports the files Magnetometer.csv and Accelerometer.csv, to
be put in the directory named data. Hold the phone flat in front of you, its
top edge forward, and keep it so: the heading is that of the phone, not that
of the walker. With one megabyte free, as on a phone, each recording can hold
about 8000 samples, more than six minutes at 20 per second. On a DM32, which
has 500 KB at most, count three minutes at 20 samples per second: a longer
recording stops with an Out of memory error, and must be made lighter first,
for instance by averaging its samples four by four, as WalkData does.

**The offset of the magnetometer.** As phyphox records it, the magnetometer
of a phone is not calibrated: a constant offset, often larger than the field
of the Earth, is added to each axis. CompassHeading finds it from the
recording alone. The acceleration, summed over three seconds, gives the
vertical. At every second, the field less the offset must have the vertical
component of the model, and what remains must have the horizontal intensity
H: the offset is fitted by least squares on these two conditions. The fit
needs changes of heading: the more the walk turns, the better the offset is
known, and a single straight line does not give it.

**Disturbances.** Iron and electric currents bend the field: a car, a
manhole, a transformer buried under the sidewalk. ΔB shows them. The seconds
whose ΔB exceeds 2.5 times its root mean square are left out of the fit,
which is then done again, twice. A disturbance ΔB can turn the heading by an
angle of the order of ΔB/H radians, that is 3° per µT where H is 19 µT: in a
street, where ΔB of 2 to 5 µT are common, a heading is good to some 10°, and
the mean over a straight stretch is better than any single second.

**1)** The walk of WalkData, 80 seconds in a street of Montréal, with the
field given by WMM for that place: one heading per second.

```rpl
ⓁWalkData -13.56_° 69.13_° 18871_nT 52978_nT ⓁCompassHeading Size
@ Expecting { 79 3 }
```

**2)** At 24.5 s, the walker goes straight to the north-west, and the field
is quiet:

```rpl
ⓁWalkData -13.56_° 69.13_° 18871_nT 52978_nT ⓁCompassHeading 25 Get 1 Rnd
@ Expecting [ 24.5 308.6 1.5 ]
```

**3)** At 34.5 s, having turned left to cross the street, to the south-west:

```rpl
ⓁWalkData -13.56_° 69.13_° 18871_nT 52978_nT ⓁCompassHeading 35 Get 1 Rnd
@ Expecting [ 34.5 218.6 2. ]
```

**4)** At 10.5 s, above a transformer buried under the sidewalk: ΔB is 12 µT,
two thirds of H, and the heading, to the north-east, is false by more than
90°.

```rpl
ⓁWalkData -13.56_° 69.13_° 18871_nT 52978_nT ⓁCompassHeading 11 Get 1 Rnd
@ Expecting [ 10.5 55. 12.2 ]
```

**5)** Plain numbers, in degrees and µT, give the same headings:

```rpl
ⓁWalkData -13.56 69.13 18.871 52.978 ⓁCompassHeading 25 Get 1 Rnd
@ Expecting [ 24.5 308.6 1.5 ]
```

See also: [WalkData](#walkdata), [PhyphoxLibrary](#phyphoxlibrary).


## WalkData

A real recording, for CompassHeading: 80 seconds of a walk in a street of
Montréal, on 2026-12-11, the phone held flat, its top edge forward. The
magnetometer and the accelerometer were recorded together by a simple
experiment of phyphox, at 20 samples per second; the samples are averaged
four by four here, which leaves 5 per second. WalkData returns two arrays:
the magnetometer, rows [ t Bx By Bz ], the time in seconds and the field in
µT, rounded to two decimals; then the accelerometer, rows [ t ax ay az ], in
m/s², rounded to three.

The walker goes straight to the north-west, passes above a transformer
buried under the sidewalk near t = 10 s, turns left at 32 s to cross the
street, right at 45 s, and left again at 75 s. The field of the place, from
WMM: D = -13.56°, I = 69.13°, H = 18871 nT, F = 52978 nT.

**1)** The size of the two recordings, 400 rows of four numbers each:

```rpl
ⓁWalkData Size Swap Size
@ Expecting { 400 4 }
```

**2)** The first row of the magnetometer: about 100 µT, twice the field of
the Earth, because of the offset.

```rpl
ⓁWalkData Drop 1 Get
@ Expecting [ 0.084 -15.37 52.72 -89.63 ]
```

See also: [CompassHeading](#compassheading).
