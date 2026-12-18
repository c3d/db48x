# Equations library

The DB48X calculator features a library of equations covering mathematics,
physics, chemistry and computer science. The built-in equations can be extended
using the `config/equations.csv` configuration file.


Any simulation of the library can also be run with uncertain inputs: the
σROOT command, in the Functions submenu of the Uncertainty section of the
Function Library, gives every unknown with its standard uncertainty.

## Columns and Beams

The 21 variables in the Columns and Beams section are:

* `ε`: Eccentricity (offset) of load (dim.: length)
* `σcr`: Critical stress (dim.: pressure=force/area, in SI: pascal, Pa)
* `σmax`: Maximum stress (dim.: pressure=force/area, in SI: pascal, Pa)
* `θ`: Slope at `x` (dim.: angle)
* `A`: Cross-sectional area
* `a`: Distance to point load
* `ε`: Eccentricity (dim.: length)
* `c`: Distance to edge fiber ([Eccentric Columns](#Eccentric Columns)), or Distance to applied moment ([Beams](#Columns and Beams))
* `E`: Modulus of elasticity (dim.: pressure=force/area, in SI: pascal, Pa)
* `I`: Moment of inertia (dim.: length^4, in SI: m^4)
* `K`: Effective length factor of column
* `L`: Length of column or beam
* `M`: Applied moment (dim.: length·force, in SI: N·m)
* `Mx`: Internal bending moment at `x` (dim.: length·force, in SI: N·m)
* `P`: Load ([Eccentric Columns](#Eccentric Columns)), or Point load ([beams](#Columns and Beams)) (dim.: force)
* `Pcr`: Critical load (dim.: force)
* `r`: Radius of gyration
* `V`: Shear force at `x`
* `w`: Distributed load (dim.: force)
* `x`: Distance along beam
* `y`: Deflection at `x` (dim.: length)

For simply supported beams and cantilever beams ([Simple Deflection](#Simple Deflection)) through ([Cantilever Shear](#Cantilever Shear)), the calculations differ depending upon the location of `x` relative to the loads.

* Applied loads are positive downward.
* The applied moment is positive counterclockwise.
* Deflection is positive upward.
* Slope is positive counterclockwise
* Internal bending moment is positive counterclockwise on the left-hand part.
* Shear force is positive downward on the left-hand part.

### Elastic Buckling

These equations apply to a slender column (`K·L/r>100`) with length factor `K`.

![Elastic Buckling](img/ElasticBuckling.bmp)

* To calculate `[Pcr_kN;σcr_kPa]` (Critical load; Critical stress) from 6 known variables:
```rpl
L=7.3152_m  r=4.1148_cm  E=199947961.502_kPa  A=53.0967_cm^2  K=0.7  I=8990598.7930_mm^4
@ Expecting [ Pcr=676.60192 6324 kN σcr=127 428.24437 8 kPa ]
'ROOT(ⒺElastic Buckling;[Pcr;σcr];[1_kN;1_kPa])'
```

### Eccentric Columns

These equations apply to a slender column (`K·L/r>100`) with length factor `K`.

![Eccentric Columns](img/EccentricColumns.bmp)

* To calculate `[σmax_kPa;I_mm^4]` (Maximum stress; Moment of inertia) from 8 known variables:
```rpl
L=6.6542_m  A=187.9351_cm^2  r=8.4836_cm  E=206842718.795_kPa  K=1  P=1908.2571_kN  c=15.24_cm  ε=1.1806_cm
@ Expecting [ σmax=140 853.09700 6 kPa I=135 259 652.161 mm↑4 ]
'ROOT(ⒺEccentric Columns;[σmax;I];[1_kPa;1_mm^4])'
```

### Simple Deflection

![Simple Deflection](img/SimpleDeflection.bmp)

* To calculate `[y_in]` (Deflection at `x`) from 9 known variables:
```rpl
L=20_ft  E=29000000_psi  I=40_in^4  a=10_ft  P=674.427_lbf  c=17_ft  M=3687.81_ft*lbf  w=102.783_lbf/ft  x=9_ft
@ Expecting [ y=-0.60048 54094 96 in ]
'ROOT(ⒺSimple Deflection;[y];[1_in])'
```

### Simple Slope

![Simple Slope](img/SimpleSlope.bmp)

* To calculate `[Θ_°]` (Slope at `x`) from 9 known variables:
```rpl
L=20_ft  E=29000000_psi  I=40_in^4  a=10_ft  P=674.427_lbf  c=17_ft  M=3687.81_ft*lbf
 w=102.783_lbf/ft  x=9_ft
@ Expecting [ θ=-8.76317 82526 7⁳⁻² ° ]
'ROOT(ⒺSimple Slope;[θ];[0_°])'
```

### Simple Moment

![Simple Moment](img/SimpleMoment.bmp)

* To calculate `[Mx_ft*lbf]` (Internal bending moment at `x`) from 7 known variables:
```rpl
L=20_ft  a=10_ft  P=674.427_lbf  c=17_ft  M=3687.81_ft*lbf  w=102.783_lbf/ft  x=9_ft
@ Expecting [ Mx=9 782.1945 ft·lbf ]
'ROOT(ⒺSimple Moment;[Mx];[1_ft*lbf])'
```

### Simple Shear

![Simple Shear](img/SimpleShear.bmp)

* To calculate `[V_lbf]` (Shear force at `x`) from 6 known variables:
```rpl
L=20_ft  a=10_ft  P=674.427_lbf  M=3687.81_ft*lbf  w=102.783_lbf/ft  x=9_ft
@ Expecting [ V=624.387 lbf ]
'ROOT(ⒺSimple Shear;[V];[1_lbf])'
```

### Cantilever Deflection

![Cantilever Deflection](img/CantileverDeflection.bmp)

* To calculate `[y_in]` (Deflection at `x`) from 9 known variables:
```rpl
L=10_ft  E=29000000_psi  I=15_in^4  P=500_lbf  M=800_ft*lbf  a=3_ft  c=6_ft  w=100_lbf/ft  x=8_ft
@ Expecting [ y=-0.33163 03448 28 in ]
'ROOT(ⒺCantilever Deflection;[y];[0_in])'
```

### Cantilever Slope

![Cantilever Slope](img/CantileverSlope.bmp)

* To calculate `[Θ_°]` (Slope at `x`) from 9 known variables:
```rpl
L=10_ft  E=29000000_psi  I=15_in^4  P=500_lbf  M=800_ft*lbf  a=3_ft  c=6_ft  w=100_lbf/ft  x=8_ft
@ Expecting [ θ=-0.26522 01876 49 ° ]
'ROOT(ⒺCantilever Slope;[θ];[0_°])'
```

### Cantilever Moment

![Cantilever Moment](img/CantileverMoment.bmp)

* To calculate `[Mx_ft*lbf]` (Internal bending moment at `x`) from 7 known variables:
```rpl
L=10_ft  P=500_lbf  M=800_ft*lbf  a=3_ft  c=6_ft  w=100_lbf/ft  x=8_ft
@ Expecting [ Mx=-200 ft·lbf ]
'ROOT(ⒺCantilever Moment;[Mx];[1_ft*lbf])'
```

### Cantilever Shear

![Cantilever Shear](img/CantileverShear.bmp)

* To calculate `[V_lbf]` (Shear force at `x`) from 5 known variables:
```rpl
L=10_ft  P=500_lbf  a=3_ft  x=8_ft  w=100_lbf/ft
@ Expecting [ V=200 lbf ]
'ROOT(ⒺCantilever Shear;[V];[1_lbf])'
```


## Electricity

The 78 variables in the Electricity section are:

* `εr`: Relative permittivity
* `μr`: Relative permeability
* `ω`: Angular frequency (dim.: angle/time)
* `ω₀`: Resonant angular frequency (dim.: angle/time)
* `φ`: Phase angle
* `φp`: Parallel phase angle
* `φs`: Series phase angle
* `θ₁`: First subtended angle relative to the left end of the wire
* `θ₂`: Second subtended angle relative to the right end of the wire
* `ρ`: Resistivity (dim.: resistance·length; in SI: ohm·meter, Ω·m), or Volumic charge density ([Drift Speed & Current Density](#Drift Speed & Current Density)) (dim.: charge/volume, in SI: C/m^3)
* `ρ0`: Resistivity at the reference temperature `T0` (dim.: resistance·length; in SI: ohm·meter, Ω·m)
* `ΔI`: Current Change (dim.: charge/time; in SI: ampere, A)
* `Δt`: Time Change
* `ΔV`: Voltage Change (dim.: energy/charge; in SI: volt, V)
* `A`: Wire cross-section area ([Wire Resistance](#Wire Resistance)), or Solenoid cross-section area ([Solenoid Inductance](#Solenoid Inductance)), or Plate area ([Plate Capacitor](#Plate Capacitor))
* `C`: Capacitance (dim.: charge^2/energy; in SI: farad, F)
* `C1`: First capacitance (dim.: charge^2/energy; in SI: farad, F)
* `C2`: Second capacitance (dim.: charge^2/energy; in SI: farad, F)
* `Cp`: Parallel capacitance (dim.: charge^2/energy; in SI: farad, F)
* `Cs`: Series capacitance (dim.: charge^2/energy; in SI: farad, F)
* `d`: Plate separation (dim.: length)
* `E`: Energy (dim.: charge·voltage, in SI: joule, J)
* `Er`: Electric field at distance `r` from the source (dim.: force/charge; in SI: N/C = V/m)
* `Ep`: Electric field over an infinite plate (dim.: force/charge; in SI: N/C = V/m)
* `Ein`: Electric field inside a plate capacitor (dim.: force/charge; in SI: N/C = V/m)
* `F`: Force between charges
* `f`: Frequency (dim.: time^-1)
* `f0`: Resonant frequency (dim.: time^-1)
* `I`: Current, or Total current ([Current Divider](#Current Divider)) (dim.: charge/time; in SI: ampere, A)
* `I1`: Current in `R1` (dim.: charge/time; in SI: ampere, A)
* `Imax`: Maximum current (dim.: charge/time; in SI: ampere, A)
* `L`: Inductance (dim.: energy/current^2; in SI: henry, H), or Length ([Wire Resistance](#Wire Resistance)), ([Cylindrical Capacitor](#Cylindrical Capacitor))
* `Lp`: Parallel inductance (dim.: energy/current^2; in SI: henry, H)
* `Ls`: Series inductance (dim.: energy/current^2; in SI: henry, H)
* `N`: Number of turns
* `P`: Power (dim.: energy/time)
* `q`: Charge (in SI: coulomb, C)
* `q1`: First point charge (in SI: coulomb, C)
* `q2`: Second point charge (in SI: coulomb, C)
* `qtest`: Test point charge (in SI: coulomb, C)
* `Qp`: Parallel quality factor
* `Qs`: Series quality factor
* `r`: Charge distance
* `R`: Resistance (dim.: energy·time/charge^2; in SI: ohm, Ω)
* `R1`: First resistance (dim.: energy·time/charge^2; in SI: ohm, Ω)
* `R2`: Second resistance (dim.: energy·time/charge^2; in SI: ohm, Ω)
* `ri`: Inside radius
* `ro`: Outside radius
* `Rp`: Parallel resistance (dim.: energy·time/charge^2; in SI: ohm, Ω)
* `Rs`: Series resistance (dim.: energy·time/charge^2; in SI: ohm, Ω)
* `t`: Time
* `ti`: Initial time
* `tf`: Final time
* `V`: Voltage, or Total voltage (dim.: energy/charge; in SI: volt, V)
* `V1`: Voltage accross `R1` (dim.: energy/charge; in SI: volt, V)
* `Vi`: Initial voltage (dim.: energy/charge; in SI: volt, V)
* `Vf`: Final voltage (dim.: energy/charge; in SI: volt, V)
* `Vmax`: Maximum voltage (dim.: energy/charge; in SI: volt, V)
* `XC`: Reactance of capacitor (dim.: energy·time/charge^2; in SI: ohm, Ω)
* `XL`: Reactance of inductor (dim.: energy·time/charge^2; in SI: ohm, Ω)
* `σ`: Conductivity (dim.: (resistance·length)^-1; in SI: siemens/meter, S/m), or Surface charge density ([E field infinite plate](#E field infinite plate)), ([Plate capacitor](#Plate capacitor)) (dim.: charge/area, in SI: C/m^2)
* `T`: Temperature (in SI: K)
* `T0`: Fixed reference temperature for the measurement of resistivity (In SI: K)
* `uE`: Volumic density of electric energy (dim.: energy/volume)
* `αT`: Temperature coefficient of resistivity (dim.: temperature^-1, in SI: K^-1)
* `λ`: Linear charge density (dim.: charge/length, in SI: C/m)
* `J`: Current density (dim.: current/area, in SI: A/m^2)
* `Je`: Electron current density (dim.: current/area, in SI: A/m^2)
* `Jh`: Hole current density (dim.: current/area, in SI: A/m^2)
* `vd`: Drift speed
* `n`: Charge-carrier number density (dim.: volume^-1)
* `ne`: Electron number density (dim.: volume^-1)
* `nh`: Hole number density (dim.: volume^-1)
* `μe`: Electron mobility (dim.: speed/(electric field), in SI: m^2/(V·s))
* `μh`: Hole mobility (dim.: speed/(electric field), in SI: m^2/(V·s))
* `τc`: Mean free time between collisions
* `meeff`: Electron effective mass
* `mheff`: Hole effective mass

### Coulomb’s Law & E Field

These equations describe the electrostatic force between two point charged particles and the electric field observed at the position of a test charge which replaces one of the two charges `q1` or `q2` in the expression of the electric force. A finite object carrying a net charge `q1` can be considered as a point charge if the distance to the position of the point charge `q2` is much greater than the object dimension, see example 2, for the approximate calculations of the electric force and electric field far away from a charged plate.

* **Example 1**. To calculate `[F_N;Er_N/C]` (Electric force; Electric Field at position `r`) from 5 known variables:
```rpl
q1=1.6E-19_C  q2=1.6E-19_C  r=4.00E-13_cm  εr=1  qtest=1.6E-19_C
@ Expecting [ F=14.38008 28579 N Er=8.98755 17861 7⁳¹⁹ N/C ]
'ROOT(ⒺCoulomb’s Law & E Field;[F;Er];[1_N;1_N/C])'
```

* **Example 2**. A square metal plate `L = 8_cm` on a side carries a charge of `q1 = 6_μC`. Approximate values of the electric force & electric field for a point charge `q2 = 1_μC` located at `r = 3_m` can be calculated with Coulomb’s law if the separation distance is much greater than the plate dimension `r >> L`. The whole plate is indeed considered as being a point charge providing that `r > 10 · L`. Therefore, to calculate `[F_N;Er_N/C]`:
```rpl
L=8_cm r=3_m q1=6E-6_C  q2=1E-6_C  r=3_m  εr=1  qtest=1E-6_C
@ Expecting [ F=5.99170 11907 8⁳⁻³ N Er=5 991.70119 078 N/C ]
if 'r > 10*L' then
 'ROOT(ⒺCoulomb’s Law & E Field;[F;Er];[1_N;1_N/C])'
end
```

### E Field Infinite Line

The expression for the radial electric field at the distance `r` is approximately valid if this distance is such that `r << L` and therefore also applies to a wire of finite length `L`.

* To calculate `[λ_C/m;Er_N/C]` (Linear charge density; Electric Field at position `r`) from 4 known variables:
```rpl
Q=5E-6_C  L=3_m  r=0.05_m  εr=1
@ Expecting [ λ=1.66666 66666 7⁳⁻⁶ C/m Er=599 170.11907 8 N/C ]
'ROOT(ⒺE Field Infinite Line;[λ;Er];[1_C/m;1_N/C])'
@ Keep
```
The code below saves the reference value for comparison with the example 2 in [E Field Finite Line](#E Field Finite Line):
```rpl
@ Save the reference value for comparison below
Er0=Er
```

### E Field Finite Line

The expression of the radial electric field at the distance `r` depends on the subtended angles `θ₁` and `θ₂` relative to the ends of the wire of finite length `L`.

![E field finite line](img/E_Field_Finite_Line.bmp)

* **Example 1.** To calculate `[λ_C/m;Er_N/C]` (Linear charge density; Electric Field at position `r`) from 6 known variables and also with the distance `r=(L/2)/tanθ₁` and angle `θ₂=360°-θ₁` (see figure):
```rpl
r='(3_m)/(2*tan 30_°)' θ₂='360_°-30_°'
Q=5E-6_C  L=3_m  r=2.5981_m  εr=1  θ₁=30_°
@ Expecting [ λ=1.66666 66666 7⁳⁻⁶ C/m Er=5 765.46436 894 N/C ]
'ROOT(ⒺE Field Finite Line;[λ;Er];[1_C/m;1_N/C])'
@ Keep
```

* **Example 2.** To show that the infinite line of the previous section can approximate the finite case (if `r << L` realised when `r < L/10`), we calculate `[λ_C/m;Er_N/C]` (Linear charge density; Electric Field at position `r`) with the angles `θ₁=ATAN((L/2)/r)` and `θ₂=360°-θ₁` (see figure):
```rpl
Q=5E-6_C  L=3_m  r=5_cm  εr=1  θ₁='atan(L/2/r)' θ₂='360_°-θ₁'
if 'r < L/10' then
@ Expecting [ λ=1.66666 66666 7⁳⁻⁶ C/m Er=598 837.52392 7 N/C ]
'ROOT(ⒺE Field Finite Line;[λ;Er];[1_C/m;1_N/C])'
end
@ Keep
```
**Example 3**. Verify relative difference under condition `5_cm << 3_m` with the example of [E Field Infinite Line](#E Field Infinite Line)
```rpl
Er0 Er %Ch
@ Expecting -0.05550 93020 85
@ % of relative difference
```

### E Field Infinite Plate

The expression of the perpendicular electric field is constant over an infinite plate and can approximate the field at a distance `d` from a finite plate if it is very small compare to the dimensions (length or width `L`) of the plate. On the contrary if `d >> L`, `Ep` can be approximated if we consider the whole plate as being a point charge with `q = σ·A` (where `σ` is the surface charge density), see example 2 of [Coulomb’s Law & E Field](#Coulomb’s Law & E Field).

* To calculate `[Ep_N/C;σ_C/m^2]` (Electric Field; Linear charge density) at position `[d=5_mm]` above a square plate of width `[L=8_cm]` and surface `A=L^2` where `d << L` when `d < L/10` is verified:
```rpl
L=8_cm A='L^2' d=5_mm Q=6E-6_C  A=64_cm^2  εr=1
@ Expecting [ σ=0.00000 00937 5 C/cm↑2 Ep=52 941 049.9972 N/C ]
if 'd < L/10' then
 'ROOT(ⒺE Field Infinite Plate;[σ;Ep];[1_C/cm^2;1_N/C])'
end
```

### Ohm’s Law & Power

* To calculate `[R_Ω;P_W]` (Resistance; Power) from 2 known variables:
```rpl
V=24_V  I=16_A
@ Expecting [ R=1.5 Ω P=384 W ]
'ROOT(ⒺOhm’s Law & Power;[R;P];[1_Ω;1_W])'
```

### Volt Divider

* To calculate `[V1_V]` (Voltage) from 3 known variables:
```rpl
R1=40_Ω  R2=10_Ω  V=100_V
@ Expecting [ V1=80. V ]
'ROOT(ⒺVolt Divider;[V1];[1_V])'
```

### Current Divider

* To calculate `[I1_A]` (Current) from 3 known variables:
```rpl
R1=10_Ω  R2=6_Ω  I=15_A
@ Expecting [ I1=5.625 A ]
'ROOT(ⒺCurrent Divider;[I1];[1_A])'
```

### Wire Resistance

* To calculate `[R_Ω]` (Resistance) from 3 known variables:
```rpl
ρ=0.0035_Ω*cm  L=50_cm  A=1_cm^2
@ Expecting [ R=0.175 Ω ]
'ROOT(ⒺWire Resistance;[R];[1_Ω])'
```

### Resistivity & Conductivity

The electrical resistivity `ρ` of most materials changes with temperature. If the temperature `T` does not vary too much, a linear approximation can be used around the reference point (`ρ0`; `T0`).

* To calculate `[ρ_(Ω*m);σ_(S/m)]` (Resistivity; Conductivity) from 4 known variables:
```rpl
ρ0=1.68E-8_Ω*m  αT=4.04E-3_K^-1  T0=293,15_K  T=373,15_K
@ Expecting [ ρ=2.22297 6⁳⁻⁸ Ω·m σ=44 984 741.1758 S/m ]
'ROOT(ⒺResistivity & Conductivity;[ρ;σ];[1_(Ω*m);1_(S/m)])'
```

### Series & Parallel R

![Series & Parallel R](img/SeriesAndParallelR.bmp)

* To calculate `[Rs_Ω;Rp_Ω]` (Series & Parallel Resistances) from 2 known variables:
```rpl
R1=2_Ω  R2=3_Ω
@ Expecting [ Rs=5 Ω Rp=1.2 Ω ]
'ROOT(ⒺSeries & Parallel R;[Rs;Rp];[1_Ω;1_Ω])'
```

### Series & Parallel C

![Series & Parallel C](img/SeriesAndParallelC.bmp)

* To calculate `[Cs_μF;Cp_μF]` (Series & Parallel Capacitances) from 2 known variables:
```rpl
C1=2_μF  C2=3_μF
@ Expecting [ Cs=1.2 μF Cp=5 μF ]
'ROOT(ⒺSeries & Parallel C;[Cs;Cp];[1_μF;1_μF])'
```

### Series & Parallel L

![Series & Parallel L](img/SeriesAndParallelL.bmp)

* To calculate `[Ls_mH;Lp_mH]` (Series & Parallel Inductances) from 2 known variables:
```rpl
L1=17_mH  L2=16.5_mH
@ Expecting [ Ls=33.5 mH Lp=8.37313 43283 6 mH ]
'ROOT(ⒺSeries & Parallel L;[Ls;Lp];[1_mH;1_mH])'
```

### Capacitive Energy

* To calculate `[V_V;q_μC]` (Potential; Charge) from 2 known variables:
```rpl
E=0.025_J  C=20_μF
@ Expecting [ V=50. V q=1 000. μC ]
'ROOT(ⒺCapacitive Energy;[V;q];[1_V;1_μC])'
```

### Volumic Density Electric Energy

* To calculate `[uE_(J/m^3)]` (Volumic density electric energy) from 2 known variables:
```rpl
E=5_V/m  εr=1
@ Expecting [ uE=1.10677 34773 5⁳⁻¹⁰ J/m↑3 ]
'ROOT(ⒺVolumic Density Electric Energy;[uE];[1_(J/m^3)])'
```

### Inductive Energy

* To calculate `[I_A]` (Current) from 2 known variables:
```rpl
E=4_J L=15_mH
@ Expecting [ I=23.09401 07676 A ]
'ROOT(ⒺInductive Energy;[I];[1_A])'
```

### RLC Current Delay

![RLC Current Delay](img/RLCCurrentDelay.bmp)

* To calculate `[ω_r/s;φs_°;φp_°;XC_Ω;XL_Ω]` (Series & Parallel phase angles; Reactances of capacitor & inductance) from 4 known variables:
```rpl
f=107_Hz  C=80_μF  L=20_mH  R=5_Ω
@ Expecting [ ω=672.30082 7868 r/s φs=-45.82915 71488 ° φp=-5.87715 65317 1 ° XC=18.59286 71836 Ω XL=13.44601 65574 Ω ]
'ROOT(ⒺRLC Current Delay;[ω;φs;φp;XC;XL];[1_r/s;1_°;1_°;1_Ω;1_Ω])'
```

### DC Capacitor Current

These equations approximate the dc current required to charge the voltage on a capacitor in a certain time interval.

* To calculate `[ΔV_V;Δt_s;tf_s]` (Voltage difference; Time difference; Final time) from 5 known variables:
```rpl
C=15_μF  Vi=2.3_V  Vf=3.2_V  I=10_A  ti=0_μs
@ Expecting [ ΔV=0.9 V Δt=1.35 μs tf=1.35 μs ]
'ROOT(ⒺDC Capacitor Current;[ΔV;Δt;tf];[1_V;1_μs;1_μs])'
```

### Capacitor Charge

* To calculate `[q_C]` (Voltage difference; Time difference; Final time) from 2 known variables:
```rpl
C=20_μF  V=100_V
@ Expecting [ q=0.002 C ]
'ROOT(ⒺCapacitor Charge;[q];[1_C])'
```

### DC Inductor Voltage

These equations approximate the dc voltage induced in an inductor by a change in current in a certain time interval.

* To calculate `[ΔIL_A;ILf_A;tf_μs]` (Current difference; Final current; Final time) from 5 known variables:
```rpl
L=100_mH  V=52_V  Δt=32_μs  ILi=23_A  ti=0_μs
@ Expecting [ ΔIL=-1.664⁳⁻² A ILf=22.98336 A tf=32 μs ]
'ROOT(ⒺDC Inductor Voltage;[ΔIL;ILf;tf];[1_A;1_A;1_μs])'
```

### RC Transient

![RC Transient](img/RCTransient.bmp)

* To calculate `[V_V]` (Voltage) from 5 known variables:
```rpl
Vi=0_V  C=50_μF  Vf=10_V  R=100_Ω  t=2_ms
@ Expecting [ V=3.29679 95396 4 V ]
'ROOT(ⒺRC Transient;[V];[1_V])'
```

### RL Transient

![RL Transient](img/RLTransient.bmp)

* To calculate `[I_A]` (Current) from 5 known variables:
```rpl
Vi=0_V  Vf=5_V  R=50_Ω  L=50_mH  t=75_μs
@ Expecting [ I=7.22565 13671 4⁳⁻³ A ]
'ROOT(ⒺRL Transient;[I];[1_A])'
```

### Resonant Frequency

* To calculate `[ω₀;Qs;Qp;f0]` (Resonant angular velocity; Parallel & Series quality factors; Resonant frequency) from 3 known variables:
```rpl
L=500_mH  C=8_μF  R=10_Ω
@ Expecting [ ω₀=500. r/s Qs=25. Qp=0.04 f0=79.57747 15459 Hz ]
'ROOT(ⒺResonant Frequency;[ω₀;Qs;Qp;f0];[1_r/s;1;1;1_Hz])'
```

### Plate Capacitor

![Plate Capacitor](img/PlateCapacitor.bmp)

* To calculate `[d_cm;ΔV_V;Ein_(N/C);σ_(μC/m^2)]` (Distance; Voltage; Internal E field; Surface charge density) from 4 known variables:
```rpl
C=25_μF  εr=2.26  A=1_cm^2  Q=75_μC
@ Expecting [ d=80.04185 7882 pm σ=750 000. μC/m↑2 Ein=3.74803 89378 6⁳¹⁰ N/C ΔV=3. V ]
'ROOT(ⒺPlate Capacitor;[d;σ;Ein;ΔV];[1_pm;1_(μC/m^2);1_(N/C);1_V])'
```

### Cylindrical Capacitor

![Cylindrical Capacitor](img/CylindricalCapacitor.bmp)

* To calculate `[C_μF;ΔV_V]` (Capacitance; Voltage) from 5 known variables:
```rpl
εr=1  Q=75_μC  ro=1_cm  ri=.999_cm  L=10_cm
@ Expecting [ C=5 560.46819 203 pF ΔV=13 488.07284 02 V ]
'ROOT(ⒺCylindrical Capacitor;[C;ΔV];[1_pF;1_V])'
```

### Solenoid Inductance

![Solenoid Inductance](img/SolenoidInductance.bmp)

* To calculate `[L_mH]` (Inductance) from 4 known variables:
```rpl
μr=2.5  n=40_1/cm  A=0.2_cm^2  h=3_cm
@ Expecting [ L=0.03015 92894 7 mH ]
'ROOT(ⒺSolenoid Inductance;[L];[1_mH])'
```

### Toroid Inductance

![Toroid Inductance](img/ToroidInductance.bmp)

* To calculate `[L_mH]` (Inductance) from 4 known variables:
```rpl
μr=1  N=5000  h=2_cm  ri=2_cm  ro=4_cm
@ Expecting [ L=69.31471 80468 mH ]
'ROOT(ⒺToroid Inductance;[L];[1_mH])'
```

### Sinusoidal Voltage

* To calculate `[ω_r/s;V_V]` (Angular velocity; Voltage) from 4 known variables:
```rpl
Vmax=110_V  t=30_μs  f=60_Hz  φ=15_°
@ Expecting [ ω=376.99111 8431 r/s V=29.66992 85671 V ]
'ROOT(ⒺSinusoidal Voltage;[ω;V];[1_r/s;1_V])'
```

### Sinusoidal Current

* To calculate `[I_A;f_Hz]` (Current; Frequency) from 4 known variables:
```rpl
t=3.2_s  Imax=10_A  ω=636_r/s  φ=30_°
@ Expecting [ f=101.22254 3806 Hz I=-0.28436 91656 8 A ]
'ROOT(ⒺSinusoidal Current;[f;I];[1_Hz;1_A])'
```

### Drift Speed & Current Density

* To calculate `[vd_m/s;J_(A/m^2);E_(V/m)]` (Drift speed; Current density; E field) from 5 known variables:
```rpl
I=1_A  n=8.5e28_(m^-3)  r=0.1_cm  A='Ⓒπ*(r_cm)^2'  ρ='Ⓒqe*n' σ='CONVERT(→NUM(Ⓒqe*(n_(m^-3))*40_(cm^2/(V*s)));1_S/m)'
@ Expect [ vd=2.33733 41683 6⁳⁻⁵ m/s J=31.83098 86184 A/cm↑2 E=5.84333 54209⁳⁻³ V/m ]
'ROOT(ⒺDrift Speed & Current Density;[vd;J;E];[1_m/s;1_(A/cm^2);1_(V/m)])'
```

### Electron & Hole Mobilities

In accordance with microscopic Ohm's law, the current density is proportional to the electric field. Holes and electrons therefore move at their average drift speeds during the mean free time between collisions. As long as the electric fields are not very high, the mobilities of holes and electrons are constant.

* To calculate `[μe_(cm^2/(V*s));μe_(cm^2/(V*s));J_(A/m^2);Je_(A/m^2);Jh_(A/m^2);σ_(S/m)]` (Electron & hole mobilities; Current densities; Conductivity) from 5 known variables:
```rpl
τc=4.09365 36801 40e-15_s meeff=1.09312 60456 68e-31 kg mheff=4.55469 18569 5e-31 kg nh=6.0e18_(m^-3) ne=1.04e19_(m^-3) E=6.0e-9_V/m
@ Expecting [ μe=60. cm↑2/(V·s) μh=14.4 cm↑2/(V·s) Je=5.99854 93177⁳⁻¹¹ A/m↑2 Jh=8.30568 36706 6⁳⁻¹² A/m↑2 J=6.82911 76847 6⁳⁻¹¹ A/m↑2 σ=0.01138 18628 08 S/m ]
'ROOT(ⒺElectron & Hole Mobilities;[μe;μh;Je;Jh;J;σ];[1_(cm^2/(V*s));1_(cm^2/(V*s));1_(A/m^2);1_(A/m^2);1_(A/m^2);1_(S/m)])'
```

## Fluids

The 30 variables in the Fluids section are:

* `ε`: Roughness (dim.: length)
* `μ`: Dynamic viscosity (dim.: force·time/volume, in SI: N·s/m^3)
* `ρ`: Density (dim.: mass/volume, in SI: kg/m^3)
* `ΔP`: Pressure change (dim.: force/area, in SI: pascal, Pa)
* `Δy`: Height change
* `ΣK`: Total fitting coefficients
* `A`: Cross-sectional area
* `A1`: Initial cross-sectional area
* `A2`: Final cross-sectional area
* `D`: Diameter
* `D1`: Initial diameter
* `D2`: Final diameter
* `f`: Fanning friction factor
* `h`: Depth relative to P0 reference depth
* `hL`: Head loss (dim.: area/time^2, in SI: m^2/s^2)
* `L`: Length
* `M`: Mass flow rate (dim.: mass/time, in SI: kg/s)
* `n`: Kinematic viscosity (dim.: force·time/volume, in SI: N·s/m^3)
* `P`: Pressure at `h` (dim.: force/area, in SI: pascal, Pa)
* `P0`: Reference pressure (dim.: force/area, in SI: pascal, Pa)
* `P1`: Initial pressure (dim.: force/area, in SI: pascal, Pa)
* `P2`: Final pressure (dim.: force/area, in SI: pascal, Pa)
* `Q`: Volume flow rate (dim.: volume/time, in SI: m^3/s)
* `Reynolds`: Reynolds number
* `v1`: Initial velocitie
* `v2`: Final velocitie
* `vavg`: Average velocity
* `W`: Power input (dim.: energy/time, in SI: watt, W)
* `y1`: Initial height
* `y2`: Final height

### Pressure At Depth

This equation describes hydrostatic pressure for an incompressible fluid. Depth `h` is positive downwards from the reference.

![Pressure At Depth](img/PressureAtDepth.bmp)

* To calculate `[P_kPa]` (Pressure) from 3 known variables:
```rpl
h=100_m  ρ=1025.1817_kg/m^3  P0=1_atm
@ Expecting [ P=1 106.68481 183 kPa ]
'ROOT(ⒺPressure at Depth;[P];[1_kPa])'
```

### Bernoulli Equation

These equations represent the streamlined flow of an incompressible fluid.

![Bernoulli Equation](img/BernoulliEquation.bmp)

* To calculate `[A1_in^2;ΔP_psi;Δy_ft;Q_ft^3/min;M_lb/min;v2_ft/s;A2_in^2;D2_in]` (Initial cross-sectional area; Pressure change; Height change; Volume & Mass flow rates; Final velocity; Final cross-sectional area; Final diameter) from 7 known variables:
```rpl
P2=25_psi  P1=75_psi  y2=35_ft  y1=0_ft  D1=18_in  ρ=64_lb/ft^3  v1=100_ft/s
@ Expect [ A1=254.46900 4941 in↑2 ΔP=-50. psi Δy=35. ft Q=10 602.87520 59 ft↑3/min M=678 584.01317 5 lb/min v2=122.42131 1569 ft/s A2=207.86332 19 in↑2 D2=16.26836 81217 in ]
'ROOT(ⒺBernoulli Equation;[A1;ΔP;Δy;Q;M;v2;A2;D2];[1_in^2;1_psi;1_ft;1_ft^3/min;1_lb/min;1_ft/s;1_in^2;1_in])'
```

### Flow with Losses

These equations extend Bernoulli’s equation to include power input (or output) and head loss.

![Flow with Losses](img/FlowwithLosses.bmp)

* To calculate `[A1_in^2;ΔP_psi;Δy_ft;Q_ft^3/min;M_lb/min;v2_ft/s;A2_in^2;D2_in]` (Initial cross-sectional area; Pressure change; Height change; Volume & Mass flow rates; Final velocity; Final cross-sectional area; Final diameter) from 9 known variables:
```rpl
P2=30_psi  P1=65_psi  y2=100_ft  y1=0_ft  ρ=64_lb/ft^3  D1=24_in  hL=2.0_(ft/s)^2  W=25_hp  v1=100_ft/s
@ Expecting [ A1=452.38934 2117 in↑2 ΔP=-35 psi Δy=100 ft Q=18 849.55592 15 ft↑3/min M=1 206 371.57898 lb/min v2=93.12684 14502 ft/s A2=485.77760 7264 in↑2 D2=24.86988 66004 in ]
'ROOT(ⒺFlow with Losses;[A1;ΔP;Δy;Q;M;v2;A2;D2];[1_in^2;1_psi;1_ft;1_ft^3/min;1_lb/min;1_ft/s;1_in^2;1_in])'
```

### Flow In Full Pipes

These equations adapt Bernoulli’s equation for flow in a round, full pipe, including power input (or output) and frictional losses (with the Fanning friction factor `f`).

![Flow In Full Pipes](img/FlowInFullPipes.bmp)

* To calculate `[ΔP_Psi;Δy_ft;A_in^2;n_ft^2/s;Q_ft^3/min;M_lb/min;Reynolds;f;W_hp]` (Pressure & Height changes; Cross-sectional area; Kinematic viscosity; Volume & Mass flow rates; Reynolds number; Fanning factor; Power input) from 11 known variables:
```rpl
ρ=62.4_lb/ft^3  D=12_in  vavg=8_ft/s  P2=15_psi  P1=20_psi  y2=40_ft  y1=0_ft  μ=0.00002_lbf*s/ft^2  ΣK=2.25  ϵ=0.02_in  L=250_ft
@ Expecting [ ΔP=-5 psi Δy=40 ft A=113.09733 5529 in↑2 n=1.03121 95050 1⁳⁻⁵ ft↑2/s Q=376.99111 8431 ft↑3/min M=23 524.24579 01 lb/min Reynolds=775 780.51628 2 f=5.64955 03789 4⁳⁻³ W=25.88975 51791 hp ]
'ROOT(ⒺFlow In Full Pipes;[ΔP;Δy;A;n;Q;M;Reynolds;f;W];[1_psi;1_ft;1_in^2;1_ft^2/s;1_ft^3/min;1_lb/min;1;1;1_hp])'
```

This is the example of the HP 50g manual, which gives W = 25.8897 hp.

## Forces and Energy

The 37 variables in the Force and Energy section are:

* `α`: Angular acceleration (dim.: angle/time^2, in SI: r/s^2)
* `ω`: Angular velocity (dim.: angle/time, in SI: r/s))
* `ωi`: Initial angular velocitie (dim.: angle/time, in SI: r/s)
* `ωf`: Final angular velocitie (dim.: angle/time, in SI: r/s)
* `ρ`: Fluid density (dim.: mass/volume, in SI: kg/m^3)
* `τ`: Torque (dim.: force·length, in SI: N·m)
* `θ`: Angular displacement (dim.: angle, in SI: r)
* `A`: Projected area relative to flow
* `ar`: Centripetal acceleration at `r`
* `at`: Tangential acceleration at `r`
* `Cd`: Drag coefficient
* `E`: Energy (dim.: force·length, in SI: joule, J)
* `F`: Force at `r` or `x`, or Spring force ([Hooke’s Law](#Hooke’s Law)), or Attractive
force ([Law of Gravitation](#Gravitation Law)), or Drag force ([Drag force](#Drag force))
* `I`: Moment of inertia (dim.: mass·length^2, in SI: kg·m^2)
* `k`: Spring constant (dim.: force/length, in SI: N/m)
* `Ki`: Initial kinetic energy (dim.: force·length, in SI: joule, J)
* `Kf`: Final kinetic energy (dim.: force·length, in SI: joule, J)
* `m`: Mass
* `m1`: First mass
* `m2`: Second mass
* `N`: Rotational speed (dim.: turn/time, in SI: rpm)
* `Ni`: Initial rotational speed (dim.: turn/time, in SI: rpm)
* `Nf`: Final rotational speed (dim.: turn/time, in SI: rpm)
* `P`: Instantaneous power (dim.: energy/time, in SI: watt, W)
* `Pavg`: Average power (dim.: energy/time, in SI: watt, W)
* `r`: Radius from rotation axis, or Separation distance ([Law of Gravitation](#Gravitation Law))
* `t`: Time
* `v`: Velocity
* `vf`: Final velocity
* `v1f`: First final velocity
* `v2f`: Second final velocity
* `vi`: Initial velocity
* `v1i`: Initial velocity of mass `m1`
* `W`: Work (dim.: force·length, in SI: joule, J)
* `x`: Displacement
* `UGi`: Initial gravitational potential energy (dim.: force·length, in SI: joule, J)
* `UGf`: Final gravitational potential energy (dim.: force·length, in SI: joule, J)

### Linear Mechanics

* To calculate `[F_lbf;Ki_ft*lbf;vf_ft/s;Kf_ft*lbf;W_ft*lbf;x_ft;Pavg_hp]` (Force at `x`; Initial kinetic energy; Final speed; Final kinetic energy; Work; Average Power) from 4 known variables:
```rpl
t=10_s  m=50_lb  a=12.5_ft/s^2  vi=0_ft/s
@ Expecting [ F=19.42559 38572 lbf Ki=0. ft·lbf vf=125. ft/s Kf=12 140.99616 08 ft·lbf W=12 140.99616 08 ft·lbf x=625. ft Pavg=2.20745 38474 1 hp ]
@ Note Ki is approximately 0
'ROOT(ⒺLinear Mechanics;[F;Ki;vf;Kf;W;x;Pavg];[1_lbf;1_ft*lbf;1_ft/s;1_ft*lbf;1_ft*lbf;1_ft;1_hp])'
```

### Angular Mechanics

* To calculate `[τ_ft*lbf;Ki_ft*lbf;W_ft*lbf;Kf_ft*lbf;at_ft/s^2;Ni_rpm;ωf_r/min;t_min;Nf_rpm;Pavg_hp]` (Torque; Initial kinetic energy; Work; Final kinetic energy; Tangential acceleration; Initial rotational speed; Final angular velocity; Time; Final rotational speed; Average power) from 5 known variables:
```rpl
I=1750_lb*in^2  θ=360_°  r=3.5_in  α=10.5_r/min^2  ωi=0_r/s
@ Expecting [ τ=1.10168 29849 6⁳⁻³ ft·lbf Ki=0. ft·lbf W=6.92207 83442 6⁳⁻³ ft·lbf Kf=6.92207 83442 6⁳⁻³ ft·lbf at=8.50694 44444 4⁳⁻⁴ ft/s↑2 Ni=0. rpm ωf=11.48681 38076 r/min t=1.09398 22673 9 min Nf=0.29096 43928 17 rpm Pavg=1.91739 80792 8⁳⁻⁷ hp ]
'ROOT(ⒺAngular Mechanics;[τ;Ki;W;Kf;at;Ni;ωf;t;Nf;Pavg];[1_ft*lbf;1_ft*lbf;1_ft*lbf;1_ft*lbf;1_ft/s^2;1_rpm;1_r/min;1_min;1_rpm;1_hp])'
```

### Centripetal Force

* To calculate `[ω_r/s;F_N;v_m/s;ar_m/s]` (Angular velocity; Force; Velocity; Centripetal accélération at `r`) from 3 known variables:
```rpl
m=1_kg  r=5_cm  N=2000_Hz
@ Expecting [ ω=12 566.37061 44 r/s F=7 895 683.52087 N v=628.31853 0718 m/s ar=7 895 683.52087 m/s↑2 ]
'ROOT(ⒺCentripetal Force;[ω;F;v;ar];[1_r/s;1_N;1_m/s;1_m/s^2])'
```

### Hooke’s Law

The force is that exerted by the spring.

![Hooke’s Law](img/HookesLaw.bmp)

* To calculate `[F_lbf;W_ft*lbf]` (Force; Work) from 2 known variables:
```rpl
k=1725_lbf/in  x=1.25_in
@ Expecting [ F=-2 156.25 lbf W=-112.30468 75 ft·lbf ]
'ROOT(ⒺHooke’s Law;[F;W];[1_lbf;1_ft*lbf])'
```

### 1D Elastic Collisions

![1D Elastic Collisions](img/1DElasticCollisions.bmp)

* To calculate `[v1f_m/s;v2f_m/s]` (Final velocities of mass `m1` & `m2`) from 3 known variables:
```rpl
m1=10_kg  m2=25_kg  v1i=100_m/s
@ Expecting [ v1f=-42.85714 28571 m/s v2f=57.14285 71429 m/s ]
'ROOT(Ⓔ1D Elastic Collisions;[v1f;v2f];[1_m/s;1_m/s])'
```

### Drag Force

* To calculate `[F_N]` (Drag force) from 4 known variables:
```rpl
Cd=0.05  ρ=1000_kg/m^3  A=7.5E6_cm^2  v=35_m/s
@ Expecting [ F=22 968 750. N ]
'ROOT(ⒺDrag Force;[F];[1_N])'
```

### Gravitation Law

* To calculate `[F_N;UGf_J;UGi_J;W_J]` (Gravitational force; Work; Final & Initial potential energy) from 5 known variables:
```rpl
m1=2E15_kg  m2=2E18_kg  r=1000000_km  ri=1000000_km  rf=5000000_km
@ Expecting [ F=266 972. N UGf=-5.33944⁳¹³ J UGi=-2.66972⁳¹⁴ J W=2.13577 6⁳¹⁴ J ]
'ROOT(ⒺGravitation Law;[F;UGf;UGi;W];[1_N;1_J;1_J;1_J])'
```

### RelativityMassEnergy

### Relativity Mass Energy

* To calculate `[E_J]` (Relativistic energy) from 1 known variable:
```rpl
m=9.1E-31_kg
@ Expecting [ E=8.17867 21265 1⁳⁻¹⁴ J ]
'ROOT(ⒺRelativity Mass Energy;[E];[1_J])'
```

## Gases

The 38 variables in the Gases section are:

* `λ`: Mean free path (dim.: length)
* `ρ`: Flow density (dim.: mass/volume, in SI: kg/m^3)
* `ρr`: Reduced state factor
* `ρri`: Initial reduced state factor
* `ρrf`: Final reduced state factor
* `ρ0`: Stagnation density (dim.: mass/volume, in SI: kg/m^3)
* `A`: Flow area
* `At`: Throat area
* `d`: Molecular diameter
* `k`: Specific heat ratio
* `M`: Mach number
* `m`: Mass
* `MW`: Molecular weight (dim.: mass/mole, in SI: g/gmol)
* `n`: Number of moles, or Polytropic constant ([Polytropic Processes](#Polytropic Processes))
* `P`: Pressure, or Flow pressure ([Isentropic Flow](#Isentropic Flow)) (dim.: force/area, in SI: pascal, Pa)
* `P0`: Stagnation pressure (dim.: force/area, in SI: pascal, Pa)
* `Pc`: Pseudocritical pressure (dim.: force/area, in SI: pascal, Pa)
* `Pin`: Initial pressure (dim.: force/area, in SI: pascal, Pa)
* `Pf`: Final pressure (dim.: force/area, in SI: pascal, Pa)
* `Pr`: Reduced pressure
* `Pri`: Initial reduced ressure
* `Prf`: Final reduced pressure
* `T`: Temperature, or Flow temperature ([Isentropic Flow](#Isentropic Flow))
* `T0`: Stagnation temperature
* `Tc`: Pseudocritical temperature
* `Tr`: Reduced temperature
* `Tri`: Initial reduced temperature
* `trf`: Final reduced temperature
* `Ti`: Initial temperature
* `Tf`: Final temperature
* `V`: Volume
* `Vi`: Initial volume
* `Vf`: Final volume
* `vrms`: Root-mean-square (rms) velocity
* `W`: Work (dim.: force·length, in SI: joule, J)
* `Z`: Gas compressibility correction factor
* `Zi`: Initial gas compressibility correction factor
* `Zf`: Final gas compressibility correction factor

### IdealGas

### Ideal Gas

* To calculate `[n_mol;m_kg]` (Number of moles; Mass) from 4 known variables:
```rpl
T=16.85_°C  P=1_atm  V=25_l  MW=36_g/mol
@ Expecting [ n=1.05056 86529 9 mol m=3.78204 71507 7⁳⁻² kg ]
'ROOT(ⒺIdeal Gas;[n;m];[1_mol;1_kg])'
```

### Ideal Gas Law Change

* To calculate `[Vf_l]` (Volume final) from 5 known variables:
```rpl
Pin=1.5_kPa  Pf=1.5_kPa  Vi=2_l  Ti=100_°C  Tf=373.15_K
@ Expecting [ Vf=2. l ]
'ROOT(ⒺIdeal Gas Law Change;[Vf];[1_l])'
```

### Isothermal Expansion

These equations apply to an ideal gas.

* To calculate `[m_kg;W_J]` (Mass; Work) from 5 known variables:
```rpl
Vi=2_l  Vf=125_l  T=300_°C  n=0.25_mol  MW=64_g/mol
@ Expecting [ m=0.016 kg W=4 926.46608 432 J ]
'ROOT(ⒺIsothermal Expansion;[m;W];[1_kg;1_J])'
```

### Polytropic Processes

These equations describe a reversible pressure-volume change of an ideal gas such that `P·Vn` is constant. Special cases include isothermal processes (`n = 1`), isentropic processes (`n = k`, the specific heat ratio), and constant-pressure processes (`n = 0`).

* To calculate `[n_1;Tf_°F]` (Polytropic number; Final temperature) from 5 known variables:
```rpl
Pin=15_psi  Pf=35_psi  Vi=1_ft^3  Vf=0.50_ft^3  Ti=75_°F
@ Expecting [ n=1.22239 24213 4 Tf=346.54537 037 K ]
'ROOT(ⒺPolytropic Processes;[n;Tf];[1;1_K])'
```

### Isentropic Flow

![Isentropic Flow](img/IsentropicFlow.bmp)

The calculation differs at velocities below and above Mach 1. The Mach number is based on the speed of sound in the compressible fluid.

* To calculate `[P_kPa;ρ_kg/m^3;At_cm^2]` (Flow pressure; Flow density; Throat area) from 7 known variables:
```rpl
k=2  M=0.9  T0=26.85_°C  T=373.15_K  ρ0=100_kg/m^3  P0=100_kPa  A=1_cm^2
@ Expecting [ P=154.71213 6111 kPa ρ=124.38333 3333 kg/m↑3 At=0.99280 71853 34 cm↑2 ]
'ROOT(ⒺIsentropic Flow;[P;ρ;At];[1_kPa;1_kg/m^3;1_cm^2])'
```

### Real Gas Law

These equations adapt the ideal gas law to emulate real-gas behavior.

* To calculate `[Z_1;n_mol;m_kg]` (Gas compressibility correction factor; Number of mole; Mass) from 7 known variables:
```rpl
Pc=48_atm  Tc=298_K  P=5_kPa  V=10_l  MW=64_g/mol  T=348.15_K
@ Expecting [ Z=0.99977 57972 69 n=1.72769 39032 1⁳⁻² mol m=1.10572 40980 5⁳⁻³ kg ]
'ROOT(ⒺReal Gas Law;[Z;n;m];[1;1_mol;1_kg])'
```

### Real Gas State Change

This equation adapts the ideal gas state-change equation to emulate real-gas behavior.

* To calculate `[Zi_1;Zf_1;Vf_l]` (Initial & Final gas compressibility correction factor; Final volume) from 7 known variables:
```rpl
Pc=48_atm  Pin=100_kPa  Pf=50_kPa  Ti=348.15_K  Tc=298_K  Vi=10_l  Tf=523.15_K
@ Expecting [ Zi=0.99550 62096 36 Zf=0.99938 68303 14 Vf=30.17028 92973 l ]
'ROOT(ⒺReal Gas State Change;[Zi;Zf;Vf];[1;1;1_l])'
```

### Kinetic Theory

These equations describe properties of an ideal gas.

* To calculate `[vrms_m/s;n_mol;m_kg;λ_nm]` (Root-mean-square velocity; Number of mole; Mean free path) from 7 known variables:
```rpl
P=100_kPa  V=2_l  T=300_K  MW=18_g/mol  d=2.5_nm
@ Expecting [ vrms=644.76595 0487 m/s n=8.01815 70028 5⁳⁻² mol m=1.44326 82605 1⁳⁻³ kg λ=1.49162 49859 nm ]
'ROOT(ⒺKinetic Theory;[vrms;n;m;λ];[1_m/s;1_mol;1_kg;1_nm])'
```


## Heat transfer

The 31 variables in the Heat Transfer section are:

* `α`: Expansion coefficient (dim.: 1/temperature, in SI: K^-1)
* `δ`: Elongation (dim.: length)
* `λ1`: Lower wavelength limits (dim.: length)
* `λ2`: Upper wavelength limits (dim.: length)
* `λmax`: Wavelength of maximum emissive power (dim.: length)
* `ΔT`: Temperature difference
* `A`: Area
* `c`: Specific heat (dim.: energy/(mass·temperature), in SI: J/(kg·K))
* `eb12`: Emissive power in the range λ1 to λ2 (dim.: power/area, in SI: W/m^2)
* `eb`: Total emissive power (dim.: power/area, in SI: W/m^2)
* `f`: Fraction of emissive power in the range λ1 to λ2
* `h`: Convective heat-transfer coefficient (dim.: power/(area·temperature) in SI: W/(m^2·K))
* `h1`: Convective heat-transfer coefficient (dim.: power/(area·temperature) in SI: W/(m^2·K))
* `h3`: Convective heat-transfer coefficient (dim.: power/(area·temperature) in SI: W/(m^2·K))
* `k`: Thermal conductivity (dim.: power/(length·temperature) in SI: W/(m·K))
* `k1`: Thermal conductivity (dim.: power/(length·temperature) in SI: W/(m·K))
* `k2`: Thermal conductivity (dim.: power/(length·temperature) in SI: W/(m·K))
* `k3`: Thermal conductivity (dim.: power/(length·temperature) in SI: W/(m·K))
* `L`: Length
* `L1`: Length
* `L2`: Length
* `L3`: Length
* `m`: Mass
* `Q`: Heat capacity (dim.: force·length, in SI: joule, J)
* `qr`: Heat transfer rate (dim.: power=energy/time, in SI: watt, W)
* `T`: Temperature
* `Tc`: Cold surface temperature ([Conduction^](#Conduction)), or Cold fluid temperature ([Convection](#Convection))
* `Th`: Hot surface temperature, or Hot fluid temperature ([Conduction + Convection](#Conduction & Convection))
* `Ti`: Initial temperature
* `Tf`: Final temperature
* `U`: Overall heat transfer coefficient (dim.: power/(area·temperature) in SI: W/(m^2·K))

### Heat Capacity

* To calculate `[Tf_°C;c_kJ/(kg*K)]` (Final temperature; Specific heat) from 4 known variables:
```rpl
ΔT=15_°C  Ti=0_°C  m=10_kg  Q=25_kJ
@ Expecting [ Tf=15 °C c=0.16666 66666 67 kJ/(kg·K) ]
'ROOT(ⒺHeat Capacity;[Tf;c];[1_°C;1_kJ/(kg*K)])'
```

### Thermal Expansion

![Thermal Expansion](img/ThermalExpansion.bmp)

* To calculate `[α_K^-1;Ti_°C]` (Expansion coefficient; Initial temperature) from 4 known variables:
```rpl
ΔT=15_°C  L=10_m  Tf=25_°C  δ=1_cm
@ Expecting [ α=6.66666 66666 7⁳⁻⁵ K⁻¹ Ti=10 °C ]
'ROOT(ⒺThermal Expansion;[α;Ti];[1_K^-1;1_°C])'
```

### Conduction

![Conduction](img/Conduction.bmp)

* To calculate `[qr_W;ΔT_°C]` (Heat transfer rate; Temperature difference) from 5 known variables:
```rpl
Tc=25_°C  Th=75_°C  A=12.5_m^2  L=1.5_cm  k=0.12_W/(m*K)
@ Expecting [ qr=5 000. W ΔT=50 °C ]
'ROOT(ⒺConduction;[qr;ΔT];[1_W;1_°C])'
```

### Convection

![Convection](img/Convection.bmp)

* To calculate `[Th_°C;ΔT_°C]` (Hot surface temperature; Temperature difference) from 4 known variables:
```rpl
Tc=26.85_°C  A=200_m^2  h=0.005_W/(m^2*K)  qr=10_W
@ Expecting [ Th=36.85 °C ΔT=10. °C ]
'ROOT(ⒺConvection;[Th;ΔT];[1_°C;1_°C])'
```

### Conduction & Convection

If you have fewer than three layers, give the extra layers a zero thickness and any nonzero conductivity. The two temperatures are fluid temperatures – if instead you know a surface temperature, set the corresponding convective coefficient to 10^999999.

![Conduction + Convection](img/Conduction+Convection.bmp)

* To calculate `[Tc_°C;qr_W;U_W/(m^2*K)]` (Cold surface temperature; Heat transfer rate; Overall heat transfer coefficient) from 11 known variables:
```rpl
ΔT=35_°C  Th=55_°C  A=10_m^2  h1=0.05_W/(m^2*K)  h3=0.05_W/(m^2*K)  L1=3_cm  L2=5_cm  L3=3_cm  k1=0.1_W/(m*K)  k2=.5_W/(m*K)  k3=0.1_W/(m*K)
@ Expecting [ qr=8.59950 85995 1 W Tc=20 °C U=0.02457 00245 7 W/(m↑2·K) ]
'ROOT(ⒺConduction & Convection;[qr;Tc;U];[1_W;1_°C;1_W/(m^2*K)])'
```

### Black Body Radiation

F0λ(λ_m, T_K) is the black body emissive power Function which returns the fraction of total black-body emissive power at temperature `T_K` between wavelengths 0 and `λ_m`. It is the integral of the Planck distribution.

![Black Body Radiation](img/BlackBodyRadiation.bmp)

* To calculate `[λmax_nm;eb_W/m^2;f_1;eb12_W/m^2;q_W]` (Wavelength of maximal emission; Total emissive power; Fraction of emissive power between λ1 & λ2; Emissive power between λ1 & λ2; Heat transfer rate) from 4 known variables:
```rpl
T=1273,15_K  Tmax=1273,15_K  λ1=1000_nm  λ2=600_nm  A=1_cm^2
@ Expecting [ λmax=2 276.06484 325 nm eb=148 980.70811 W/m↑2 f=3.60911 40468 1⁳⁻³ eb12=537.68836 6343 W/m↑2 q=14.89807 0811 W ]
'ROOT(ⒺBlack Body Radiation;[λmax;eb;f;eb12;q];[1_nm;1_W/m^2;1;1_W/m^2;1_W])'
```


## Magnetism

The 28 variables in the Magnetism section are:

* `α1`: Subtended internal left angle relative to the top ends of the solenoid
* `α2`: Subtended internal right angle relative to the top ends of the solenoid
* `θ₁`: Subtended left angle relative to the top ends of the solenoid
* `θ₂`: Subtended right angle relative to the ends of the wire
* `θ`: Angle between the line of the magnetic field and the speed of the moving charge
* `μr`: Relative permeability
* `B`: Magnetic field (dim.: mass/(time^2·current), in SI: tesla, T)
* `d`: Separation distance
* `Dpitch`: Pitch of the helicoidal motion (dim.: length)
* `Fba`: Force
* `fc`: Cyclotron frequency (dim.: time^-1, in SI: hertx, Hz)
* `I`: Current (dim.: charge/time, in SI: ampere, A)
* `Ia`: Current (dim.: charge/time, in SI: ampere, A)
* `Ib`: Current (dim.: charge/time, in SI: ampere, A)
* `L`: Length
* `m`: Mass
* `N`: Total number of turns
* `nl`: Number of turns per unit length (dim.: length^-1)
* `q`: Charge of the moving charge (dim.: charge, in SI: coulomb, C)
* `r`: Distance from center of wire
* `Rc`: Radius of the circular part of the motion
* `ri`: Inside radius of toroid
* `ro`: Outside radius of toroid
* `rw`: Radius of wire
* `uB`: Volumic density of magnetic energy (dim.: energy/volume, in SI: J/m^3)
* `v`: Speed of the moving charge
* `T`: Period (dim.: time)
* `VH`: Hall tension (dim.: energy/charge, in SI: volt, V)

#### Straight Wire Infinite

The magnetic field expression differs depending upon whether the point at `r` is inside or outside the wire of radius `rw` and the calculations are done accordingly. The expression for the magnetic field at the distance `r` is approximately valid if the distance is such that `r << L` and therefore also applies for a wire of finite length `L` providing that `r < L/10` (see the following example 2 compared to example 2 of "Straight Wire Finite"). Note that if an electric current passes through a straight wire, one must use the following right-hand rule te determine the direction of the `B` field: when the thumb is pointed in the direction of conventional current (from positive to negative), the curled fingers will then point in the direction of the magnetic field (see fig.).


![Straight Wire Infinite](img/StraightWire.bmp)

* **Example 1.** Inside the wire, to calculate `[B_T]` (Magnetic field) from 4 known variables:
```rpl
μr=1  rw=0.25_cm  r=0.2_cm  I=25_A
@ Expecting [ B=1.59999 99997 9⁳⁻³ T ]
'ROOT(ⒺStraight Wire Infinite;[B];[1_T])'
```

* **Example 2.** Outside the wire, to calculate `[B_T]` (Magnetic field) from 4 known variables:
```rpl
μr=1  rw=0.25_cm  r=5_cm  I=25_A
@ Expecting [ B=9.99999 99986 8⁳⁻⁵ T ]
'ROOT(ⒺStraight Wire Infinite;[B];[1_T])'
@ Save B for later
```

The code below saves the reference value for comparison with the example 2 in [B Field Finite Wire](#Straight Wire Finite):
```rpl
@ Save the reference value for comparison below
B0=B
```

#### Straight Wire Finite

The expression for the magnetic field at the distance `r` depends on the subtended angles `θ₁` and `θ₂` relative to the ends of the wire of finite length `L`. The magnetic field expression differs depending upon whether the point at `r` is inside or outside the wire of radius `rw` and the calculations are done accordingly.

![B Field From Finite Wire](img/B_Field_From_Finite_Wire.bmp)

* **Example 1.** To calculate `[B_T]` (Magnetic field) from 6 known variables:
```rpl
μr=1_1  rw=0.25_cm  r=5_cm  I=25_A  θ₁=30_°  θ₂=150_°
@ Expecting [ B=8.66025 40367⁳⁻⁵ T ]
'ROOT(ⒺStraight Wire Finite;[B];[1_T])'
@ Save for test below
```

* **Example 2.** When 'r << L' which means 'r < L/10', we can verify that the value of B for a infinite wire approximates the exact value calculated for a finite wire of length 'L'.
```rpl
L=3_m  μr=1  rw=0.25_cm  r=5_cm  I=25_A  θ₁='atan(r/L/2)'  θ₂='180_°-θ₁'
if 'r < L/10' then
@ Expecting [ B=9.99965 27945 4⁳⁻⁵ T ]
'ROOT(ⒺStraight Wire Finite;[B];[1_T])'
end
@ Save for test below
```
Verify relative difference under condition `5_cm << 3_m` with the example 2 of [Straight Wire Infinite](#Straight Wire Infinite)
```rpl
B0 B %Ch
@ Expecting -3.47204 13877 8⁳⁻³
@ % of relative difference
```

#### Force Between Wires

The force between wires is positive for an attractive force (for currents having the same sign) and negative otherwise, corresponding to a repulsive force.

![Force Between Wires](img/ForceBetweenWires.bmp)

* To calculate `[Fba_N]` (Magnetic force) from 4 known variables:
```rpl
Ia=10_A  Ib=20_A  μr=1  L=50_cm  d=1_cm
@ Expecting [ Fba=1.99999 99997 4⁳⁻³ N ]
'ROOT(ⒺForce Between Wires;[Fba];[1_N])'
```

#### B Field In Infinite Solenoid

The expression for the magnetic field in the center is approximately valid if the radius of the solenoid < `L` and therefore also applies inside a solenoid of finite length `L`. The right-hand rule applies also here: when the fingers curl around the solenoid in the sense of the current, the thumb points in the direction of the magnetic field (see fig.).

![B Field In Infinite Solenoid](img/MagneticFieldInSolenoid.bmp)

* To calculate `[B_T]` (Magnetic field) from 3 known variables:
```rpl
μr=10  nl=5000_m^-1  I=1.25_A
@ Expecting [ B=0.07853 98163 29 T ]
'ROOT(ⒺB Field In Infinite Solenoid;[B];[1_T])'
@ Save B for later use
```
The code below saves the reference value for comparison with the example 2 in [B Field Finite Solenoid](#B Field In Finite Solenoid):
```rpl
@ Save the reference value for comparison below
B0=B
@ Save B0 for later use
```

#### B Field In Finite Solenoid

The expression for the magnetic field in the center depends on the subtended internal angles `α1` and `α2` relative to the top ends of the solenoid of finite length `L`.

![B Field In Finite Solenoid](img/B_Field_In_Finite_Solenoid.bmp)

* **Example 1.** Inside the wire, to calculate `[B_T]` (Magnetic field) from 5 known variables:
```rpl
μr=10  nl=5_mm^-1  I=1.25_A  α1=150_°  α2=30_°
@ Expecting [ B=0.06801 74761 5 T ]
'ROOT(ⒺB Field In Finite Solenoid;[B];[1_T])'
@ Save variables for later use
```

* **Example 2.** When `r << L` which means `r < L/10`, we can verify that the value of `B` for a infinite solenoid approximates the exact value calculated for a finite solenoid of length `L`.
```rpl
L=3_m  μr=10  r=10_cm  nl=5000_m^-1  I=1.25_A  α2='atan(r/L/2)'  α1='180_°-α2'
if 'r < L/10' then
@ Expecting [ B=0.07852 89102 94 T ]
'ROOT(ⒺB Field In Finite Solenoid;[B];[1_T])'
end
@ Save variables for later use
```
**Example 3**. Verify relative difference under condition 10_cm << 3_m with the example of [B Field In Infinite Solenoid](#B Field In Infinite Solenoid)
```rpl
B0 B %Ch
@ Expecting -0.01388 59960 4
@ % of relative difference
```

#### B Field In Toroid

The magnetic field `B` is calculated in the center of the torroid. The right-hand rule applies also here: when the fingers curl around the outer circle of the torroid following the sense of the current, the thumb points in the direction of the central magnetic field (see fig.).

![B Field In Toroid](img/MagneticFieldInToroid.bmp)

* To calculate `[B_T]` (Magnetic field) from 5 known variables:
```rpl
μr=10  N=50  ri=5_cm  ro=7_cm  I=10_A
@ Expecting [ B=1.66666 66664 5⁳⁻² T ]
'ROOT(ⒺB Field In Toroid;[B];[1_T])'
```

#### Hall Effect

When a conductor carrying a current (to the right) is suddenly plunged into a perpendicular magnetic field (towards the bottom), there is a deviation (towards the top) of the free electrons which unbalances the distribution of electric charges. This transfer of charges from top to bottom gives rise to an electric force which in return balances the magnetic force. And it is precisely the appearance of this new electric field which is revealed by the Hall voltage `VH` measured between the top and the bottom of the conductor (small multimeter on the right).

![Hall Effect](img/HallEffectVH.bmp)

* To calculate `[VH_V]` (Hall tension) from 5 known variables:
```rpl
n=5e28_(1/m^3)  B=0.641_T  q=1.60217 6634e-19_C  L=2_mm  I=10_A
@ Expecting [ VH=4.00080 73167 3⁳⁻⁷ V ]
'ROOT(ⒺHall Effect;[VH];[1_V])'
```

#### Cyclotron Motion

Under the perpendicular magnetic field, the moving charge has a circular trajectory and turns at the cyclotron frequency with the rotation period `T`.

![Cyclotron Motion](img/CyclotronBW.bmp)

* To calculate `[Rc_m;fc_Hz;T_s]` (Radius of the circular path; Cyclotron frequency; Period) from 4 known variables:
```rpl
m=1.67262 19259 5e-27_kg  B=0.8_T  q=1.60217 6634e-19_C  v=4.6e7_m/s
@ Expecting [ Rc=0.60028 18834 15 m fc=12 196 149.1501 Hz T=8.19930 93696 5⁳⁻⁸ s ]
'ROOT(ⒺCyclotron Motion;[Rc;fc;T];[1_m;1_Hz;1_s])'
```

#### Helicoidal Motion

Under the magnetic field lines (at angle `θ` with the speed vector), the moving charge has an helicoidal trajectory of pitch `Dpitch`, radius `Rc` and period `T`.

![Helicoidal Motion](img/HelicoidalMotionBW.bmp)

* To calculate `[Rc_m;T_s;Dpitch_m]` (Radius of the circular path; Period, pitch of the helicoidal motion) from 4 known variables:
```rpl
m=1.67262 19259 5e-27_kg  B=0.8_T  q=1.60217 6634e-19_C  v=4.6e7_m/s  θ=30_°
@ Expecting [ Rc=0.30014 09417 08 m T=8.19930 93696 5⁳⁻⁸ s Dpitch=3.26637 26955 m ]
'ROOT(ⒺHelicoidal Motion;[Rc;T;Dpitch];[1_m;1_s;1_m])'
```

#### Volumic Density Magnetic Energy

* To calculate `[uB_(J/m^3)]` (Volumic density of magnetic energy) from 2 known variables:
```rpl
μr=3.0  B=0.8_T
@ Expecting [ uB=84 882.63632 69 J/m↑3 ]
'ROOT(ⒺVolumic Density Magnetic Energy;[uB];[1_(J/m^3)])'
```


## Motion

The 38 variables in the Motion section are:

* `α`: Angular acceleration (dim.: angle/time^2, in SI: r/s^2)
* `ω`: Angular velocity ([Circular Motion](#Uniform Circular Motion)), or Angular velocity at `t` ([Angular Motion](#Angular Motion)) (dim.: angle/time, in SI: r/s)
* `ω₀`: Initial angular velocity (dim.: angle/time, in SI: r/s)
* `ρ`: Fluid density (dim.: mass/volume, in SI: kg/m^3)
* `θ`: Angular position at `t` (dim.: angle)
* `θ0`: Initial angular position ([Angular Motion](#Angular Motion)), or Initial vertical angle ([Projectile Motion](#Projectile Motion))
* `φ`: Latitude (dim.: angle)
* `a`: Acceleration
* `Ah`: Projected horizontal area
* `ar`: Centripetal acceleration at `r`
* `Cd`: Drag coefficient
* `fr`: Fraction of the terminal velocity `vt`
* `gloc`: local gravitational acceleration of a planet or star (dim.: length/time^2)
* `gearth`: local gravitational acceleration on Earth (dim.: length/time^2)
* `h`: altitude (dim.: length)
* `hmax`: maximum height of the projectile Motion
* `m`: Mass
* `Mp`: Planet or star mass
* `N`: Rotational speed (dim.: time^-1, in SI: hertz, Hz)
* `R`: Horizontal range ([Projectile Motion](#Projectile Motion)), or Planet or Star radius ([Object in Free Fall](#Object in Free Fall)) & ([Escape and Orbital Velocities](#Escape and Orbital Velocities))
* `r`: Radius
* `rc`: Radius of circular motion
* `t`: Time
* `tf`: Time of flight of a projectile
* `tfr`: time required to reach the fraction `fr` of the terminal velocity
* `v`: Velocity at `t` ([linear Motion](#linear Motion)), or Tangential velocity at `r` ([Circular Motion](#Uniform Circular Motion)), or Falling velocity at time `t` ([Terminal Velocity](#Terminal Velocity)) & ([Buoyancy & Terminal Velocity](#Buoyancy & Terminal Velocity))
* `v0`: Initial velocity
* `ve`: Escape velocity in a gravitational field
* `vcx`: Horizontal (component x) of velocity at `t`
* `vcy`: Vertical (component y) of velocity at `t`
* `vo`: Orbital velocity in a gravitational field
* `Vol`: Volume of the moving object
* `vt`: Terminal velocity reached in a vertical fall
* `x`: Horizontal position at `t`
* `x0`: Initial horizontal position
* `xfr`: Displacement during `tfr`
* `y`: Vertical position at `t`
* `y0`: Initial vertical position

#### Linear Motion

* To calculate `[a_m/s^2;v_m/s]` (Acceleration; Velocity at time `t`) from 4 known variables:
```rpl
x0=0_m  x=100_m  t=10_s  v0=1_m/s
@ Expecting [ a=1.8 m/s↑2 v=19. m/s ]
'ROOT(ⒺLinear Motion;[a;v];[1_m/s^2;1_m/s])'
```

#### Object In Free Fall

By definition, an object in free fall only experiences local gravitational acceleration `gloc`. This depends on the mass of the star or planet and the distance `r` center to center (where we assume that the position is greater than the radius of the mass). For the Earth, we can calculate an approximate value `gearth` of the acceleration of gravity as a function of latitude `φ` and for an altitude `h` low compared to the Earth's radius (typically: a few thousand meters, valid in commercial aviation).

* To calculate `[t_s;v_ft/s;r_m;gearth_m/s^2]` (Time; Velocity at time `t`; Radius; Acceleration of gravity at latitude `φ` & altitude `h`) from 7 known variables:
```rpl
y0=1000_ft  y=0_ft  v0=0_ft/s  gloc=9.80665_m/s↑2  φ=45_°  h=1000_m  Mp=5.9722e24_kg
@ Expecting [ t=7.88428 18533 5 s v=-253.66926 7182 ft/s r=6 375 433.14029 m gearth=9.80321 00310 8 m/s↑2 ]
'ROOT(ⒺObject In Free Fall;[t;v;r;gearth];[1_s;1_ft/s;1_m;1_m/s^2])'
```

#### Projectile Motion

During the time of flight `tf`, the motion of a projectile follows a symetric parabole of horizontal range `R` and of maximum height `hmax`.

![Projectile Motion](img/ProjectileMotion.bmp)

* To calculate `[R_ft;vcx_ft/s;vcy_ft/s;x_ft;y_ft;hmax_ft;tf_s]` (Range, Components `x` & `y` of velocity at time `t`; Positions `x` & `y` at time `t`; Maximum height; Time of flight) from 5 known variables:
```rpl
x0=0_ft  y0=0_ft  θ0=45_°  v0=200_ft/s  t=10_s
@ Expecting [ R=1 243.23800 686 ft vcx=141.42135 6237 ft/s vcy=-180.31912 9327 ft/s x=1 414.21356 237 ft y=-194.48886 5448 ft hmax=310.80950 1716 ft tf=8.79102 02528 1 s ]
'ROOT(ⒺProjectile Motion;[R;vcx;vcy;x;y;hmax;tf];[1_ft;1_ft/s;1_ft/s;1_ft;1_ft;1_ft;1_s])'
```

#### Angular Motion

* To calculate `[ω_r/min;Θ_°]` (Angular velocity at time `t`; Angular position at time `t`) from 4 known variables:
```rpl
θ0=0_°  ω₀=0_r/min  α=1.5_r/min^2  t=30_s
@ Expecting [ ω=0.75 r/min θ=10.74295 86587 ° ]
'ROOT(ⒺAngular Motion;[ω;θ];[1_r/min;1_°])'
```

#### Uniform Circular Motion

* To calculate `[ω_r/min;ar_ft/s^2;N_rpm]` (Angular velocity; Centripetal acceleration at `r`; Rotational speed) from 2 known variables:
```rpl
rc=25_in  v=2500_ft/s
@ Expecting [ ω=72 000. r/min ar=3 000 000. ft/s↑2 N=11 459.15590 26 rpm ]
'ROOT(ⒺUniform Circular Motion;[ω;ar;N];[1_r/min;1_ft/s^2;1_rpm])'
```

#### Terminal Velocity

Terminal velocity is the maximum speed attainable by an object as it falls through a fluid like air for instance. It is reached when the sum of the increasing drag force is equal to the downward force of gravity acting on the object (neglecting buoyancy), leading to a zero net force at the resulting terminal velocity.

* **Example 1**. For a falling big mass, to calculate `[vt_ft/s;v_ft/s;tfr_s;xfr_ft]` (Terminal velocity; Velocity at time `t`; Time required to reach the fraction `fr` of `vt`; Displacement during `tfr`) from 6 known variables:
```rpl
Cd=0.15  ρ=0.025_lb/ft^3  Ah=100000_in^2  m=1250_lb  t=5_s  fr=0.95
@ Expecting [ vt=175.74722 3631 ft/s v=127.18655 2185 ft/s tfr=10.00590 25332 s xfr=1 117.39339 247 ft ]
'ROOT(ⒺTerminal Velocity;[vt;v;tfr;xfr];[1_ft/s;1_ft/s;1_s;1_ft])'
```

* **Example 2**. For a human skydiving head first, to calculate `[vt_m/s;v_m/s;tfr_s;xfr_m]` (Terminal velocity; Velocity at time `t`; Time required to reach the fraction `fr` of `vt`; Displacement during `tfr`) from 6 known variables:
```rpl
Cd=0.7  ρ=1.29_kg/m^3  Ah=0.18_m^2  m=75_kg  t=5_s  fr=0.95
@ Expecting [ vt=312.11229 4878 ft/s v=147.99138 9715 ft/s tfr=17.76964 17471 s xfr=3 524.12177 429 ft ]
'ROOT(ⒺTerminal Velocity;[vt;v;tfr;xfr];[1_ft/s;1_ft/s;1_s;1_ft])'
```

#### Buoyancy & Terminal Velocity

Terminal velocity is the maximum speed attainable by an object as it falls through a fluid like air for instance. It is reached when the sum of the increasing drag force plus the buoyancy is equal to the downward force of gravity acting on the object, leading to a zero net force at the resulting terminal velocity. If the terminal velocity is found to be negative, the motion is upward because buoyancy dominates gravity (see example 2).

* **Example 1**. For a golf ball falling in water, to calculate `[vt_m/s;v_m/s;tfr_s;xfr_m]` (Terminal velocity; Velocity at time `t`; Time required to reach the fraction `fr` of `vt`; Displacement during `tfr`) from 8 known variables:
```rpl
Cd=0.5  ρ=1077,5_(kg/m^3)  ρf=1000_(kg/m^3)  d=4.282_cm  Ah=14.40068 68745_cm↑2  Vol=41.10916 07978_cm↑3  t=3e-2_s  fr=0.95
@ Expecting [ vt=0.29459 06011 51 m/s v=0.22419 40616 41 m/s tfr=0.05502 64783 43 s xfr=1.03003 49562 7⁳⁻² m ]
'ROOT(ⒺBuoyancy & Terminal Velocity;[vt;v;tfr;xfr];[1_m/s;1_m/s;1_s;1_m])'
```

* **Example 2**. For a CO2 bubble in a glass of champagne, to calculate `[vt_m/s;v_m/s;tfr_s;xfr_m]` (Terminal velocity; Velocity at time `t`; Time required to reach the fraction `fr` of `vt`; Displacement during `tfr`) from 8 known variables:
```rpl
Cd=0.01  ρ=1.98_(kg/m^3)  ρf=998_(kg/m^3)  d=0.1_cm  Ah=7.85398 16339 7e-3_cm↑2  Vol=5.23598 77559 8e-4_cm↑3  t=0.1_s  fr=0.95
@ Expecting [ vt=-1.14234 81034 5 m/s v=-0.79446 37698 68 m/s tfr=0.21337 88142 9 s xfr=-0.15488 56277 51 m ]
'ROOT(ⒺBuoyancy & Terminal Velocity;[vt;v;tfr;xfr];[1_m/s;1_m/s;1_s;1_m])'
```

#### Escape & Orbital Velocity

#### Escape and Orbital Velocities

The escape velocity is the speed required to completely free oneself from the gravitational field of a star, planet, etc. It is defined as the initial speed allowing you to move away to infinity. The orbital velocity is the speed nneded to maintain a stable circular orbit in a gravitational field.

* To calculate `[ve_m/s;vo_m/s]` (Escape velocity; Orbital velocity) from 2 known variables:
```rpl
Mp=1.5E23_lb  R=5000_mi
@ Expecting [ ve=3 485.55509 628 ft/s vo=2 464.65964 478 ft/s ]
'ROOT(ⒺEscape & Orbital Velocity;[ve;vo];[1_ft/s;1_ft/s])'
```


## Optics

The 40 variables in the Optics section are:

* `Δα`: Phase difference between top and bottom rays of light from a single slit (dim.: angle, in SI: r)
* `Δφ`: Phase difference between two rays of light separated by an angle θ (dim.: angle, in SI: r)
* `Δyint`: Distance between bright fringes on the interference screen
* `Δydiff`: Width of the central maximum of diffraction
* `λ`: Light wavelength
* `θ`: Angle between initial light polarisation direction and polarizer transmission axis ([Malus Law](#Malus Law)), or Angle subtended by two points separated by y on the screen and the middle of one slit ([2 Slits Young Interference](#2 Slits Young Interference)), or two slits ([One Slit Diffraction](#One Slit Diffraction))
* `θ0`: Acceptance angle to enter an optical fiber in the outer medium of refraction index `n0f`
* `θ₁`: Angle of incidence in the medium of refraction index n1
* `θ₂`: Angle of refraction in the medium of refraction index n2
* `θB`: Brewster angle
* `θc`: Critical angle
* `θr`: Rayleigh's criterion limiting
* `a`: Width of a diffraction slit
* `d`: Distance between two interference slits
* `E₀`: Incident light electrtc field
* `f`: Focal length
* `fx₀`: Frequency of the incident X-ray (dim.: time^-1, in SI: hertz, Hz)
* `fx`: Frequency of the transmitted X-ray (dim.: time^-1, in SI: hertz, Hz)
* `I`: Transmitted irradiance or polarized light radiance flux (dim.: power/area, in SI: W/m^2)
* `I₀`: Incident irradiance or polarized light radiance flux (dim.: power/area, in SI: W/m^2)
* `Ix`: Transmitted irradiance or polarized X rays radiance flux (dim.: power/area, in SI: W/m^2)
* `I₀x`: Incident irradiance or polarized X rays radiance flux (dim.: power/area, in SI: W/m^2)
* `m`: Magnification
* `n`: Index of refraction
* `n1`: Index of refraction of medium 1
* `n2`: Index of refraction of medium 2
* `nf0`: Index of refraction of the outer medium at the entry of an optic fiber
* `nf1`: Index of refraction of the core medum of an optic fiber
* `nf2`: Index of refraction of the cladding medium of an optic fiber
* `r`: Radius of curvature
* `r1`: Radius of curvature
* `r2`: Radius of curvature
* `u`: Distance to object
* `v`: Distance to image
* `v1`: Speed of light in medium of refraction index n1
* `v2`: Speed of light in medium of refraction index n2
* `vn`: Speed of light in medium of refraction index n
* `L`: distance to the observation screen or to the light detector
* `NA`: Numerical aperture of the optic fiber
* `y`: distance between two image points on the observation screen (perpendicular to the optical axis) or distance between two point source

For reflection and refraction problems, the focal length and radius of curvature are positive in the direction of the outgoing light (reflected or refracted). The object distance is positive in front of the surface. The image distance is positive in the direction of the outgoing light (reflected or refracted). The magnification is positive for an upright image.

#### Refraction Law

![Refraction Law](img/LawOfRefraction.bmp)

* To calculate `[θ₂_°;v1_m/s;v2_m/s]` (Refraction angle; Speed of light in media of refraction index `n1` & `n2`) from 3 known variables:
```rpl
n1=1  n2=1.333  θ₁=45_°
@ Expecting [ θ₂=32.03672 30399 ° v1=299 792 458 m/s v2=224 900 568.642 m/s ]
'ROOT(ⒺRefraction Law;[θ₂;v1;v2];[1_°;1_m/s;1_m/s])'
```

#### Critical Angle

![Critical Angle](img/CriticalAngle.bmp)

* To calculate `[θc_°;v1_m/s;v2_m/s]` (Critical angle; Speed of light in media of refraction index `n1` & `n2`) from 2 known variables:
```rpl
n1=1  n2=1.5
@ Expecting [ θc=41.81031 48958 ° v1=299 792 458 m/s v2=199 861 638.667 m/s ]
'ROOT(ⒺCritical Angle;[θc;v1;v2];[1_°;1_m/s;1_m/s])'
```

#### Fiber Optic

![Fiber Optic](img/FiberOpticBW.bmp)

* To calculate `[vf0_m/s;vf1_m/s;vf2_m/s;NA;θ0_°]` (Speed of light in media of refraction index `n1f` & `n2f`; Numerical aperture; Acceptance angle) from 3 known variables:
```rpl
nf0=1.2  nf1=1.5  nf2=1.45
@ Expecting [ vf0=249 827 048.333 m/s vf1=199 861 638.667 m/s vf2=206 753 419.31 m/s NA=0.32004 77394 95 θ0=18.66581 19909 ° ]
'ROOT(ⒺFiber Optic;[vf0;vf1;vf2;NA;θ0];[1_m/s;1_m/s;1_m/s;1;1_°])'
```

#### Brewster’s Law

The Brewster angle is the angle of incidence at which the reflected wave is completely polarized.

![Brewster’s Law](img/BrewstersLaw.bmp)

* To calculate `[θB_°;θ₂_°;v1_m/s;v2_m/s]` (Brewster input angle; Refraction angle; Speed of light in media of refraction index `n1` & `n2`) from 2 known variables:
```rpl
n1=1  n2=1.5
@ Expecting [ v1=299 792 458 m/s v2=199 861 638.667 m/s θB=56.30993 2474 ° θ₂=33.69006 7526 ° ]
'ROOT(ⒺBrewster’s Law;[v1;v2;θB;θ₂];[1_m/s;1_m/s;1_°;1_°])'
```

#### Spherical Reflection

![Spherical Reflection](img/SphericalReflection.bmp)

* To calculate `[m;f_cm]` (Magnification; Focal distance) from 3 known variables:
```rpl
u=10_cm  v=300_cm  r=19.35_cm
@ Expecting [ m=-30 f=9.67741 93548 4 cm ]
'ROOT(ⒺSpherical Reflection;[m;f];[1;1_cm])'
```

#### Spherical Refraction

![Spherical Refraction](img/SphericalRefraction.bmp)

* To calculate `[n2;v1_m/s;v2_m/s]` (Refraction index in medium 2, speed of light in media of refraction index `n1`, `n2`) from 4 known variables:
```rpl
u=8_cm  v=12_cm  r=2_cm  n1=1
@ Expecting [ n2=1.5 v1=299 792 458 m/s v2=199 861 638.667 m/s ]
'ROOT(ⒺSpherical Refraction;[n2;v1;v2];[1;1_m/s;1_m/s])'
```

#### Thin Lens

![Thin Lens](img/ThinLens.bmp)

* To calculate `[f_cm;v_cm;m;vn_m/s]` (Focal distance, distance to image, magnification, speed of light in media of refraction index `n`) from 4 known variables:
```rpl
r1=5_cm  r2=20_cm  n=1.5  u=50_cm
@ Expecting [ f=13.33333 33333 cm v=18.18181 81818 cm m=-0.36363 63636 36 vn=199 861 638.667 m/s ]
'ROOT(ⒺThin Lens;[f;v;m;vn];[1_cm;1_cm;1;1_m/s])'
```

#### Rayleigh’s Criterion

![Rayleigh’s Criterion](img/RayleighsCriterionBW.bmp)

* To calculate `[θr_°;y_m]` (Rayleigh’s criterion angle; Distance between two point source) from 3 known variables:
```rpl
λ=550_nm  d=9_mm  L=18.7_km
@ Expecting [ θr=4.27056 28265⁳⁻³ ° y=1.39381 16503 9 m ]
'ROOT(ⒺRayleigh’s Criterion;[θr;y];[1_°;1_m])'
```

#### Malus Law

If lineraly polarized light is incident on a perfect linear polarizer the transmitted light is the component at angle `θ` between the light polarisation direction and the polarizer transmission axis. The Malus law is given in terms of light irradiances. A relavistic version of the laws applies for X rays and more energetic electromagnetic radiations (with loss up to 10% in irradiance). The decrease in frequency (`fx < fx₀`) and therefore in energy (`h·fx`) of a transmitted photon is due to the movement of the interacting electron of the polarizer (Compton scattering).

![Malus Law](img/MalusLawBW.bmp)

* To calculate `[I_(W/m^2);Ix_(W/m^2),E₀_V/m]` (Polarized light radiance flux; Polarized radiance flux of emitted Xrays; Electric field) from 5 known variables:
```rpl
θ=30_°  I₀=10_(W/m^2)  fx₀=3e17_Hz  fx=2.7e17_Hz  I₀x=0.1_(W/m^2)
@ Expecting [ I=7.5 W/m↑2 Ix=0.06751 63889 32 W/m↑2 E₀=86.80210 98145 V/m ]
'ROOT(ⒺMalus Law;[I;Ix;E₀];[1_(W/m^2);1_(W/m^2);1_V/m])'
```

#### 2 Slits Young Interference

* To calculate `[Δφ_r;I_(W/m^2);y_m;Δyint_m]` (Phase difference between two rays of light separated by an angle θ; Irradiance of emitted light; Distance between two image points on the observation screen, Distance between bright fringes) from 5 known variables:
```rpl
L=2_m  d=800._μm  λ=600_nm  θ='ASIN(0.6*(λ_nm)/(d_μm))'  Imax=10_(W/m^2)
@ Expecting [ Δφ=3.76991 11843 1 r I=6.54508 49718 7 W/m↑2 y=9.00000 09112 5⁳⁻⁴ m Δyint=0.0015 m ]
'ROOT(Ⓔ2 Slits Young Interference;[Δφ;I;y;Δyint];[1_r;1_(W/m^2);1_m;1_m])'
```

#### One Slit Diffraction

* To calculate `[Δα_r;I_(W/m^2);y_m;Δydiff_m]` (Phase difference between top and bottom rays of light; Irradiance of emitted light; Distance between two image points on the observation screen; Width of the central maximum) from 5 known variables:
```rpl
L=3_m  a=1000._μm  λ=600_nm  θ='ASIN(0.3*(λ_nm)/(a_μm))'  Imax=10_(W/m^2)
@ Expecting [ Δα=1.88495 55921 5 r I=7.36839 72932 2 W/m↑2 y=5.40000 00874 8⁳⁻⁴ m Δydiff=0.0036 m ]
'ROOT(ⒺOne Slit Diffraction;[Δα;I;y;Δydiff];[1_r;1_(W/m^2);1_m;1_m])'
```


## Oscillations

The 25 variables in the Oscillations section are:

* `ω`: Angular frequency (dim.: angle/time, in SI: r!s)
* `ω₀`: Natural angular frequency (dim.: angle#time, in SI: r!s)
* `ωu`: Underdamped angular frequency (dim.: angle/time, in SI: r!s)
* `γ`: Reduced damping coefficient (dim.: angle/time, in SI: r/s)
* `φ`: Phase angle
* `θ`: Cone angle
* `a`: Acceleration at `t`
* `E`: Total energy (kinetic plus potential) (dim.: force·length, in SI: joule, J)
* `f`: Frequency (dim.: time^-1; in SI: hertz, Hz)
* `G`: Shear modulus of elasticity (dim.: pressure, in SI: pascal, Pa)
* `h`: Cone height
* `I`: Moment of inertia (dim.: mass·area, in SI: kg·m^2)
* `J`: Polar moment of inertia (dim.: length^4; in SI: m^4)
* `k`: Spring constant (dim.: force/length, in SI: N/m)
* `L`: Length of pendulum
* `m`: Mass
* `Q`: Quality factor
* `t`: Time
* `T`: Period, or Period for small amplitude ([Simple Pendulum](#Simple Pendulum))
* `Treal`: Real period for large amplitude ([Simple Pendulum](#Simple Pendulum))
* `v`: Velocity at `t`
* `x`: Displacement at `t`
* `xm`: Displacement amplitude
* `xh`: Displacement amplitude of harmonic motion
* `xp`: Resulting displacement amplitude of driven & damped oscillations

#### Mass‐Spring System

#### Mass-Spring System

![Mass-Spring System](img/MassSpringSystem.bmp)

* To calculate `[ω_(r/s);T_s;f_Hz]` (Angular frequency; Oscillation period; Frequency) from 2 known variables:
```rpl
k=20_N/m  m=5_kg
@ Expecting [ ω=2. r/s T=3.14159 26535 9 s f=0.31830 98861 84 Hz ]
'ROOT(ⒺMass‐Spring System;[ω;T;f];[1_(r/s);1_s;1_Hz])'
```

#### Simple Pendulum

![Simple Pendulum](img/SimplePendulum.bmp)

* **Example 1**. To calculate `[ω_(r/s);Treal_s;T_s;f_Hz]` (Angular frequency; Real period for large amplitude; Period for small amplitude; Frequency) from 2 known variables:
```rpl
L=15_cm  θmax=80_°
@ Expecting [ ω=8.08564 57173 6 r/s  Treal=0.88361 42622 96 s   T=0.77707 89775 87 s  f=1.28687 04840 1 Hz ]
'ROOT(ⒺSimple Pendulum;[ω;Treal;T;f];[1_(r/s);1_s;1_s;1_Hz])'
```

* **Example 2**.
```rpl
@ Without Treal, MSOLVER works fine for the remaining 3 unknowns:
L=15_cm  θmax=80_°
@ Expecting [ ω=8.08564 57173 6 r/s T=0.77707 89775 87 s f=1.28687 04840 1 Hz ]
'ROOT(ⒺSimple Pendulum;[ω;T;f];[1_(r/s);1_s;1_Hz])'
```

#### Conical Pendulum

![Conical Pendulum](img/ConicalPendulum.bmp)

* To calculate `[θ_°;ω_r/s;T_s;f_Hz]` (Cone angle; Angular frequency; Oscillation period; Frequency) from 2 known variables:
```rpl
L=25_cm  h=20_cm
@ Expecting [ θ=36.86989 76458 ° ω=7.00237 45972 3 r/s T=0.89729 35137 83 s f=1.11446 25305 3 Hz ]
'ROOT(ⒺConical Pendulum;[θ;ω;T;f];[1_°;1_r/s;1_s;1_Hz])'
```

#### Torsional Pendulum

![Torsional Pendulum](img/TorsionalPendulum.bmp)

* To calculate `[ω_r/s;T_s;f_Hz]` (Angular frequency; Oscillation period; Frequency) from 4 known variables:
```rpl
G=1000_kPa  J=17_mm^4  L=26_cm  I=50_kg*m^2
@ Expecting [ ω=1.14354 37497 9⁳⁻³ r/s T=5 494.48616 051 s f=1.82000 64042 2⁳⁻⁴ Hz ]
'ROOT(ⒺTorsional Pendulum;[ω;T;f];[1_r/s;1_s;1_Hz])'
```

#### Simple Harmonic

* To calculate `[x_cm;v_cm/s;a_m/s^2;m_kg;E_J]` (Displacement; Velocity & Acceleration at `t`; Mass; Total energy) from 5 known variables:
```rpl
xm=10_cm  ω₀=15_r/s  φ=25_°  t=25_μs  k=10_N/m
@ Expecting [ x=9.06149 24146 7 cm v=-63.44371 46156 cm/s a=-20.38835 7933 m/s↑2 m=4.44444 44444 4⁳⁻² kg E=0.05 J ]
'ROOT(ⒺSimple Harmonic;[x;v;a;m;E];[1_cm;1_cm/s;1_m/s^2;1_kg;1_J])'
```

#### Underdamped Oscillations

We are considering here a damped mass-spring oscillator having the natural angular frequency `ω₀`. The corresponding differential equation : `−k*x − b*dx/dt = m*d^2x/dt^2` describes the underdamped oscillations.

* To calculate `[m_kg;γ_(r/s);ωu_(r/s);x_cm;v_cm/s;a_m/s^2;E_J;Q]` (Mass; Reduced damping coefficient; Underdamped angular frequency; Displacement; Velocity & Acceleration at `t`; Mass; Total energy at `t`; Quality factor) from 6 known variables:
```rpl
xm=10_cm  ω₀=15_r/s  φ=25_°  t=25_μs  k=10_N/m  b=0.2_(kg/s)
@ Expecting [ m=4.44444 44444 4⁳⁻² kg γ=4.5 r/s ωu=14.83028 995 r/s x=9.06100 06640 3 cm v=-83.10906 53488 cm/s a=-16.64734 35534 m/s↑2 E=5.64000 14834 9⁳⁻² J Q=3.33333 33333 3 ]
'ROOT(ⒺUnderdamped Oscillations;[m;γ;ωu;x;v;a;E;Q];[1_kg;1_(r/s);1_(r/s);1_cm;1_cm/s;1_m/s^2;1_J;1])'
@ Save E for later use
```

The code below saves the reference value for comparison with the example in [Driven Damped Oscillations](#Driven Damped Oscillations):
```rpl
@ Save the reference value for comparison below
E₀=E
@ Save E₀ for later
```

#### Driven Damped Oscillations

We are considering here a damped mass-spring oscillator where the external driving force is of the form `Fdriving = Fd*cos(ω*t)` acting at the angular frequency `ω`. The corresponding differential equation : `−k*x − b*dx/dt + Fd*cos(ω*t) = m*d^2x/dt^2` describes the driven damped oscillations. When the driving frequency `ω` comes close to the natural frequency `ω₀` this is the onset of resonance with amplitude increase and the total energy accumulates up to a possible catastrophy when the structure is overcome (see fig)

![Driven Damped Oscillations](img/DrivenDampedOscillations2BW.bmp)

* **Example 1**. To calculate `[m_kg;γ_(r/s);ωu_(r/s);φ_°;xp_m;x_cm;v_cm/s;a_m/s^2;E_J;Q]` (Mass; Reduced damping coefficient; Underdamped angular frequency; Phase angle; Resulting amplitude; Displacement; Velocity & Acceleration at `t`; Total energy at `t`; Quality factor) from 9 known variables which correspond to the values of the previous section:
```rpl
ω=14.99_r/s  ω₀=15_r/s  θ=25_°  t=500_s  k=10_N/m  b=0.2_(kg/s)  xh=10_cm  Fd=0.9_N
@ Expecting [ m=4.44444 44444 4⁳⁻² kg γ=4.5 r/s ωu=14.83028 995 r/s φ=-89.74526 88301 ° xp=0.30019 71665 48 m x=-22.26611 11734 cm v=301.81823 6224 cm/s a=50.03197 40728 m/s↑2 E=0.45032 15149 87 J Q=3.33333 33333 3 ]
'ROOT(ⒺDriven Damped Oscillations;[m;γ;ωu;φ;xp;x;v;a;E;Q];[1_kg;1_(r/s);1_(r/s);1_°;1_m;1_cm;1_cm/s;1_m/s^2;1_J;1])'
@ Save E for comparison
```

**Example 2**. Verify relative difference with the total energy of the case [Underdamped Oscillations](#Underdamped Oscillations)
```rpl
E₀ E %Ch
@ Expecting 698.44219 2445
@ % of relative augmentation which illustrates the huge energy gain due to the driving force acting very near the resonance frequency.
```


## Plane Geometry

The 21 variables in the Plane Geometry section are:

* `β`: Central angle of polygon
* `θ`: Vertex angle of polygon
* `A`: Area
* `b`: Base length ([Rectangle](#Rectangle)) & ([Triangle](#Triangle)), or Length of semiaxis in x direction ([Ellipse](#Ellipse))
* `C`: Circumference
* `d`: Distance to rotation axis in y direction
* `h`: Height (Rectangle, Triangle), or Length of semiaxis in y direction (Ellipse)
* `I`: Moment of inertia about x axis (dim.: mass·area, in SI: kg·m^2)
* `Ix`: Moment of inertia about x axis (dim.: mass·area, in SI: kg·m^2)
* `Id`: Moment of inertia in x direction at distance `d` (dim.: mass·area, in SI: kg·m^2)
* `Iy`: Moment of inertia about y axis (dim.: mass·area, in SI: kg·m^2)
* `J`: Polar moment of inertia at centroid (dim.: mass·area, in SI: kg·m^2)
* `L`: Side length of polygon
* `n`: Number of sides
* `P`: Perimeter
* `r`: Radius
* `ri`: Inside radius
* `ro`: Outside radius
* `rs`: Distance to side of polygon
* `rv`: Distance to vertex of polygon
* `v`: Horizontal distance to vertex

#### Circle

![Circle](img/Circle.bmp)

* To calculate `[C_cm;A_cm^2;I_mm^4;J_mm^4;Id_mm^4]` (Circonference; Area; Moment of inertia about `x` axis; Polar moment of inertia at centroid; Moment of inertia in `x` direction at distance `d`) from 2 known variables:
```rpl
r=5_cm  d=1.5_cm
@ Expecting [ C=31.41592 65359 cm A=78.53981 63397 cm↑2 I=4 908 738.52123 mm↑4 J=9 817 477.04247 mm↑4 Id=6 675 884.38888 mm↑4 ]
'ROOT(ⒺCircle;[C;A;I;J;Id];[1_cm;1_cm^2;1_mm^4;1_mm^4;1_mm^4])'
```

#### Ellipse

![Ellipse](img/Ellipse.bmp)

* To calculate `[C_cm;A_cm^2;I_mm^4;J_mm^4;Id_mm^4]` (Circonference; Area; Moment of inertia about `x` axis; Polar moment of inertia at centroid; Moment of inertia in `x` direction at distance `d`) from 3 known variables:
```rpl
b=17.85_μm  h=78.9725_μin  d=.00000012_ft
@ Expecting [ C=7.98046 33593 6⁳⁻³ cm A=1.12485 79868⁳⁻⁶ cm↑2 I=1.13150 61302 6⁳⁻¹⁰ mm↑4 J=9.07327 72104 7⁳⁻⁹ mm↑4 Id=1.13301 09695 2⁳⁻¹⁰ mm↑4 ]
'ROOT(ⒺEllipse;[C;A;I;J;Id];[1_cm;1_cm^2;1_mm^4;1_mm^4;1_mm^4])'
```

#### Rectangle

![Rectangle](img/Rectangle.bmp)

* To calculate `[C_cm;A_cm^2;I_km^4;J_km^4;Id_km^4]` (Perimeter; Area; Moment of inertia about `x` axis; Polar moment of inertia at centroid; Moment of inertia in `x` direction at distance `d`) from 3 known variables:
```rpl
b=4_chain  h=7_rd  d=39.26_in
@ Expecting [ P=23 134.32 cm A=28 327 994.9568 cm↑2 I=2.92569 11916 2⁳⁻⁷ km↑4 J=1.82109 34968 2⁳⁻⁶ km↑4 Id=2.95386 09978 8⁳⁻⁷ km↑4 ]
'ROOT(ⒺRectangle;[P;A;I;J;Id];[1_cm;1_cm^2;1_km^4;1_km^4;1_km^4])'
```

#### Regular Polygon

![Regular Polygon](img/RegularPolygon.bmp)

* To calculate `[P_cm;A_cm^2;rs_cm;rv_cm;θ_°;β_°]` (Perimeter; Area; Distance to side; Distance to vertex of polygon; Vertex and central angles of polygon) from 2 known variables:
```rpl
n=8  L=0.5_yd
@ Expecting [ P=365.76 cm A=10 092.95006 19 cm↑2 rs=55.18892 20358 cm rv=59.73605 87541 cm θ=135. ° β=45 ° ]
'ROOT(ⒺRegular Polygon;[P;A;rs;rv;θ;β];[1_cm;1_cm^2;1_cm;1_cm;1_°;1_°])'
```

#### Circular Ring

![Circular Ring](img/CircularRing.bmp)

* To calculate `[A_cm^2;I_mm^4;J_mm^4;Id_mm^4]` (Area; Moment of inertia about `x` axis; Polar moment of inertia at centroid; Moment of inertia in `x` direction at distance `d`) from 3 known variables:
```rpl
ro=4_μm  ri=25_Å  d=0.1_mil
@ Expecting [ A=5.02654 62822 5⁳⁻⁷ cm↑2 I=2.01061 92983⁳⁻¹⁰ mm↑4 J=4.02123 85965 9⁳⁻¹⁰ mm↑4 Id=5.25354 58977 5⁳⁻¹⁰ mm↑4 ]
@ Note these answers are OK, the manual HP50g_AUR (p.5-46) is definitively in error (as calculated  directly)
'ROOT(ⒺCircular Ring;[A;I;J;Id];[1_cm^2;1_mm^4;1_mm^4;1_mm^4])'
```

#### Triangle

![Triangle](img/Triangle.bmp)

* To calculate `[b_in;A_in^2;Ix_in^4;Iy_in^4;J_in^4;Id_in^4]` (Base length; Area; Moment of inertia about `x` and `y` axis; Polar moment of inertia at centroid; Moment of inertia in `x` direction at distance `d`) from 4 known variables:
```rpl
h=4.33012781892_in  v=2.5_in  P=15_in  d=2_in
@ Expecting [ b=4.99999 90762 4 in A=10.82531 75473 in↑2 Ix=11.27637 66118 in↑4 Iy=11.27636 82785 in↑4 J=22.55274 48902 in↑4 Id=54.57764 6801 in↑4 ]
'ROOT(ⒺTriangle;[b;A;Ix;Iy;J;Id];[1_in;1_in^2;1_in^4;1_in^4;1_in^4;1_in^4])'
```


## Solid geometry
The 12 variables in the Solid Geometry section are:

* `A`: Total surface area
* `b`: Base length
* `d`: Distance to rotation axis in z direction
* `h`: Height in z direction ([Cone](#Cone)) & ([Cylinder](#Cylinder)), or Height in y direction ([Parallelepiped](#Parallelepiped))
* `I`: Moment of inertia about x axis (dim.: mass·area, in SI: kg·m^2)
* `Ixx`: Moment of inertia about x axis (dim.: mass·area, in SI: kg·m^2)
* `Id`: Moment of inertia in x direction at distance `d` (dim.: mass·area, in SI: kg·m^2)
* `Izz`: Moment of inertia about z axis (dim.: mass·area, in SI: kg·m^2)
* `m`: Mass
* `r`: Radius
* `t`: Thickness in z direction (dim.: length)
* `V`: Volume

#### Cone

![Cone](img/Cone.bmp)

* To calculate `[V_cm^3;A_cm^2;Ixx_kg*m^2;Izz_kg*m^2;Id_kg*m^2]` (Volume; Area; Moment of inertia about `x` axis & `z` axis; Moment of inertia in `x` direction at distance `d`) from 4 known variables:
```rpl
r=7_cm  h=12.5_cm  m=12.25_kg  d=3.5_cm
@ Expecting [ V=641.40850 0108 cm↑3 A=468.99530 2857 cm↑2 Ixx=0.01618 14843 75 kg·m↑2 Izz=0.01800 75 kg·m↑2 Id=0.03118 77343 75 kg·m↑2 ]
'ROOT(ⒺCone;[V;A;Ixx;Izz;Id];[1_cm^3;1_cm^2;1_kg*m^2;1_kg*m^2;1_kg*m^2])'
```

#### Cylinder

![Cylinder](img/Cylinder.bmp)

* To calculate `[V_in^3;A_in^2;Ixx_lb*in^2;Izz_lb*in^2;Id_lb*in^2]` (Volume; Area; Moment of inertia about `x` axis & `z` axis; Moment of inertia in `x` direction at distance `d`) from 4 known variables:
```rpl
r=8.5_in  h=65_in  m=12000_lb  d=2.5_in
@ Expecting [ V=14 753.70449 94 in↑3 A=3 925.42002 066 in↑2 Ixx=4 441 750. lb·in↑2 Izz=433 500. lb·in↑2 Id=4 516 750. lb·in↑2 ]
'ROOT(ⒺCylinder;[V;A;Ixx;Izz;Id];[1_in^3;1_in^2;1_lb*in^2;1_lb*in^2;1_lb*in^2])'
```

#### Parallelepiped

![Parallelepiped](img/Parallelepiped.bmp)

* To calculate `[V_in^3;A_in^2;I_lb*in^2;Id_lb*in^2]` (Volume; Area; Moment of inertia about `x` axis; Moment of inertia in `x` direction at distance `d`) from 4 known variables:
```rpl
b=36_in  h=12_in  t=72_in  m=83_lb  d=7_in
@ Expecting [ V=31 104 in↑3 A=7 776 in↑2 I=36 852. lb·in↑2 Id=40 919. lb·in↑2 ]
'ROOT(ⒺParallelepiped;[V;A;I;Id];[1_in^3;1_in^2;1_lb*in^2;1_lb*in^2])'
```

#### Sphere

![Sphere](img/Sphere.bmp)

* To calculate `[I_kg*m^2;r_cm;V_cm^3;A_cm^2]` (Moment of inertia about `x` axis; Radius; Volume; Area) from 3 known variables:
```rpl
d=14_cm  m=3.75_kg  Id=486.5_lb*in^2
@ Expecting [ I=0.06886 91913 93 kg·m↑2 r=21.42727 10027 cm V=41 208.72679 31 cm↑3 A=5 769.57188 64 cm↑2 ]
'ROOT(ⒺSphere;[I;r;V;A];[1_kg*m^2;1_cm;1_cm^3;1_cm^2])'
```


## Solid State Device

## Solid State Devices
The 54 variables in the Solid State Devices section are:

* `αF`: Forward common-base current gain
* `αR`: Reverse common-base current gain
* `γ`: Body factor (dim.: (energy/charge)^0.5, in SI: V^0.5)
* `λ`: Modulation parameter (dim.: charge/energy, in SI: V^-1)
* `μn`: Electron mobility (dim.: speed/(electric field), in SI: m^2/(V·s))
* `φp`: Fermi potential (dim.: energy/charge, in SI: volt, V)
* `ΔL`: Length adjustment ([PN Step Junctions](#PN Step Junctions)), or Channel encroachment ([NMOS Transistors](#NMOS Transistor)) (dim.: length)
* `ΔW`: Width adjustment ([PN Step Junctions](#PN Step Junctions)), or Width contraction ([NMOS Transistors](#NMOS Transistor))
* `a`: Channel thickness
* `Aj`: Effective junction area
* `BV`: Breakdown voltage (dim.: energy/charge, in SI: volt, V)
* `Cj`: Junction capacitance per unit area (dim.: charge^2/(energy·area); in SI: F/m^2)
* `Cox`: Silicon dioxide capacitance per unit area (dim.: charge^2/(energy·area); in SI: F/m^2)
* `E1`: Breakdown-voltage field factor (dim.: force/charge, in SI: N/C=V/m)
* `Emax`: Maximum electric field (dim.: force/charge, in SI: N/C=V/m)
* `G0`: Channel conductance (dim.: resistance^-1, in SI: siemens, S)
* `gds`: Output conductance (dim.: resistance^-1, in SI: siemens, S)
* `gm`: Transconductance (dim.: resistance^-1, in SI: siemens, S)
* `I`: Diode current (dim.: charge/time, in SI: ampere, A)
* `IB`: Total base current (dim.: charge/time, in SI: ampere, A)
* `IC`: Total collector current (dim.: charge/time, in SI: ampere, A)
* `ICEO`: Collector current (collector-to-base open) (dim.: charge/time, in SI: ampere, A)
* `ICO`: Collector current (emitter-to-base open) (dim.: charge/time, in SI: ampere, A)
* `ICS`: Collector-to-base saturation current (dim.: charge/time, in SI: ampere, A)
* `ID`: Drain current (dim.: charge/time, in SI: ampere, A)
* `IDS`: Drain-to-source current (dim.: charge/time, in SI: ampere, A)
* `IE`: Total emitter current (dim.: charge/time, in SI: ampere, A)
* `IES`: Emitter-to-base saturation current (dim.: charge/time, in SI: ampere, A)
* `IS`: Transistor saturation current (dim.: charge/time, in SI: ampere, A)
* `J`: Current density (dim.: current/area, in SI: A/m^2)
* `Js`: Saturation current density (dim.: current/area, in SI: A/m^2)
* `L`: Drawn mask length ([PN Step Junctions](#PN Step Junctions)), or Drawn gate length ([NMOS Transistors](#NMOS Transistor)), or Channel length ([JFETs](#JFETs))
* `Le`: Effectives gate length
* `NA`: P-side doping ([PN Step Junctions](#PN Step Junctions)), or Substrate doping ([NMOS Transistors](#NMOS Transistor)) (dim.: 1/volume, in SI: m^-3)
* `ND`: N-side doping ([PN Step Junctions](#PN Step Junctions)), or N-channel doping ([JFETs](#JFETs)) (dim.: 1/volume, in SI: m^-3)
* `ni`: Silicon density (dim.: 1/volume, in SI: m^-3)
* `T`: Temperature
* `tox`: Gate silicon dioxide thickness
* `Va`: Applied voltage (dim.: energy/charge, in SI: volt, V)
* `VBC`: Base-to-collector voltage (dim.: energy/charge, in SI: volt, V)
* `VBE`: Base-to-emitter voltage (dim.: energy/charge, in SI: volt, V)
* `Vbi`: Built-in voltage (dim.: energy/charge, in SI: volt, V)
* `VBS`: Substrate voltage (dim.: energy/charge, in SI: volt, V)
* `VCEsat`: Collector-to-emitter saturation voltage (dim.: energy/charge, in SI: volt, V)
* `VDS`: Applied drain voltage (dim.: energy/charge, in SI: volt, V)
* `VDsat`: Saturation voltage (dim.: energy/charge, in SI: volt, V)
* `VGS`: Applied gate voltage (dim.: energy/charge, in SI: volt, V)
* `Vt`: Threshold voltage (dim.: energy/charge, in SI: volt, V)
* `Vt0`: Threshold voltage (at zero substrate voltage) (dim.: energy/charge, in SI: volt, V)
* `W`: Drawn mask width ([PN Step Junctions](#PN Step Junctions)), or Drawn width ([NMOS Transistors](#NMOS Transistor)), or Channel width ([JFETs](#JFETs))
* `We`: Effective width
* `xd`: Depletion-region width
* `xdmax`: Depletion-layer width
* `xj`: Junction depth

#### PN Step Junctions

These equations for a silicon PN-junction diode use a “two-sided step-junction” model–the doping density changes abruptly at the junction. The equation assume the current density is determined by minority carries injected across the depletion region and the PN junction is rectangular in its layout, The temperature should be between 77 and 500 K.

![PN Step Junctions](img/PNStepJunction.bmp)

* To calculate `[ni_m^-3;Vbi_V;xd_μ;Cj_pF/cm^2;Emax_V/cm;BV_V;J_A/cm^2;Aj_cm^2;I_mA]` (Silicon density; Built-in voltage; Depletion-region width; Junction capacitance per unit area; Maximum electric field; Breakdown voltage; Current density; Effective junction area; Diode current) from 11 known variables:
```rpl
ND=1E22_cm^-3  NA=1E15_cm^-3  T=300_K  Js=1e-6_μA/cm^2  Va=-20_V  E1=3.3E5_V/cm  W=10_μ  ΔW=1_μ  L=10_μ  ΔL=1_μ  xj=2_μ
@ Expecting [ ni=9.64987 39813 5⁳⁹ (cm↑3)⁻¹ Vbi=1.01379 20414 3 V xd=5.25726 51776 7 μ Cj=2 004.17577 358 pF/cm↑2 Emax=79 941.91402 29 V/cm BV=358.08260 5881 V J=-1.⁳⁻¹² A/cm↑2 Aj=2.57097 33552 9⁳⁻⁶ cm↑2 I=-2.57097 33552 9⁳⁻¹⁵ mA ]
'ROOT(ⒺPN Step Junctions;[ni;Vbi;xd;Cj;Emax;BV;J;Aj;I];[1_cm^-3;1_V;1_μ;1_pF/cm^2;1_V/cm;1_V;1_A/cm^2;1_cm^2;1_mA])'
```

#### NMOS Transistor

These equations for a silicon NMOS transistor use a two-port network model. They include linear and nonlinear regions in the device characteristics and are based on a gradual-channel approximation (the electric fields in the direction of current flow are small compared to those perpendicular to the flow). The drain current and transconductance calculations differ depending on whether the transistor is in the linear, saturated, or cutoff region. The equations assume the physical geometry of the device is a rectangle, second-order length-parameter effects are negligible, shot-channel, hot-carrier, and velocity-saturation effects are negligible, and subthreshold currents are negligible.

![NMOS Transistor](img/NMOSTransistor.bmp)

* To calculate `[ni_(cm^-3);We_μ;Le_μ;Cox_pF/cm^2;γ_V^.5;φp_V;Vt_V;VDsat_V;IDS_mA;gds_S;gm_mA/V]` (Silicon density; Effective width; Effectives gate length; Silicon dioxide capacitance per unit area; Body factor; Fermi potential; Threshold voltage; Saturation voltage; Drain current; Output conductance; Transconductance) from 13 known variables:
```rpl
tox=700_Å  NA=1e15_1/cm^3  μn=600_(cm^2)/(V*s)  T=26.85_°C  Vt0=0.75_V  VGS=5_V  VBS=0_V  VDS=5_V  W=25_μ  ΔW=1_μ  L=4_μ  ΔL=0.75_μ  λ=0.05_1/V
@ Expecting [ ni=9.64987 39813 5⁳⁹ (cm↑3)⁻¹ We=23 μ Le=2.5 μ Cox=49 330.47499 05 pF/cm↑2 γ=0.37247 98153 1 V↑(¹/₂) φp=-0.29855 35180 52 V Vt=0.75 V VDsat=4.25 V IDS=2.97832 74275 5 mA gds=1.48916 37137 7⁳⁻⁴ S gm=1.42391 28597 5 mA/V ]
'ROOT(ⒺNMOS Transistor;[ni;We;Le;Cox;γ;φp;Vt;VDsat;IDS;gds;gm];[1_cm^-3;1_μ;1_μ;1_pF/cm^2;1_V^(1/2);1_V;1_V;1_V;1_mA;1_S;1_mA/V])'
```

#### Bipolar Transistors

These equations for an NPN silicon bipolar transistor are based on large-signal models developed by J.J. Ebers and J.L. Moll. The offset-voltage calculation differs depending on whether the transistor is saturated or not. The equations also include the special conditions when the emitter-base or collector-base junction is open, which are convenient for measuring transistor parameters.

![Bipolar Transistors](img/BipolarTransistor.bmp)

* To calculate `[VBE_V;IS_nA;ICO_nA;ICEO_nA;IE_mA;IC_mA;IB_mA;VCEsat_V]` (Base-to-emitter voltage; Transistor saturation current; Collector current (emitter-to-base open); Collector current (collector-to-base open); Total emitter current; Total collector current; Total base current; Collector-to-emitter saturation voltage) from 7 known variables:
```rpl
IES=1e-5_nA  ICS=2e-5_nA  T=26.85_°C  αF=0.98  αR=0.49  IC=1_mA  VBC=-10_V
@ Expecting [ VBE=0.63739 37622 77 V IS=0.00000 98 nA ICO=0.00001 0396 nA ICEO=0.00051 98 nA IE=-0.51020 40816 27 mA IB=-0.48979 59183 73 mA VCEsat=-5.95264 29332 3 V ]
'ROOT(ⒺBipolar Transistors;[VBE;IS;ICO;ICEO;IE;IB;VCEsat];[1_V;1_nA;1_nA;1_nA;1_mA;1_mA;1_V])'
```

#### JFETs

These equations for a silicon N-channel junction field-effect transistor (JFET) are based on the single-sided stepjunction
approximation, which assumes the gates are heavily doped compared to the channel doping,. The draincurrent
calculation differs depending on whether the gate-junction depletion-layer thickness is less than or greater
than the channel thickness. The equations assume the channel is uniformly doped and end effects (such as contact,
drain, and source resistances) are negligible.

![JFETs](img/JFETs.bmp)

* To calculate `[ni_(cm^-3);Vbi_V;xdmax_μ;G0_S;ID_mA;VDsat_V;Vt_V;gm_mA/V]` (Silicon density; Built-in voltage; Depletion-layer width; Channel conductance; Drain current; Saturation voltage; Threshold voltage; Transconductance) from 8 known variables:
```rpl
ND=1e16_1/cm^3  W=6_μ  a=1_μ  L=2_μ  μn=1248_cm^2/(V*s)  VGS=-4_V  VDS=4_V  T=26.85_°C
@ Expecting [ ni=9.64987 39813 5⁳⁹ (cm↑3)⁻¹ Vbi=0.35807 99473 84 V xdmax=1.04848 18266 6 μ G0=5.99854 93177⁳⁻⁴ S ID=0.21443 71687 23 mA VDsat=3.24491 50809 6 V Vt=-7.24491 50809 6 V gm=0.14570 26745 73 mA/V ]
'ROOT(ⒺJFETs;[ni;Vbi;xdmax;G0;ID;VDsat;Vt;gm];[1_(cm^-3);1_V;1_μ;1_S;1_mA;1_V;1_V;1_mA/V])'
```


## Stress Analysis
The 28 variables in the Stress Analysis section are:

* `δ`: Elongation
* `ϵ`: Normal strain
* `γ`: Shear strain (dim.: angle)
* `φ`: Angle of twist
* `σ`: Normal stress (dim.: pressure, in SI: pascal, Pa)
* `σ1`: Maximum principal normal stress (dim.: pressure, in SI: pascal, Pa)
* `σ2`: Minimum principal normal stress (dim.: pressure, in SI: pascal, Pa)
* `σavg`: Normal stress on place of maximum shear stress (dim.: pressure, in SI: pascal, Pa)
* `σx`: Normal stress in x direction (dim.: pressure, in SI: pascal, Pa)
* `σx1`: Normal stress in rotated-x direction (dim.: pressure, in SI: pascal, Pa)
* `σy`: Normal stress in y direction (dim.: pressure, in SI: pascal, Pa)
* `σy1`: Normal stress in rotated-y direction (dim.: pressure, in SI: pascal, Pa)
* `τ`: Shear stress (dim.: pressure, in SI: pascal, Pa)
* `τmax`: Maximum shear stress (dim.: pressure, in SI: pascal, Pa)
* `τx1y1`: Rotated shear stress (dim.: pressure, in SI: pascal, Pa)
* `τxy`: Shear stress (dim.: pressure, in SI: pascal, Pa)
* `θ`: Rotation angle
* `θp1`: Angle 1 to plane of maximum principal normal stress
* `θp2`: Angle 2 to plane of minimum principal normal stress
* `θs`: Angle to plane of maximum shear stress
* `A`: Area
* `E`: Modulus of elasticity (dim.: pressure, in SI: pascal, Pa)
* `G`: Shear modulus of elasticity (dim.: pressure, in SI: pascal, Pa)
* `J`: Polar moment of inertia (dim.: length^4, in SI: m^4)
* `L`: Length
* `P`: Load (dim.: force, in SI: newton, N)
* `r`: Radius
* `T`: Torque (dim.: force·length, in SI: N·m)

#### Normal Stress

![Normal Stress](img/NormalStress.bmp)

* To calculate `[δ_in;ε;σ_psi]` (Elongation; Normal strain; Normal stress) from 4 known variables:
```rpl
P=40000_lbf  L=1_ft  A=3.14159265359_in^2  E=10e6_psi
@ Expecting [ σ=12 732.39544 73 psi δ=0.01527 88745 37 in ε=1.27323 95447 3⁳⁻³ ]
'ROOT(ⒺNormal Stress;[σ;δ;ε];[1_psi;1_in;1])'
```

#### Shear Stress

![Shear Stress](img/ShearStress.bmp)

* To calculate `[T_ft*lbf;γ_°;φ_°]` (Torque; Shear strain; Angle of twist) from 5 known variables:
```rpl
L=6_ft  r=2_in  J=10.4003897419_in^4  G=12000000_psi  τ=12000_psi
@ Expecting [ T=5 200.19487 095 ft·lbf γ=0.05729 57795 13 ° φ=2.06264 80624 7 ° ]
'ROOT(ⒺShear Stress;[T;γ;φ];[1_ft*lbf;1_°;1_°])'
```

#### Stress On An Element

Stresses and strains are positive in the directions shown in the picture.

![Stress On An Element](img/StressOnAnElement.bmp)

* To calculate `[σx1_kPa;σy1_kPa;τx1y1_kPa]` (Normal stress in rotated-`x` direction; Normal stress in rotated-`y` direction; Rotated shear stress) from 4 known variables:
```rpl
σx=15000_kPa  σy=4755_kPa  τxy=7500_kPa  θ=30_°
@ Expecting [ σx1=18 933.94052 84 kPa σy1=821.05947 1617 kPa τx1y1=-686.21513 0886 kPa ]
'ROOT(ⒺStress On An Element;[σx1;σy1;τx1y1];[1_kPa;1_kPa;1_kPa])'
```

#### Mohr’s Circle

![Mohr’s Circle](img/MohrsCircle.bmp) ```![Mohr’s Circle](img/MohrsCircle.bmp)```

* To calculate `[σ1_psi;σ2_psi;θp1_°;θp2_°;τmax_psi;θs_°;σavg_psi]` (Maximum principal normal stress; Minimum principal normal stress; Angle to plane of maximum principal normal stress; Angle to plane of minimum principal normal stress; Maximum shear stress; Angle to plane of maximum shear stress; Normal stress on place of maximum shear stress) from 3 known variables:
```rpl
σx=-5600_psi  σy=-18400_psi  τxy=4800_psi
@ Expecting [ σ1=-1 755.00122 011 psi σ2=-22 244.99877 99 psi θp1=18.43494 88229 ° θp2=108.43494 8823 ° τmax=10 244.99877 99 psi θs=-26.56505 11771 ° σavg=-12 000 psi ]
'ROOT(ⒺMohr’s Circle;[σ1;σ2;θp1;θp2;τmax;θs;σavg];[1_psi;1_psi;1_°;1_°;1_psi;1_°;1_psi])'
```


## Waves
The 39 variables in the Waves section are:

* `β`: Sound intensity level (dim.: intensity in logarithmic scale, in SI: decibel, dB)
* `Δp`: Sound pressure variafion around atmospheric pressure (dim.: force/area, in SI: pascal, Pa)
* `Δpm`: Amplitude of sound pressure variafion around atmospheric pressure (dim.: force/area, in SI: pascal, Pa)
* `λ`: Wavelength
* `ω`: Angular frequency (dim.: angle/time. in SI: r/s^2)
* `ρ`: Volumic density of medium (dim.: mass/volume, in SI: kg/m^3)
* `θcone`: Angle at the tip of the cone formed by the supersonic shockwave
* `μ`: Linear density of a string (dim.: mass/length, in SI: kg/m)
* `as`: Acceleration at `x` and `t` of vibrating particles ([Longitudinal Waves](#Longitudinal Waves)), or Acceleration at `x` and `t` of air particles ([Sound Waves](#Sound Waves))
* `ay`: Acceleration at `x` and `t` of vibrating particles for transversal waves
* `B`: Bulk modulus of elasticity ([Sound Waves](#Sound Waves)) (dim.: pressure, in SI: Pa), or Magnetic field ([Electromagnetic Waves](#Electromagnetic Waves)) (dim.: mass/(time^2·current), in SI: T)
* `E`: Electric field at `x` and `t` of an electromagnetic wave (dim.: force/charge, in SI: N/C=V/m)
* `Em`: Electric Field amplitude (dim.: force/charge, in SI: N/C=V/m)
* `f`: Frequency (dim.: 1/time; in SI: hertz, Hz)
* `favg`: Frequency average (dim.: 1/time; in SI: hertz, Hz)
* `fbeat`: Beat frequency (dim.: 1/time; in SI: hertz, Hz)
* `f0`: Emission frequency (dim.: 1/time; in SI: hertz, Hz)
* `ffixed-fixed`: frequency of harmonics on a string fixed at both ends (dim.: 1/time; in SI: hertz, Hz)
* `ffixed-free`: frequency of harmonics on a string fixed at one end and free at the other end (dim.: 1/time; in SI: hertz, Hz)
* `fopen-open`: frequency of harmonics in a tube open at both ends (dim.: 1/time; in SI: hertz, Hz)
* `fopen-close`: frequency of harmonics in a tube open at one end and close at the other end (dim.: 1/time; in SI: hertz, Hz)
* `I`: Sound intensity (dim.: energy/(area·time), in SI: W/m^2)
* `k`: Angular wave number (dim.: agle/length, in SI: r/m)
* `M`: Mach number
* `ninteger`: Harmonics number being an integer number
* `nodd`: Harmonics number being an odd number
* `Ps`: Power of the source (dim.: energy/time, in SI: watt, W)
* `s`: Longitudinal displacement at `x` and `t` of vibrating particles ([Longitudinal Waves](#Longitudinal Waves)), or Longitudinal displacement at `x` and `t` of air particles ([Sound Waves](#Sound Waves))
* `sm`: Longitudinal displacement amplitude of vibrating particles ([Longitudinal Waves](#Longitudinal Waves)), or Longitudinal displacement amplitude of air particles ([Sound Waves](#Sound Waves))
* `t`: Time
* `T`: Tension ([String Standing Waves](#String Standing Waves))
* `Tair`: Air temperature ([Doppler Effect](#Doppler Effect)), ([Mach Number](#Mach Number)) & ([Sound Wave Harmonics](#Sound Wave Harmonics))
* `u`: Mass or flow velocity ([Mach Number](#Mach Number))
* `v`: Velocity of the propagating sound in medium ([Sound Waves](#Sound Waves)), or Wave speed ([Transverse Waves](#Transverse Waves)) & ([Longitudinal Waves](#Longitudinal Waves))
* `vr`: Speed of the receiver relative to the medium
* `vs`: Velocity at `x` and `t` of vibrating particles ([Longitudinal Waves](#Longitudinal Waves)), or Velocity at `x` and `t` of air particles ([Sound Waves](#Sound Waves)), or Speed of the source relative to the medium ([Doppler Effect](#Doppler Effect))
* `vsair`: Velocity of the propagating sound in the ait as a function of temperature
* `vy`: Velocity at `x` and `t` of vibrating particles for transversal waves
* `x`: Position
* `y`: Transverse displacement at `x` and `t`

#### Transverse Waves

* To calculate `[f_Hz;λ_cm;v_cm/s;y_cm;vy_cm/s;ay_cm/s^2]` (Frequency; Wavelength; Transverse displacement at `x` and `t`; Wave speed; Velocity & Acceleration at `x` and `t` of vibrating particles) from 5 known variables:
```rpl
ym=6.37_cm  k=32.11_r/cm  x=0.03_cm  ω=7000_r/s  t=1_s φ=0_r
@ Expecting [ f=1 114.08460 164 Hz λ=0.19567 69015 cm v=218.00062 2859 cm/s y=2.66549 26430 5 cm vy=-40 498.52342 4 cm/s ay=-312 130 000. cm/s↑2 ]
'ROOT(ⒺTransverse Waves;[f;λ;v;y;vy;ay];[1_Hz;11_cm;1_cm/s;1_cm;1_cm/s;1_cm/s^2])'
```

#### Longitudinal Waves

* To calculate `[s_cm;λ_cm;f_Hz;v_m/s;vs_cm/s;as_cm/s^2]` (Frequency; Wavelength; Transverse displacement at `x` and `t`; Wave speed; Velocity & Acceleration at `x` and `t` of vibrating particles) from 5 known variables:
```rpl
sm=6.37_cm  k=32.11_r/cm  x=0.03_cm  ω=7000_r/s  t=1_s φ=0_r
@ Expecting [ s=5.78550 33462 8 cm λ=0.19567 69015 cm f=1 114.08460 164 Hz v=2.18000 62285 9 m/s vs=18 658.44850 13 cm/s as=-283 489 663.968 cm/s↑2 ]
'ROOT(ⒺLongitudinal Waves;[s;λ;f;v;vs;as];[1_cm;1_cm;1_Hz;1_m/s;1_cm/s;1_cm/s^2])'
```

#### Sound Waves

* **Example 1**. To calculate for an unknomn substance `[v_m/s;f_Hz;I_W/m^2;s_cm;vs_cm/s;as_cm/s^2;Δpm_Pa;Δp_Pa;Ps_W;β_dB]` (Wave speed; Frequency; Sound intensity; Longitudinal displacement, Velocity & Acceleration at `x` and `t` of vibrating particles; Amplitude of sound pressure variafion around atmospheric pressure; Sound pressure variafion; Power of the source; Sound level in dB) from 9 known variables:
```rpl
sm=10_cm  ω=6000_r/s  B=12500_kPa  ρ=65_kg/m^3   x=2_cm   t=0_s  r=10_m   k=13.6821_r/m  φ=2_r
@ Expecting [ v=438.52900 9654 m/s f=954.92965 8551 Hz I=5.13078 94129 5⁳⁹ W/m↑2 s=7.63005 85995 9 cm vs=-38 783.49400 98 cm/s as=-274 682 109.585 cm/s↑2 Δpm=17 102 631.3765 Pa Δp=11 054 996.6924 Pa Ps=6.44754 01307 3⁳¹² W β=217.10184 1899 dB ]
'ROOT(ⒺSound Waves;[v;f;I;s;vs;as;Δpm;Δp;Ps;β];[1_m/s;1_Hz;1_(W/(m^2));1_cm;1_cm/s;1_cm/s^2;1_Pa;1_Pa;1_W;1_dB])'
```
* **Example 2**. For a sound wave propagating in air at a pressure of 1 atm and temperature of 20°C, to calculate `[v_m/s;f_Hz;I_W/m^2;s_cm;vs_cm/s;as_cm/s^2;Δpm_Pa;Δp_Pa;Ps_W;β_dB]` (Wave speed; Frequency; Sound intensity; Sound intensity; Longitudinal displacement, Velocity & Acceleration at `x` and `t` of vibrating particles; Amplitude of sound pressure variafion around atmospheric pressure; Sound pressure variafion; Power of the source; Sound level in dB) from 9 known variables:
```rpl
sm=1e-5_m  ω=2 513.27412 287_r/s  B=141_kPa  ρ=1.29_kg/m^3   x=2_cm   t=0_s  r=5_m   k=7.59297 31808 8_r/m  φ=2_r
@ Expecting [ v=330.60902 2232 m/s f=400. Hz I=0.13469 58251 68 W/m↑2 s=8.35879 55288 8⁳⁻⁴ cm vs=-1.37956 85902 cm/s as=-5 279.87232 893 cm/s↑2 Δpm=10.71875 31947 Pa Δp=5.88366 19129 6 Pa Ps=42.31594 14818 W β=111.29354 1352 dB ]
'ROOT(ⒺSound Waves;[v;f;I;s;vs;as;Δpm;Δp;Ps;β];[1_m/s;1_Hz;1_(W/(m^2));1_cm;1_cm/s;1_cm/s^2;1_Pa;1_Pa;1_W;1_dB])'
```
#### Doppler Effect

In the classical Doppler effect it is assumed that the speed of the observer and the source are lower than the speed of sound in the air. The speed of the receiver relative to the air `vr` is added to the speed of sound in the air if the receiver is moving towards the source, subtracted if the receiver is moving away from the source whatever the movement of the source. The speed of the source relative to the air `vs` is subtracted from the speed of sound in the air if the source is moving towards the receiver, added if the source is moving away from the receiver whatever the movement of the receiver.

* **Example 1**. A police car with a siren frequency of 1200 Hz is driving at 180 km/h in the same direction as a truck moving at 90 km/h. To calculate the frequency heard by the trucker when the police are behind him: `[vsair_(m/s);f_Hz]` (Propagation speed of sound waves; Frequency) from 4 known variables:
```rpl
Tair=20_°C  f0=1200_Hz  vr=-90_km/h  vs=180_km/h
@ Expecting [ vsair=343.23616 5602 m/s f=1 302.30661 671 Hz ]
'ROOT(ⒺDoppler Effect;[vsair;f];[1_(m/s);1_Hz])'
```

* **Example 2**. A police car with a siren frequency of 1200 Hz is driving at 180 km/h in the same direction as a truck moving at 90 km/h. To calculate the frequency heard by the trucker when the police are in front of him: `[vsair_(m/s);f_Hz]` (Propagation speed of sound waves; Frequency) from 4 known variables:
```rpl
Tair=20_°C  f0=1200_Hz  vr=90_km/h  vs=-180_km/h
@ Expecting [ vsair=343.23616 5602 m/s f=1 123.70996 713 Hz ]
'ROOT(ⒺDoppler Effect;[vsair;f];[1_(m/s);1_Hz])'
```

#### Mach Number

For an object moving at a supersonic speed, the shockwave describes a cone having the angle `θcone` at its tip where the opposite side is the distance travelled by the sound and the hypothenuse is the distance travelled by the object. The Mach number `M` is the speed ratio to the speed of sound.

* To calculate `[vsair_(m/s);M;θcone_°]` (Propagation speed of sound waves; Mach number; Angle at the tip of the cone formed by the supersonic shockwave) from 2 known variables:
```rpl
Tair=-20_°C  u=2200_km/h
@ Expecting [ vsair=318.96061 3718 m/s M=1.91594 53701 4 θcone=31.46217 41236 ° ]
'ROOT(ⒺMach Number;[vsair;M;θcone];[1_(m/s);1;1_°])'
```

#### String Standing Waves

A string being fixed or free at its ends admits only discrete harmonics as standing waves on the string. A string being fixed (or free) at both ends admits all integer harmonics. A string being fixed at one end and free at the other end admits only all odd integer harmonics.

* To calculate `[v_m/s;k_(r/m);ω_(r/s);Ts_N;y_m;ffixedfixed_Hz;ffixedfree_Hz]` (Propagation speed of waves, Wave number; Angular frequency; Tension; Frequency of harmonics on a string fixed at both ends; Frequency of harmonics on a string fixed at one end and free at the other end) from 9 known variables:
```rpl
λ=1.2_m  f=112_Hz  μ=1.8_(g/m)  L=0.6_m  ninteger=2  nodd=3  x=10_cm  t=5_s  ym=2_cm
@ Expecting [ v=134.4 m/s k=5.23598 77559 8 r/m ω=703.71675 4404 r/s Ts=32.51404 8 N y=0.01 m ffixedfixed=224. Hz ffixedfree=168. Hz ]
'ROOT(ⒺString Standing Waves;[v;k;ω;Ts;y;ffixedfixed;ffixedfree];[1_m/s;1_(r/m);1_(r/s);1_N;1_m;1_Hz;1_Hz])'
```

#### Sound Wave Harmonics

A tube being open or closed at its ends admits only discrete harmonics as standing waves of the sound in the air within the tube. A tube being open (or closed) at both ends admits all integer harmonics. A tube being open at one end and closed at the other end admits only all odd integer harmonics.

* To calculate `[v_m/s;k_(r/m);ω_(r/s);Tair_°C;s_m;fopenopen_Hz;fopenclose_Hz]` (Propagation speed of sound waves; Wave number; Angular frequency, Temperature; Frequency of harmonics in a tube open at both ends; Frequency of harmonics in a tube open at one end and close at the other end) from 8 known variables:
```rpl
λ=3_m f=110_Hz L=0.6_m ninteger=2 nodd=3 x=10_cm t=5_s sm=2e-6_m
@ Expecting [ vsair=330 m/s k=2.09439 51023 9 r/m ω=691.15038 379 r/s Tair=-2.17345 88932 4 °C s=4.15823 38163 6⁳⁻⁷ m fopenopen=550. Hz fopenclose=412.5 Hz ]
'ROOT(ⒺSound Wave Harmonics;[vsair;k;ω;Tair;s;fopenopen;fopenclose];[1_m/s;1_(r/m);1_(r/s);1_°C;1_m;1_Hz;1_Hz])'
```

#### Beat Acoustics

In acoustics, a beat is an interference pattern between two sounds of slightly different frequencies, perceived as a periodic variation in amplitude whose rate is the difference of the two frequencies. The sum of two unit-amplitude sine waves can be expressed as a carrier wave of frequency `favg` whose amplitude is modulated by an envelope wave of frequency `fbeat`.

* To calculate `[favg_Hz;fbeat_Hz;s_m]` (Frequency average; Beat frequency; Longitudinal displacement) from 4 known variables:
```rpl
f1=400_Hz f2=402_Hz t=5_s sm=2e-6_m
@ Expecting [ favg=401 Hz fbeat=2 Hz s=0.00000 2 m ]
'ROOT(ⒺBeat Acoustics;[favg;fbeat;s];[1_Hz;1_Hz;1_m])'
```

#### Electromagnetic Waves

* To calculate `[f_Hz;k_(r/m);ω_(r/s);E_(N/C);B_T]` (Frequency; Wave number; Angular Frequency; Electric & Magnetic fields at `s` & `t`) from 5 known variables:
```rpl
λ=500_nm  Em=5_N/C  x=1e-8_m  t=5e-13_s  φ=25_°
@ Expecting [ f=5.99584 916⁳¹⁴ Hz k=12 566 370.6144 r/m ω=3.76730 31346 2⁳¹⁵ r/s E=4.78368 41812 N/C B=1.59566 52856 2⁳⁻⁸ T ]
'ROOT(ⒺElectromagnetic Waves;[f;k;ω;E;B];[1_Hz;1_(r/m);1_(r/s);1_(N/C);1_T])'
```


## Relativity
The 110 variables in the Relativity section are:

* `α`: Light Doppler effect, light arrival angle in the rest frame
* `β`: Relativistic speed ratio
* `βe`: Escape velocity relativistic speed ratio
* `βp`: Plane velocity relativistic speed ratio
* `βg`: Ground velocity relativistic speed ratio
* `Δt`: Proper time interval ([Time Dilation](#Time Dilation)), or Duration of the circumnavigation trip at latitude `φ` ([Circumnavigating Airplanes](#Circumnavigating Airplanes))
* `Δtp`: Dilated time interval
* `ΔtpG`: Gravitationally dilated time interval
* `Δx`: Proper space interval
* `Δxp`: Contracted space interval
* `λ1`: Wavelength of the photon as measured by the observer at position `R1`
* `λ2`: Wavelength of the photon as measured by the observer at position `R2`
* `λ∞`: Wavelength of the photon as measured by the observer at infinity
* `γ`: Lorentz factor
* `γ21`: Factor of combined special and general relativity effects
* `γv1`: Lorentz factor for velocity `v1`
* `γv2`: Lorentz factor for velocity `v2`
* `γG`: Lorentz factor associated to gravitational dilation
* `γG1`: Lorentz factor associated to gravitational dilation at height `h1`
* `γG2`: Lorentz factor associated to gravitational dilation at height `h2`
* `ω`: Angular velocity associated to planet rotation (dim.: angle/time, in SI: r/s)
* `φ`: Latitude (dim.: angle)
* `θ` : Aberration of light, emission angle in the frame at rest
* `θp` : Aberration of light, emission angle in the moving frame
* `ΔτWE`: Time difference between westward and eastward flights
* `ΔτE`: Flight time in the eastward direction
* `ΔτW`: Flight time in the westward direction
* `Δτg`: Elapsed time variation due to the ground tangential velocity
* `ΔτpE`: Elapsed time variation due to the plane altitude and velocity in the eastward direction
* `ΔτpW`: Elapsed time variation due to the plane altitude and velocity in the westward direction
* `As`: Schwarzschild  black hole surface area
* `ax`: X component of the acceleration
* `ay`: Y component of the acceleration
* `az`: Z component of the acceleration
* `apx`: Transformed x component of the acceleration observed in the moving frame
* `apy`: Transformed y component of the acceleration observed in the moving frame
* `apz`: Transformed z component of the acceleration observed in the moving frame
* `Bx`: X component of the magnetic field (dim.: mass/(time^2·current), in SI: tesla, T)
* `By`: Y component of the magnetic field (dim.: mass/(time^2·current), in SI: tesla, T)
* `Bz`: Z component of the magnetic field (dim.: mass/(time^2·current), in SI: tesla, T)
* `Bp`: Norm of the magnetic field (dim.: mass/(time^2·current), in SI: tesla, T)
* `Bpx`: Transformed x component of the magnetic field (dim.: mass/(time^2·current), in SI: tesla, T)
* `Bpy`: Transformed y component of the magnetic field (dim.: mass/(time^2·current), in SI: tesla, T)
* `Bpz`: Transformed z component of the magnetic field (dim.: mass/(time^2·current), in SI: tesla, T)
* `E`: Total energy (dim.: force·length, in SI: joule, J) or, Norm of the Electric field ([E & B Fields Transformation](#E & B Fields Transformation)) (dim.: force/charge, in SI: N/C=V/m)
* `Ep`: Transformed total energy (dim.: force·length, in SI: joule, J)
* `E₀`: Total energy associated to the rest mass (dim.: force·length, in SI: joule, J)
* `Ex`: X component of the electric field (dim.: force/charge, in SI: N/C=V/m)
* `Ey`: Y component of the electric field (dim.: force/charge, in SI: N/C=V/m)
* `Ez`: Z component of the electric field (dim.: force/charge, in SI: N/C=V/m)
* `Epx`: Transformed x component of the electric field (dim.: force/charge, in SI: N/C=V/m)
* `Epy`: Transformed y component of the electric field (dim.: force/charge, in SI: N/C=V/m)
* `Epz`: Transformed z component of the electric field (dim.: force/charge, in SI: N/C=V/m)
* `f`: Light Doppler effect, frequency received in the frame at rest (dim.: 1/time, in SI: hertz, Hz)
* `fpr`: Light Doppler effect, frequency emitted in the moving frame (dim.: 1/time, in SI: hertz, Hz)
* `fs`: Wave frequency of the source (dim.: 1/time, in SI: hertz, Hz)
* `frl`: Relativistic longitudinal Doppler frequency (dim.: 1/time, in SI: hertz, Hz)
* `frt`: Relativistic transverse Doppler frequency (dim.: 1/time, in SI: hertz, Hz)
* `h1`: Height of point 1
* `h2`: Height of point 2
* `hp`: Altitude of plane (dim.: length)
* `K`: Kinetic energy (dim.: force·length, in SI: joule, J)
* `M`: Mass of planet
* `m0`: Rest mass
* `MGu`: Reduced gravitational mass given in geometrized units (dim.: length)
* `Mxearth`: Mass factor as a multiple of Earth mass
* `Mxsun`: Mass factor as a multiple of Sun mass
* `MxSagA`: Mass factor as a multiple of SagitariusA* mass
* `Pθ` = Light relativistic beaming, angular distribution of photon in the moving frame from a source isotropic and stationary
* `p`: Momentum (dim.: mass·speed, in SI: kg·m/s)
* `px`: X component of the momentum (dim.: mass·speed, in SI: kg·m/s)
* `py`: Y component of the momentum (dim.: mass·speed, in SI: kg·m/s)
* `pz`: Z component of the momentum (dim.: mass·speed, in SI: kg·m/s)
* `ppx`: Transformed x component of the momentum (dim.: mass·speed, in SI: kg·m/s)
* `ppy`: Transformed y component of the momentum (dim.: mass·speed, in SI: kg·m/s)
* `ppz`: Transformed z component of the momentum (dim.: mass·speed, in SI: kg·m/s)
* `PBH`: Black hole evaporation power (dim.: energy/time, in SI: watt, W)
* `R`: Planet radius
* `R1`: Radius to point 1
* `R2`: Radius to point 2
* `Remp`: Radius at which the photon is emitted
* `rs`: Schwarzschild  radius
* `rxearth`: Radius factor as a multiple of Earth radius
* `SBH`: Black hole entropy (dim.: energy/temperature, in SI: J/K)
* `Tday`: Day duration
* `tev`: Evaporation time of a black hole
* `TH`: Black hole temperature
* `tp`: Transformed time coordinate in the moving frame
* `txyr`: Duration factor as a multiple of a year
* `ux`: X component of the velocity
* `uy`: Y component of the velocity
* `uz`: Z component of the velocity
* `upx`: Transformed x component of the velocity observed in the moving frame
* `upy`: Transformed y component of the velocity observed in the moving frame
* `upz`: Transformed z component of the velocity observed in the moving frame
* `v1`: Velocity at height `h1`
* `v2`: Velocity at height `h2`
* `vg`: Tangential speed of the ground of a rotatong planet
* `Vs`: Schwarzschild  volume of a black hole
* `Vxsun`: Volume factor as a multiple of Sun volume
* `x`: X coordinate in the rest frame
* `y`: Y coordinate in the rest frame
* `z`: Z coordinate in the rest frame
* `xp`: Transformed X coordinate in the moving frame
* `yp`: Transformed Y coordinate in the moving frame
* `zp`: Transformed Z coordinate in the moving frame
* `v`: Velocity along the x axis
* `ve`: Escape velocity in a gravitational field
* `z`: Gravitational redshift parameter
* `znl`: Newtonian limit of the gravitational redshift parameter

The relativistic transformations are parametrized by the real constant `v` representing a velocity confined to the x-direction. The respective inverse transformation is then parameterized by the negative of this velocity.

#### Lorentz Transformation

The primed reference frame `[xp yp zp]` is travelling with velocity `v` in the positive x direction. Therefore, the y and z coordinates of the rest frame remain unchanged.

* To calculate `[β;γ;xp_m;tp_s;yp_m;zp_m]` (Relativistic speed ratio; Lorentz factor; Transformed time, x, y & z coordinate in the moving frame) from 5 known variables:
```rpl
x=1_m  y=2_m  z=3_m  t=4_s  v=239 833 966.4_m/s
@ Expecting [ β=0.8 γ=1.66666 66666 7 xp=-1.59889 31076 7⁳⁹ m tp=6.66666 66622 2 s yp=2 m zp=3 m ]
'ROOT(ⒺLorentz Transformation;[β;γ;xp;tp;yp;zp];[1;1;1_m;1_s;1_m;1_m])'
```

#### Time Dilation

The dilation comes from the fact that the Lorentz factor `γ` is greater or equal to one and the proper time interval is multiplied by this factor.

* To calculate `[β;γ;Δtp_s]` (Relativistic speed ratio; Lorentz factor; dilated time interval) from 3 known variables:
```rpl
Δt=4_s  v=239 833 966.4_m/s
@ Expecting [ β=0.8 γ=1.66666 66666 7 Δtp=6.66666 66666 7 s ]
'ROOT(ⒺTime Dilation;[β;γ;Δtp];[1;1;1_s])'
```

#### Space Contraction

The contraction comes from the fact that the Lorentz factor `γ` is greater or equal to one and the proper space interval is divided by this factor.

* To calculate `[β;γ;Δxp_m]` (Relativistic speed ratio; Lorentz factor; Contracted space interval) from 3 known variables:
```rpl
Δx=2_m  v=284 802 835.1_m/s
@ Expecting [ β=0.95 γ=3.20256 30761 Δxp=0.62449 97998 4 m ]
'ROOT(ⒺSpace Contraction;[β;γ;Δxp];[1;1;1_m])'
```

#### Velocity Superposition

These expressions replace the usual Galilean addition of velocities. It can be checked that superposing with `v = c` leads to `upx = c`, hence the impossibility to superpose velocities to go beyond the velocity limit `c`. Even if the velocity `v` is confined to the x-direction, all components of the observed velocity are transformed in the moving frame.

* **Example 1** To calculate `[β;γ;upx_(m/s);upy_(m/s);upz_(m/s)]` (Relativistic speed ratio; Lorentz factor; Transformed x, y & z component of the velocity observed in the moving frame) from 3 known variables:
```rpl
v=296 794 533.42_m/s  ux=284 802 835.1_(m/s)  uy=200 000 000_(m/s)  uz=250 000 000_(m/s)
@ Expecting [ β=0.99 γ=7.08881 20500 8 upx=-201 541 148.235 m/s upy=474 175 999.317 m/s upz=592 719 999.146 m/s ]
'ROOT(ⒺVelocity Superposition;[β;γ;upx;upy;upz];[1;1;1_(m/s);1_(m/s);1_(m/s)])'
```
* **Example 2** First attempt to cross the `c` speed limit, to calculate `[upx_(m/s)]` (Relativistic speed ratio; Lorentz factor; Transformed x, y & z component of the velocity observed in the moving frame) from 2 known variables:
```rpl
v=299 792 458_m/s  ux=284 802 835.1_m/s
@ Expecting [ upx=-299 792 458. m/s ]
'ROOT(ⒺVelocity Superposition;[upx];[1_(m/s)])'
```
* **Example 3** Second attempt to cross the `c` speed limit, to calculate `[upx_(m/s)]` (Relativistic speed ratio; Lorentz factor; Transformed x, y & z component of the velocity observed in the moving frame) from 2 known variables:
```rpl
ux=299 792 458_m/s  v=284 802 835.1_m/s
@ Expecting [ upx=299 792 458. m/s ]
'ROOT(ⒺVelocity Superposition;[upx];[1_(m/s)])'
```


#### Acceleration Superposition

Even if the velocity `v` is confined to the x-direction, all components of the observed acceleration are transformed in the moving frame.

* To calculate `[β;γ;apx_(m/s^2);apy_(m/s^2);apz_(m/s^2)]` (Relativistic speed ratio; Lorentz factor; Transformed x, y & z component of the acceleration observed in the moving frame) from 3 known variables:
```rpl
v=298 293 495.71_m/s  ax=100_(m/s^2)  ay=200_(m/s^2)  az=300_(m/s^2)  ux=284 802 835.1_(m/s)  uy=200 000 000_(m/s)  uz=250 000 000_(m/s)
@ Expecting [ β=0.995 γ=10.01252 34864 apx=607.03954 8234 m/s↑2 apy=4 700.07036 316 m/s↑2 apz=6 041.47314 191 m/s↑2 ]
'ROOT(ⒺAcceleration Superposition;[β;γ;apx;apy;apz];[1;1;1_(m/s^2);1_(m/s^2);1_(m/s^2)])'
```

#### E & B Fields Transformation

Even if the velocity `v` is confined to the x-direction, only the `y` & `z` transformed components of both B & E fields are modified. One can check that ratio the `EDB = E/B = c` & `EpDBp = Ep/Bp = c` remains the same.

* To calculate `[β;γ;Epx_(N/C);Epy_(N/C);Epz_(N/C);Bpx_T;Bpy_T;Bpz_T;E_(N/C);B_T;Ep_(N/C);Bp_T]` (Relativistic speed ratio; Lorentz factor; Transformed x, y & z component of the electric field & of the magnetic field;Norm of the Electric field & Magnetic field;Norm of the transformed Electric field & Magnetic field) from 7 known variables:
```rpl
v=298 293 495.71_m/s  Ex=100_(N/C)  Ey=200_(N/C)  Ez=300_(N/C)  Bx=50e-8_T  By=80e-8_T Bz=8.17135 28774 3⁳⁻⁷ T
@ Expecting [ β=0.995 γ=10.01252 34864 Epx=100 N/C Epy=-438.00926 8698 N/C Epz=5 393.09355 125 N/C Bpx=0.00000 05 T Bpy=1.79793 76526 3⁳⁻⁵ T Bpz=1.53534 77686 9⁳⁻⁶ T E=374.16573 8677 N/C B=1.24808 25607 6⁳⁻⁶ T Ep=5 411.77514 056 N/C Bp=1.80517 38781 8⁳⁻⁵ T EDB=299 792 458. m/s EpDBp=299 792 458. m/s ]
'ROOT(ⒺE & B Fields Transformation;[β;γ;Epx;Epy;Epz;Bpx;Bpy;Bpz;E;B;Ep;Bp;EDB;EpDBp];[1;1;1_(N/C);1_(N/C);1_(N/C);1_T;1_T;1_T;1_(N/C);1_T;1_(N/C);1_T;1;1])'
```

#### Longitudinal Doppler Effect

* To calculate `[β;frl]` (Relativistic speed ratio; Transformed longitudinal Doppler frequency) from 2 known variables:
```rpl
v=298 293 495.71_m/s  fs=2e3_Hz
@ Expecting [ β=0.995 frl=100.12523 4864 Hz ]
'ROOT(ⒺLongitudinal Doppler Effect;[β;frl];[1;1_Hz])'
```

#### Transverse Doppler Effect

* To calculate `[β;γ;frt]` (Relativistic speed ratio; Lorentz factor; Transformed transverse Doppler frequency) from 2 known variables:
```rpl
v=298 293 495.71_m/s  fs=2e3_Hz
@ Expecting [ β=0.995 γ=10.01252 34864 frt=20 025.04697 29 Hz ]
'ROOT(ⒺTransverse Doppler Effect;[β;γ;frt];[1;1;1_Hz])'
```

#### Light Propagation

* To calculate `[β;γ;fp;θp;Pθ]` (Relativistic speed ratio; Lorentz factor; Transformed Doppler frequency; Emission angle in the moving frame for light aberration; Angular distribution of photon in the moving frame from a source isotropic and stationary) from 4 known variables:
```rpl
v=298 293 495.71_m/s  f=2e3_Hz  α=20_°  θ=10_°
@ Expecting [ β=0.995 γ=10.01252 34864 fpr=38 748.34889 98 Hz θp=120.44203 7302 ° Pθ=2.14021 57038 4 ]
'ROOT(ⒺLight Propagation;[β;γ;fpr;θp;Pθ];[1;1;1_Hz;1_°;1])'
```

#### Energy & Momentum

The total relativistic energy `E` and the norm of the momentum `p` form the invariant `mo·c^2` which remains the same in all frames. The kinetic energy `K` is the difference between the total relativistic energy `E` and the rest energy `E₀ = mo·c^2`.

* To calculate `[β;γ;ppx_(kg*(m/s));ppy_(kg*(m/s));ppz_(kg*(m/s));Ep_J;E_J;K_J]` (Relativistic speed ratio; Lorentz factor; Transformed x, y & z component of the momentum, Transformed total energy; Total & Kinetic energy of the moving mass) from 5 known variables:
```rpl
v=299 192 873.084 m/s  px=10_(kg*(m/s))  py=20_(kg*(m/s))  pz=30_(kg*(m/s))  E=1.42176 77735 4e19_J
@ Expecting [ β=0.998 γ=15.81929 99292 ppx=-7.48730 91346 7⁳¹¹ kg·m/s ppy=20 kg·m/s ppz=30 kg·m/s Ep=2.24913 70834 6⁳²⁰ J E₀=8.98755 17873 9⁳¹⁷ J m0=10. kg p=4.73302 17960 1⁳¹⁰ kg·m/s K=1.33189 22556 7⁳¹⁹ J ]
'ROOT(ⒺEnergy & Momentum;[β;γ;ppx;ppy;ppz;Ep;E₀;m0;p;K];[1;1;1_(kg*(m/s));1_(kg*(m/s));1_(kg*(m/s));1_J;1_J;1_kg;1_(kg*(m/s));1_J])'
```

#### Ultrarelativistic Cases

* **Example 1** In the 27 km circonference accelerator of LHC, protons are accelerated to kinetic energy of 6.8 TeV. To calculate `[E₀_J;γ;β;v_m/s;Δt_s;Δxp_m]` (Rest energy; Lorentz factor; Relativistic speed ratio; Speed; Proper time; Contracted space interval) from 4 known variables, one can calculate the speed, the contracted space interval and proper time of the protons:
```rpl
K=6.8_TeV  m0='Ⓒmp'  Δx=27_km  Δtp='Δx/(299 792 455.147_m/s)'  Δtp=0.00009 00623 07_s
@ Expecting [ E₀=1.50327 76180 2⁳⁻¹⁰ J γ=7 248.36782 709 β=0.99999 99904 83 v=299 792 455.147 m/s Δt=1.24251 84420 6⁳⁻⁸ s Δxp=3.72497 65249 3 m ]
'ROOT(ⒺUltrarelativistic Cases;[E₀;γ;β;v;Δt;Δxp];[1_J;1;1;1_(m/s);1_s;1_m])'
```
* **Example 2** The "Oh-My-God" particle (probably a proton) had a kinetic energy of 3.2e20 eV. To calculate `[E₀_J;γ;β;v_m/s;Δt_s;Δxp_m]` (Rest energy; Lorentz factor; Relativistic speed ratio; Speed; Proper time; Contracted space interval) from 4 known variables, in order to calculate the speed, the contracted space interval and proper time of the proton, the precision needs to be set to 32 digits and 28 significant digits:
```rpl
Modes 'MyModes' STO
32 Precision 28 Sig @ Need high precision for this one
K=3.2e20_eV  m0='Ⓒmp'  Δx=100_km  Δtp='Δx/(299 792 457.99999 99999 99998 7113_m/s)'  Δtp=0.00033 35640 95198 15204 95755 781 s
781_s
@ Expecting [ E₀=1.50327 76180 2⁳⁻¹⁰ J γ=3.41052 60362 9⁳¹¹ β=1. v=299 792 458 m/s Δt=9.78042 95187 6⁳⁻¹⁶ s Δxp=2.93209 90057 2⁳⁻⁷ m ]
'ROOT(ⒺUltrarelativistic Cases;[E₀;γ;β;v;Δt;Δxp];[1_J;1;1;1_(m/s);1_s;1_m])'
ResetModes MyModes @ Restore initial state
```

#### Gravitational Time Dilation

* To calculate `[ve_m/s;βe;γG;ΔtpG_s]` (Excape speed; Relativistic escape speed ratio; Lorentz factor associated to gravitational dilation; Gravitational dilated time interval) from 3 known variables:
```rpl
M=2.32e30_kg  r=6.96e3_m  Δt=1e6_s
@ Expecting [ ve=210 939 169.746 m/s βe=0.70361 73329 83 γG=1.40730 28724 7 ΔtpG=1 407 302.87247 s ]
'ROOT(ⒺGravitational Time Dilation;[ve;βe;γG;ΔtpG];[1_m/s;1;1;1_s])'
```

#### Gravitational Redshift

* To calculate `[rs_m;λ∞_nm;z;λ1_nm;zNL]` (Schwarzschild  radius; Wavelength of the photon as measured by the observer at infinity; Gravitational redshift; Wavelength of the photon as measured by the observer at position `R1`) from 7 known variables:
```rpl
λe=550_nm  λ2=550_nm  M=2.32e30_kg  Remp=70_km  R2=50e6_km  R1=10e6_km  M=4.10227 55e30_kg
@ Expecting [ rs=6 092.83106 622 m λ∞=575.62138 4944 nm z=0.04658 43362 62 λ1=549.99986 5958 nm zNL=4.35202 21901 5⁳⁻² ]
'ROOT(ⒺGravitational Redshift;[rs;λ∞;z;λ1;zNL];[1_m;1_nm;1;1_nm;1])'
```

#### Circumnavigating Airplanes

It is assumed that the planes are circumnavigating at the same altitude `h`, same latitude `φ` and the during same flight duration `Δt` measured in the airplanes. The ground is rotating with the planet at the angular frequency `ω`. The Schwarzschild metric is taken into account. The calculation should formally invokes an integral for the elapsed proper time along a path and is approximated here to the first order in speed since the velocities of the plane `vp` and the planet ground `vg` are << `c` (slow airplanes over a slow rotating planet).

* **Example 1** To calculate for a standard jet (500_mph) `[Δt_s;vg_m/s;βp;βg;MGu_m;Δτg_ns;ΔτpE_ns;ΔτpW_ns;ΔτE_ns;ΔτW_ns;ΔτWE_ns]` (Flight time duration of the circumnavigation trip at latitude `φ`; Ground speed of rotating earth at latitude `φ`; Plane speed ratio; Ground speed ratio; Reduced gravitational mass given in geometrized units; Elapsed time variation due to the ground tangential velocity; Elapsed time variation due to the plane altitude and velocity in the Eastward & Westward direction; Flight time in the Eastward & Westward direction; Time difference between westward and eastward flights) from 6 known variables:
```rpl
vp=500_mph  Tday=86400_s  R=6371_km  hp=1e4_m  M=5.972168e24_kg  φ=7_°
@ Expecting [ Δt=177 754.98724 2 s vg=459.85873 5513 m/s βp=7.45582 46558 7⁳⁻⁷ βg=1.53392 36303⁳⁻⁶ MGu=4.43502 76722 1⁳⁻³ m Δτg=177 754.98711 8 s ΔτpE=177 754.98711 8 s ΔτpW=177 754.98711 8 s ΔτE=-58.77919 8501 ns ΔτW=347.80567 188 ns ΔτWE=406.58487 0381 ns ]
'ROOT(ⒺCircumnavigating Airplanes;[Δt;vg;βp;βg;MGu;Δτg;ΔτpE;ΔτpW;ΔτE;ΔτW;ΔτWE];[1_s;1_m/s;1;1;1_m;1_s;1_s;1_s;1_ns;1_ns;1_ns])'
```
* **Example 2** To calculate for the circumnavigation of the Concorde at maximal speed (Mach 2.04) flying at an altitude of 60000 feet `[Δt_s;vg_m/s;βp;βg;MGu_m;Δτg_ns;ΔτpE_ns;ΔτpW_ns;ΔτE_ns;ΔτW_ns;ΔτWE_ns]` (Flight time duration of the circumnavigation trip at latitude `φ`; Ground speed of rotating earth at latitude `φ`; Plane speed ratio; Ground speed ratio; Reduced gravitational mass given in geometrized units; Elapsed time variation due to the ground tangential velocity; Elapsed time variation due to the plane altitude and velocity in the Eastward & Westward direction; Flight time in the Eastward & Westward direction; Time difference between westward and eastward flights) from 6 known variables:
```rpl
vp=605.27777 77777 77777 77777_m/s  Tday=86400_s  R=6371e3_m  hp=18288_m  M=5.972168e24_kg  φ=12_°
@ Expecting [ Δt=64 689.99803 66 s vg=453.18771 1296 m/s βp=2.01898 93428 8⁳⁻⁶ βg=1.51167 14887 4⁳⁻⁶ MGu=4.43502 76722 1⁳⁻³ m Δτg=64 689.99799 14 s ΔτpE=64 689.99799 12 s ΔτpW=64 689.99799 16 s ΔτE=-200.38946 8271 ns ΔτW=194.48457 0936 ns ΔτWE=394.87403 9207 ns ]
'ROOT(ⒺCircumnavigating Airplanes;[Δt;vg;βp;βg;MGu;Δτg;ΔτpE;ΔτpW;ΔτE;ΔτW;ΔτWE];[1_s;1_m/s;1;1;1_m;1_s;1_s;1_s;1_ns;1_ns;1_ns])'
```

#### Clocks at different heights

It is assumed that the two clocks are at rest with respect to the ground at a latitude `φ` and are rotating with the planet at the angular frequency `ω`. The clocks are at their respective heights `h1` and `h2` for instance at the bottom & top of a mountain. For simplicity, the planet is assumed to have a spherical distribution. The Schwarzschild metric is taken into account. The calculation should formally invoke an integral for the elapsed proper time along a path and is approximated here to the first order in speed since the tangential velocities at height `h1` and `h2` are << `c` (slow rotating planet). As a consequence, the rate of time dilation per meter of height is calculated.

* **Example 1a)** (Earth): To calculate `[ω_r/s;v1_m/s;v2_m/s;MGu_m;γv1;γv2;γG1;γG2;γ21]` (Angular velocity associated to planet rotation; Velocity at height `h1` & `h2` and latitude `φ`; Reduced gravitational mass given in geometrized units; Lorentz factor for velocity `v1` & `v2`; Lorentz factor associated to gravitational dilation at height `h1` & `h2`; Factor of combined special and general relativity effects) from 6 known variables (choose `h2 > h1`):
```rpl
Tday=86400_s  R=6371e3_m  h1=0_m  h2=2000_m  M=5.972168e24_kg  φ=15_°
@ Expecting [ ω=7.27220 52166 4⁳⁻⁵ r/s v1=447.52521 416 m/s v2=447.66570 2376 m/s MGu=4.43502 76722 1⁳⁻³ m γv1=1. γv2=1. γG1=1.00000 00007 γG2=1.00000 00007 γ21=1. ]
'ROOT(ⒺClocks at different heights;[ω;v1;v2;MGu;γv1;γv2;γG1;γG2;γ21];[1_r/s;1_m/s;1_m/s;1_m;1;1;1;1;1])'
@ Save result for later use
```
* **Consequence** To check the validity of a well-known APPROXIMATION which is valid when `Δh/R < 0.1%` => special relativity corrections are negligible which means `ABS(γv1/γv2-1) < 0.1%` => `γ21=γG1/γG2` Then the APPROXIMATE RESULT is `γG1/γG2 ≈ 1 + gloc*Δh/Ⓒc^2` with `gloc=ⒸG*M/R^2`. Let's verify precisely these relations in 3 steps with the final CONSEQUENCE:

* **Example 1b)** The prerequisite conditions & their direct consequence are given by:
```rpl
Δh='ABS((h2_m)-(h1_m))'  gloc='ⒸG*(M_kg)/((R_m)+(h1_m))^2'  approx1='ABS(γG1/γG2-1)'  approx2='gloc*Δh/Ⓒc^2'
"1a) Prerequisite conditions:"
"(Δh_m)/((R_m)+(h1_m)) < 0.1/100  AND  ABS(γv1/γv2-1) < 0.1/100"
'(Δh_m)/((R_m)+(h1_m)) < 0.1/100  AND  ABS(γv1/γv2-1) < 0.1/100'
@ Expecting True
@ Save result for later use
```
* **Example 1c)** EVAL => True, then APPROXIMATION can be checked (EVAL => True) by:
```rpl
"1b) APPROXIMATION check:"
"→NUM(ABS(approx1/approx2-1)) < 0.1/100"
'→NUM(ABS(approx1/approx2-1)) < 0.1/100'
@ Expecting True
@ Save result for later use
```
* **Example 1d)** The important CONSEQUENCE is that the following value is the RATE OF TIME DILATION per meter of height due to a gravitational field `gloc` at height `h1`:
```rpl
"=> Rate of t Dilation /m - vert :"
"ABS(γ21-1)/Δh≈gloc/Ⓒc^2="
@ Expecting 1.09265 01350 9⁳⁻¹⁶ m⁻¹
'→NUM(gloc/Ⓒc^2)'
@ Save result for later use
```
* **Example 2a)** (Earth, Mount Everest):  This mount has an height of 3660_m with repect to the surrounding ground which is at an altitude of 5200_m. To calculate `[ω_r/s;v1_m/s;v2_m/s;MGu_m;γv1;γv2;γG1;γG2;γ21]` (Angular velocity associated to planet rotation; Velocity at height `h1` & `h2` and latitude `φ`; Reduced gravitational mass given in geometrized units; Lorentz factor for velocity `v1` & `v2`; Lorentz factor associated to gravitational dilation at height `h1` & `h2`; Factor of combined special and general relativity effects) from 6 known variables (maintain 24 digits of precision & choose `h2 > h1`):
```rpl
Tday=86400_s  R=6371e3_m  h1=5200_m  h2=8860_m  M=5.972168e24_kg  φ=15_°
@ Expecting [ ω=7.27220 52166 4⁳⁻⁵ r/s v1=447.89048 3523 m/s v2=448.14757 6959 m/s MGu=4.43502 76722 1⁳⁻³ m γv1=1. γv2=1. γG1=1.00000 00007 γG2=1.00000 00007 γ21=1. ]
'ROOT(ⒺClocks at different heights;[ω;v1;v2;MGu;γv1;γv2;γG1;γG2;γ21];[1_r/s;1_m/s;1_m/s;1_m;1;1;1;1;1])'
@ Save result for later use
```
* **Consequence** To check the validity of a well-known APPROXIMATION which is valid when `Δh/R < 0.1%` => special relativity corrections are negligible which means `ABS(γv1/γv2-1) < 0.1%` => `γ21=γG1/γG2` Then the APPROXIMATE RESULT is `γG1/γG2 ≈ 1 + gloc*Δh/Ⓒc^2` with `gloc=ⒸG*M/R^2`. Let's verify precisely these relations in 3 steps with the final CONSEQUENCE:
* **Example 2b)** The prerequisite conditions & their direct consequence are given by:
```rpl
Δh='ABS((h2_m)-(h1_m))'  gloc='ⒸG*(M_kg)/((R_m)+(h1_m))^2'  approx1='ABS(γG1/γG2-1)'  approx2='gloc*Δh/Ⓒc^2'
"2a) Prerequisite CONDITIONS:"
"(Δh_m)/((R_m)+(h1_m)) < 0.1/100  AND  ABS(γv1/γv2-1) < 0.1/100"
'(Δh_m)/((R_m)+(h1_m)) < 0.1/100  AND  ABS(γv1/γv2-1) < 0.1/100'
@ Expecting True
@ Save result for later use
```
* **Example 2c)** EVAL => True, then APPROXIMATION can be checked (EVAL => True) by:
```rpl
"1b) APPROXIMATION check:"
"→NUM(ABS(approx1/approx2-1)) < 0.1/100"
'→NUM(ABS(approx1/approx2-1)) < 0.1/100'
@ Expecting True
@ Save result for later use
```
* **Example 2d)** The important CONSEQUENCE is that the following value is the RATE OF TIME DILATION per meter of height due to a gravitational field  `gloc` at height `h1`:
```rpl
"=> Rate of t Dilation /m - vert :"
"ABS(γ21-1)/Δh≈gloc/Ⓒc^2="
'→NUM(gloc/Ⓒc^2)'
@ Expecting 1.09086 86778 4⁳⁻¹⁶ m⁻¹
```

#### B H Schwarzschild Geometry

* For Sagittarius A*, the supermassive black hole at the Galactic Center of the Milky Way to calculate `[rs_m;ve_(m/s);Vs_(m^3);Vxsun;rxearth;Mxsun;Mxearth]` (Schwarzschild radius; Escape velocity; Schwarzschild volume; Factor multiplicative of Sun volume, of Earth radius, of Sun mass & of Earth mass) from 3 known variables (maintain 24 digits of precision):
```rpl
M=8.54e36_kg  r=12e9_m  V=8.54105 09309e30_m^3
@ Expecting [ rs=1.26838 81739 7⁳¹⁰ m ve=299 792 458. m/s Vs=8.54761 91182 1⁳³⁰ m↑3 Vxsun=6 048.90292 557 rxearth=1 883.53476 691 Mxsun=4 294 694.49334 Mxearth=1.42996 64711 4⁳¹² ]
'ROOT(ⒺB H Schwarzschild Geometry;[rs;ve;Vs;Vxsun;rxearth;Mxsun;Mxearth];[1_m;1_(m/s);1_(m^3);1;1;1;1])'
```

#### B H Thermodynamics

* **Example 1** For M31*, the supermassive black hole at the Galactic Center of Andromeda Galaxy to calculate `[rs_m;As_(m^2);TH_K;PBH_W;SBH_(J/K);tev_s;Mxsun;MxSagA;Mxearth;txyr]` (Schwarzschild radius; Schwarzschild area; Black hole temperature; Black hole evaporation power; Black hole entropy; Evaporation time; Multiplicative factor of Sun mass, of Sagittarius A* mass & of Earth mass; Multiplicative factor of a year) from 2 known variables (maintain 24 digits of precision):
```rpl
M=1.708e45_kg  t=4.18902 53989e119_s
@ Expecting [ rs=2.53677 63479 3⁳¹⁸ m As=8.08675 38442 8⁳³⁷ m↑2 TH=7.18325 91955 2⁳⁻²³ K PBH=1.22087 75567 7⁳⁻⁵⁸ W SBH=1.06850 79039 3⁳⁸⁴ J/K tev=4.19117 60841 4⁳¹¹⁹ s Mxsun=8.58938 89866 7⁳¹⁴ MxSagA=200 000 000. Mxearth=2.85993 29422 7⁳²⁰ txyr=1.32742 20469 6⁳¹¹² ]
'ROOT(ⒺB H Thermodynamics;[rs;As;TH;PBH;SBH;tev;Mxsun;MxSagA;Mxearth;txyr];[1_m;1_(m^2);1_K;1_W;1_(J/K);1_s;1;1;1;1])'
```
* **Example 2** For a very small black hole having the mass of 1000_kg, to calculate `[rs_m;As_(m^2);TH_K;PBH_W;SBH_(J/K);tev_s;Mxsun;MxSagA;Mxearth;txyr]` (Schwarzschild radius; Schwarzschild area; Black hole temperature; Black hole evaporation power; Black hole entropy; Evaporation time; Factor multiplicative of Sun mass, of Sagittarius A* mass & of Earth mass; Multiplicative factor of a year) from 2 known variables (maintain 24 digits of precision):
```rpl
M=1000_kg  t=8.40716 15834 7⁳⁻⁸ s
@ Expecting [ rs=1.48523 20538 2⁳⁻²⁴ m As=2.77203 36055 6⁳⁻⁴⁷ m↑2 TH=1.22690 06705 9⁳²⁰ K PBH=3.56162 21447 8⁳²⁶ W SBH=0.36627 05548 53 J/K tev=8.41147 78997⁳⁻⁸ s Mxsun=5.02891 62685 4⁳⁻²⁸ MxSagA=1.17096 01873 5⁳⁻³⁴ Mxearth=1.67443 38069 5⁳⁻²² txyr=2.66406 87452 4⁳⁻¹⁵ ]
'ROOT(ⒺB H Thermodynamics;[rs;As;TH;PBH;SBH;tev;Mxsun;MxSagA;Mxearth;txyr];[1_m;1_(m^2);1_K;1_W;1_(J/K);1_s;1;1;1;1])'
```

## Modern Physics

The 43 variables in the Modern Physics section are :

* `β`: Relativistic speed ratio
* `φ`: Work function of the substance([Photoelectric Effect](#Photoelectric Effect))(dim.: charge·voltage, in SI : eV); or Angle of the scattered electron ([Compton Scattering](#Compton Scattering))
* `θ`: Scattered photon angle of deflection ([Photoelectric Effect](#Photoelectric Effect)) & ([Compton Scattering](#Compton Scattering)), or Angle between incident photon and cristallographic plane ([DeBroglie Wave](#De Broglie Wave))
* `γ`: Lorentz relativistic factor
* `%rFr12`: Relative % of change between distribution fractions integrated from `f1` to `f2`
* `%rFr34`: Relative % of change between distribution fractions integrated from `f3` to `f4`
* `λ`: Wavelength of the incident photon ([Compton Scattering](#Compton Scattering))
* `λp`: Wavelength of the diffused photon
* `A`: Area, or Total activity ([Radioactivity](#Radioactivity)) (dim.: number of decay/time, in SI: becquerel, Bq)
* `d`: Interatomic distance between cristallographic plane
* `En`: Electron energy in level `n` (dim.: charge·voltage, in SI: eV)
* `Enp`: Electron energy in level `np` (dim.: charge·voltage, in SI: eV)
* `ebfafb`: Emissive power in the range `fa` to `fb` (dim.: energy/time·area, in SI: W/m^2)
* `eb`: Total emissive power for the entire Planck spectrum (dim.: energy/time·area, in SI: W/m^2)
* `Eph`: Inident photon energy (dim.: charge·voltage; in SI: eV)
* `Epph`: Diffused photon energy (dim.: charge·voltage; in SI: eV)
* `f`: Frequency of the photon (dim.: 1/time, in SI: hertz, Hz)
* `f0`: Threshold frequency (dim.: 1/time, in SI: hertz, Hz)
* `f1`: Lower frequency limit of integration (dim.: 1/time, in SI: hertz, Hz)
* `f2`: Upper frequency limit of integration (dim.: 1/time, in SI: hertz, Hz)
* `f3`: Lower frequency limit of integration (dim.: 1/time, in SI: hertz, Hz)
* `f4`: Upper frequency limit of integration (dim.: 1/time, in SI: hertz, Hz)
* `fa`: Lower frequency limit of integration (dim.: 1/time, in SI: hertz, Hz)
* `fb`: Upper frequency limit of integration (dim.: 1/time, in SI: hertz, Hz)
* `fpeak`: Frequency of maximum emissive power for the Planck distribution (dim.: 1/time, in SI: hertz, Hz)
* `Frfafb`: Fraction of total emissive power in the range `fa` to `fb`
* `Frfafb`: Fraction of Planck emissive power in the range `fa` to `fb`
* `FrPl12`: Fraction of Planck emissive power in the range `f1` to `f2`
* `FrWn12`: Fraction of Wien emissive power in the range `f1` to `f2`
* `FrRJ12`: Fraction of Rayleign-Jeans emissive power in the range `f1` to `f2`
* `FrPl34`: Fraction of Planck emissive power in the range `f3` to `f4`
* `FrWn34`: Fraction of Wien emissive power in the range `f3` to `f4`
* `FrRJ34`: Fraction of Rayleign-Jeans emissive power in the range `f3` to `f4`
* `K`: Kinetic energy of scattered electron (dim.: charge·voltage; in SI: eV)
* `Kmax`: Maximum kinetic energy of photoelectron ([Photoelectric Effect](#Photoelectric Effect)) (dim.: charge·voltage; in SI: eV)
* `p`: Momentum (dim.: mas·speed, in SI: kg·m/s)
* `m`: Mass
* `q`: Heat transfer rate (dim.: energy/time, in SI: watt, W)
* `r`: Radius of electron orbit in level `n`
* `T`: Temperature
* `V0`: Stopping potential (dim.: energy/charge, In SI: volt,V)
* `v`: Speed of emitted electron
* `vmax`: Maximum speed of ejected photoelectron

#### Planck & Wien Comparison

In this section, two comparisons are done between the Planck and Wien spectral distributiona. Based on a incomplete thermodynamic argument, the latter is an approximation of the true Planck law describing the spectral distribution for the light emitted by a black-body. The choice of temperature `T` determines the frequency ranges for integration between `f1` & `f2`, or between `f3` & `f4`. One shall determine in which frequency interval both distribution differs notably or agree. The asymptotic agreement for large frequency is clearly illustrated in the picture. The user is free to choose one or the other comparison fractions (replacing it in `Frfafb`) to compute the corresponding enissive power `ebfafb` and the heat transfer rate `q` from the black-body. Or, For the Planck distribution, one can choose any other values for `fa` & `fb` and compute the corresponding `FrPlab`, `ebfafb` and `q`.

![Planck & Wien Comparison](img/Planck_and_Wien_Distributions.bmp)

* To calculate `[fpeak_THz;f1_THz;f2_THz;FrPl12;FrWn12;%rFr12;f3_THz;f4_THz;FrPl34;FrWn34;%rFr34;FrPlab;eb_(W/m^2);ebfafb_(W/m^2);q_W]` (Frequency of maximum emissive power for the Planck distribution; Lower & Upper frequency limits of integration; Fractions of Planck & Wien emissive power in the range `f1` to `f2`; Relative % of change between distribution fractions integrated from `f3` to `f4`; Lower & Upper frequency limits of integration; Fractions of Planck & Wien emissive power in the range `fa` to `fb`; Total emissive power for the entire Planck spectrum; Emissive power in the range `fa` to `fb`; Heat transfer rate) from 5 known variables:
```rpl
T=1273.15_K  A=100_cm^2  fa=7.48475 43283 5⁳¹³ Hz  fb=3.18337 69964 2⁳¹⁴ Hz  Frfafb=0.64388 90934 2
@ Expecting [ fpeak=74.84754 32835 THz f1=106.11256 6547 THz f2=238.75327 4732 THz FrPl12=0.38336 04816 94 FrWn12=0.38088 77248 71 %rFr12=0.64502 13155 81 f3=0.26528 14163 69 THz f4=66.32035 40922 THz FrPl34=0.28402 76245 74 FrWn34=0.22398 47200 01 %rFr34=21.13981 15457 FrPlab=0.64388 90934 2 eb=148 980.70811 W/m↑2 ebfafb=95 927.05308 19 W/m↑2 q=959.27053 0819 W ]
'ROOT(ⒺPlanck & Wien Comparison;[fpeak;f1;f2;FrPl12;FrWn12;%rFr12;f3;f4;FrPl34;FrWn34;%rFr34;FrPlab;eb;ebfafb;q];[1_THz;1_THz;1_THz;1;1;1;1_THz;1_THz;1;1;1;1;1_(W/m^2);1_(W/m^2);1_W])'
```

#### Planck & Rayleigh‐Jeans Comparison

#### Planck & Rayleigh-Jeans Comparison

In this section, two comparisons are done between the Planck and Rayleigh-Jeans spectral distributiona. Based on the equipartition theorem argument, the latter is an approximation of the true Planck law describing the spectral distribution for the light emitted by a black-body. The choice of temperature `T` determines the frequency ranges for integration between `f1` & `f2`, or between `f3` & `f4`. One shall determine in which frequency interval both distribution agree or differs considerably, leading to a divergence called UV catastrophy corresponding to unphysical fractions greather than one. The asymptotic agreement for small frequency is clearly illustrated in the picture. The user is free to choose one or the other comparison fractions (replacing it in `Frfafb`) to compute the corresponding enissive power `ebfafb` and the heat transfer rate `q` from the black-body. Or, For the Planck distribution, one could choose any other values for `fa` & `fb` and computes the corresponding `FrPlab`, `ebfafb` and `q`.

![Planck & Rayleigh-Jeans Comparison](img/Planck_and_Rayleigh-Jeans_Distributions.bmp)

* To calculate `[fpeak_THz;f1_THz;f2_THz;FrPl12;FrRJ12;%rFr12;f3_THz;f4_THz;FrPl34;FrRJ34;%rFr34;FrPlab;eb_(W/m^2);ebfafb_(W/m^2);q_W]` (Frequency of maximum emissive power for the Planck distribution; Lower & Upper frequency limits of integration; Fractions of Planck & Rayleigh‐Jeans emissive power in the range `f1` to `f2`; Relative % of change between distribution fractions integrated from `f3` to `f4`; Lower & Upper frequency limits of integration; Fractions of Planck & Rayleigh‐Jeans emissive power in the range `fa` to `fb`; Total emissive power for the entire Planck spectrum; Emissive power in the range `fa` to `fb`; Heat transfer rate) from 5 known variables:
```rpl
T=1273.15_K  A=100_cm^2  fa=2.65281 41636 9⁳¹⁰ Hz  fb=7.48475 43283 5⁳¹³ Hz  Frfafb=0.35399 34269 15
@ Expecting [ fpeak=74.84754 32835 THz f1=45.09784 07827 THz f2=98.15412 40564 THz FrPl12=0.41306 62386 78 FrRJ12=2.34783 01416 5 %rFr12=468.39071 3596 f3=2.65281 41636 9⁳⁻² THz f4=1.32640 70818 4 THz FrPl34=6.29668 51249 6⁳⁻⁶ FrRJ34=6.41618 75792 7⁳⁻⁶ %rFr34=1.89786 29538 3 FrPlab=0.35399 34269 15 eb=148 980.70811 W/m↑2 ebfafb=52 738.19140 8 W/m↑2 q=527.38191 408 W ]
'ROOT(ⒺPlanck & Rayleigh‐Jeans Comparison;[fpeak;f1;f2;FrPl12;FrRJ12;%rFr12;f3;f4;FrPl34;FrRJ34;%rFr34;FrPlab;eb;ebfafb;q];[1_THz;1_THz;1_THz;1;1;1;1_THz;1_THz;1;1;1;1;1_(W/m^2);1_(W/m^2);1_W])'
```

#### Photoelectric Effect

Einstein explained the photoelectric effect with the energy quantification of the electromagnetic wave. The photoelectron is then emitted only if the energy `E` of the incident photon is greather or equal to the work function `φ` of the material. A simple energy budget equation determines the maximum kinetic energy `Kmax` of the photoelectron.

* To calculate `[f_THz;Eph_eV;f0_THz;λ0_nm;Kmax_eV;Vo_V;vmax_m/s]` (Frequency, Photon energy; Threshold frequency; Threshold wavelength; Maximum kinetic energy of photoelectron; Stoping potential; Maximum speed of photoelectron) from 2 known variables:
```rpl
φ=4.01_eV  λ=207_nm
@ Expecting [ f=1 448.27274 396 THz Eph=5.98957 22016 1 eV f0=969.61410 7285 THz λ0=309.18739 2951 nm Kmax=1.97957 22016 1 eV Vo=1.97957 30615 6 V vmax=834 471.41457 5 m/s ]
'ROOT(ⒺPhotoelectric Effect;[f;Eph;f0;λ0;Kmax;Vo;vmax];[1_THz;1_eV;1_THz;1_nm;1_eV;1_V;1_m/s])'
```

#### Compton Scattering

In the Compton Scattering, both energy and momentum are conserved during the collision of the incident photon and the electron, which underlines the fact that the photon must henceforth be considered as a particle. When a high frequency `f` (or energy `E = hf`) photon scatters due to an interaction with an electron, there is a decrease in the energy of the photon scattered at an angle `θ` and thus, an increase in its wavelength `λp`. The kinetic energy of the scattered electron `Kmax` is relativist.

![Compton Scattering_BW](img/Compton_Scattering_BW.bmp)

* To calculate `[λp_nm;K_eV;γ;β;v_m/s;Eph_eV;Epph_eV;p_(kg*m/s);φ_°]` (Wavelength of scattered photon; Kinetic energy of scattered electron; Lorentz factor; Speed of the scattered electron; Energy of the Incident & Scattered photon; Momentum of the scattered electron; Angle of scattering of the electron) from 2 known variables:
```rpl
θ=40_°  λ=0.024_nm
@ Expecting [ λp=2.45676 48762 3⁳⁻² nm K=1 193.63352 749 eV γ=1.00233 58835 6 β=6.82308 49980 3⁳⁻² v=20 455 094.227 m/s Eph=51 660.06023 89 eV Epph=50 466.42671 14 eV p=1.86768 55511 5⁳⁻²³ kg·m/s φ=68.16075 25239 ° ]
'ROOT(ⒺCompton Scattering;[λp;K;γ;β;v;Eph;Epph;p;φ];[1_nm;1_eV;1;1;1_m/s;1_eV;1_eV;1_(kg*m/s);1_°])'
```

#### De Broglie Wave

At all scales where measurements have been possible, matter exhibits wave-like behavior (e.g. Young interference for protons, even for molecules). More precisely, a beam of neutron can be diffracted just like a beam of light or a water wave as it is the case in the Bragg diffraction. Here, the interference is constructive when the phase difference between the matter wave reflected off different atomic planes at an angle `θ` is a multiple of 2π, giving the Following condition: `2·d·SINθ = n·λ` with `n` integer and where `θ` is mesured between the refected waves trajectory and the atomic plane.

* To calculate `[λ_nm;K_eV;v_m/s;d_nm]` (De Broglie wavelength of scattered photon; Kinetic energy of scattered electron; Speed of the scattered electron; Distance between adjacent atomic planes) from 3 known variables:
```rpl
θ=40_°  p=1e-23_kg*m/s m=Ⓒme n=2
@ Expecting [ λ=0.06626 07015 nm K=342.58664 2473 eV v=10 977 691.0426 m/s d=0.10308 33521 08 nm ]
'ROOT(ⒺDe Broglie Wave;[λ;K;v;d];[1_nm;1_eV;1_m/s;1_nm])'
```

#### Bohr Atomic Model

Since the hydrogen atom is a bound system between the proton of the nucleus and the electron located at a level `n`, the binding energy is calculated with a negative expression, the value 0 corresponding to a free electron or occupying a level n which tends to infinity. A transition which gives a positive energy difference corresponds to the emission of a final photon `np` > initial `n`, or if it is negative, to the absorption of a photon.

* **Example 1** In the case of an emission, to calculate `[Enp_eV;En_eV;r_m;f_THz;Eph_eV;λ_nm;r_m]` (Energy of the final atomic level `np`; Energy of the initial atomic level `n`; Radius of the initial atomic level `n`; Frequency, Energy & Wavelength of the emitted photon) from 3 known variables:
```rpl
np=2  n=1  Z=1
@ Expecting [ Enp=-3.40142 18031 3 eV En=-13.60568 72125 eV r=5.29177 21054 4⁳⁻¹¹ m f=2 467.38147 018 THz Eph=10.20426 54094 eV λ=121.50227 3411 nm ]
'ROOT(ⒺBohr Atomic Model;[Enp;En;r;f;Eph;λ];[1_eV;1_eV;1_m;1_THz;1_eV;1_nm])'
```
* **Example 2** In the case of an absorption, to calculate `[Enp_eV;En_eV;r_m;f_THz;Eph_eV;λ_nm]` (Energy of the final atomic level `np`; Energy of the initial atomic level `n`; Radius of the initial atomic level n; Frequency, Energy & Wavelength of the absorbed photon) from 3 known variables (Note: instead to `n→∞` one can choose `n=9.99999E999999`):
```rpl
np=2  n=9.99999E999999  Z=1
@ Expecting [ Enp=-3.40142 18031 3 eV En=-1.36057 14423 9⁳⁻¹⁹⁹⁹⁹⁹⁹ eV r=5.29176 15219⁳¹⁹⁹⁹⁹⁸⁹ m f=-822.46049 0061 THz Eph=-3.40142 18031 3 eV λ=-364.50682 0234 nm ]
'ROOT(ⒺBohr Atomic Model;[Enp;En;r;f;Eph;λ];[1_eV;1_eV;1_m;1_THz;1_eV;1_nm])'
```

## Nuclear Physics
The 52 variables in the Nuclear Physics section are:

* `λ`: Decay constant (Radioactivity) (dim.: 1/time, in SI: s^-1)
* `Δm`: Mass default
* `A`: Total activity at time `t` ([Radioactivity](#Radioactivity)) (dim.: number of decay/time, in SI: becquerel, Bq), or Mass number ([Nuclear Physics](#Nuclear Physics))
* `abdaughter`: Abundance of the daughter nuclide
* `abparent`: Abondance of the parent radionuclide
* `abtot`: Total abondance of the nuclide
* `AY1`: Mass number of the first nuclide `Y1` produced by a fission
* `AY2`: Mass number of the second nuclide `Y2` produced by a fission
* `AXα`: Mass number of the radionuclide `X` undergoing α decay
* `AYα`: Mass number of the daughter nuclide `Y` from α decay
* `AXβ⊖`: Mass number of the radionuclide `X` undergoing β⊖ decay
* `AYβ⊖`: Mass number of the daughter nuclide `Y` from β⊖ decay
* `AXβ⊕`: Mass number of the radionuclide `X` undergoing β⊕ decay
* `AYβ⊕`: Mass number of the daughter nuclide `Y` from β⊕ decay
* `Aa`: Mass number of the incident nuclide or particle `a`
* `Ab`: Mass number of the product nuclide or particle `b`
* `AX`: Mass number of the reactant nuclide `X`
* `AY`: Mass number of the product nuclide `Y`
* `A0`: Initial total activity (dim.: number of decay/time, in SI: becquerel, Bq)
* `EB`: Nuclear binding energy (dim.: charge·voltage, in SI: MeV)
* `EBse`: Semiempirical nuclear binding energy (dim.: charge·voltage, in SI: MeV)
* `K`: Kinetic energy of the emitted `α` particle (dim.: charge·voltage, in SI: MeV)
* `Kmax`: Maximum kinetic energy of the electron ([β⊖ Decay](#β⊖ Decay)), or of the positron ([β⊕ Decay](#β⊕ Decay)) (dim.: charge·voltage, in SI: MeV)
* `ΔKtot`: Variation of total kinetic energy (dim.: charge·voltage, in SI: MeV)
* `ma`: Mass of incident nuclide or particle `a` (In SI: u)
* `mb`: Mass of outgoing nuclide or particle `b` (In SI: u)
* `mX`: Mass of reactant neutral atom `X` (In SI: u)
* `mY`: Mass of product neutral atom `X` (In SI: u)
* `MW`: Mass weight (dim.: mass/mol, in SI: g/mol)
* `N`: Number of nuclide at time `t` ([Radioactivity](#Radioactivity)), or Number of neutron ([Nuclear Physics](#Nuclear Physics))
* `nn`: Number of neutrons produced in a fission reaction
* `N0`: Initial number of nuclide
* `Q`: Reaction energy of a nuclear reaction (dim.: charge·voltage, in SI: MeV)
* `Qα`: Reaction energy of an α decay (dim.: charge·voltage, in SI: MeV)
* `Qβ⊖`: Reaction energy of a β⊖ decay (dim.: charge·voltage, in SI: MeV)
* `Qβ⊕`: Reaction energy of a β⊕ decay (dim.: charge·voltage, in SI: MeV)
* `R`: Radius of the nucleus having `A` nucleons
* `t`: Age of the decaying nuclide
* `Thl`: Half-life of radionuclide (dim.: time)
* `Z`: Number of proton
* `ZXα`: Proton number of the radionuclide `X` undergoing α decay
* `ZYα`: Proton number of the daughter nuclide `Y` from α decay
* `ZY1`: Proton number of the first nuclide `Y1` produced by a fission
* `ZY2`: Proton number of the second nuclide `Y2` produced by a fission
* `ZXβ⊖`: Proton number of the radionuclide `X` undergoing β⊖ decay
* `ZYβ⊖`: Proton number of the daughter nuclide `Y` from β⊖ decay
* `ZXβ⊕`: Proton number of the radionuclide `X` undergoing β⊕ decay
* `ZYβ⊕`: Proton number of the daughter nuclide `Y` from β⊕ decay
* `Za`: Proton number of the incident nuclide or charge of the incident particle `a`
* `Zb`: Proton number of the incident nuclide or charge of the product particle `b`
* `ZX`: Proton number of the reactant nuclide `X`
* `ZY`: Proton number of the product nuclide `Y`

For all nuclear reactions, including nuclear decays, we have charge conservation `Zp = Z` and mass number conservation `Mp = M` (the same number of nucleons). This therefore requires assigning numbers `A` and `Z` to incident particles `a` and `b` whether they are for example gamma photons or neutrinos (`A = 0`, `Z = 0`), positrons (`A = 0`, `Z = +1`) or others. The reaction energy `Q` is always calculated with the mass-energy equivalence by the mass default `Δm` between the reactants and the products. For instance, spontaneous decays and fissions are always exothermic `Q > 0` while some nuclear reactions can also be endothermic `Q < 0` (like nucleosynthesis of heavy elements). The mass difference should be computed with at least 9 significant digits because reactants and products masses can be of the same order of magnitude.

#### Radioactivity

* **Example 1** For a sample of 1 g of radium, to calculate `[Thl_s;abtot;N0;A0_Bq;N;A_Bq]` (Half-life of radionuclide, Total abundance, Initial number of nuclide, Initial total activity; Final number of nuclide at time `t`; Final total activity at time `t`) from 6 known variables:
```rpl
m=1_g  MW=226_(g/mol)  λ=1.37364 03205 5⁳⁻¹¹_s^-1  abparent=1  abdaughter=1  t=400_yr
@ Expecting [ Thl=5.04606 02400 1⁳¹⁰ s abtot=1 N0=2.66466 40531⁳²¹ A0=3.66028 99840 5⁳¹⁰ Bq N=2.24047 19403 2⁳²¹ A=3.07760 25942 9⁳¹⁰ Bq ]
'ROOT(ⒺRadioactivity;[Thl;abtot;N0;A0;N;A];[1_s;1;1;1_Bq;1;1_Bq])'
```
* **Example 2** For the C14 datation (present in the atmosphere) of a 10 g sample of carbon having an activity of 30 decays/min, to calculate `[λ_s^-1;abtot;N0;A0_Bq;t_yr]` (Decay constant; Total abundance, Initial number of nuclide, Initial total activity; Final number of nuclide at time `t`; Age of the sample) from 6 known variables:
```rpl
m=10_g  MW=12.01_(g/mol)  Thl=5730_yr  abparent=0.989  abdaughter=1.3e-12  A=30_min^-1
@ Expecting [ λ=3.83332 95627⁳⁻¹² s⁻¹ abtot=1.2857⁳⁻¹² N0=6.44684 96046 1⁳¹¹ A0=2.47128 99175 6 Bq t=13 209.16426 31 yr ]
'ROOT(ⒺRadioactivity;[λ;abtot;N0;A0;t];[1_s^-1;1;1;1_Bq;1_yr])'
```

#### Radius & Binding Energy

* **Example 1** For the C12, to calculate `[A;R_m;V_m^3;EB_MeV;EBse_MeV]` (Mass number of the nuclide; Radius & Volume of the nucleus; Binding energy; Semiempirical binding energy) from 3 known variables:
```rpl
N=6  Z=6  mX=12_u
@ Expecting [ A=12 R=2.74731 41821 3⁳⁻¹⁵ m V=8.68587 53686 5⁳⁻⁴⁴ m↑3 EB=92.16169 75587 MeV EBse=89.61225 87145 MeV ]
'ROOT(ⒺRadius & Binding Energy;[A;R;V;EB;EBse];[1;1_m;1_m^3;1_MeV;1_MeV])'
```
* **Example 2** For the U238, to calculate `[A;R_m;V_m^3;EB_MeV;EBse_MeV]` (Mass number of the nuclide; Radius & Volume of the nucleus; Binding energy; Semiempirical binding energy) from 3 known variables:
```rpl
N=92  Z=146  mX=238.0507847_u
@ Expecting [ A=238 R=7.43658 53216 9⁳⁻¹⁵ m V=1.72269 86147 8⁳⁻⁴² m↑3 EB=1 759.44468 491 MeV EBse=346.41011 9506 MeV ]
'ROOT(ⒺRadius & Binding Energy;[A;R;V;EB;EBse];[1;1_m;1_m^3;1_MeV;1_MeV])'
```

#### α Decay

* **Example 1** For the α decay of U238 into Th234, to calculate `[N;Δm_u;Qα_MeV;Kα_MeV;γ;β;AYα;ZYα]` (Number of neutron of U238; Mass default; Net energy balance; Kinetic energy of the α particle, Lorentz factor; Relativistic speed ratio; Mass number & Proton number of the daughter nuclide) from 6 known variables:
```rpl
A=238  Z=92  AXα=238  ZXα=92  mX=238.0507847_u  mY=234.0436014_u
@ Expecting [ N=146 Δm=0.00458 00458 7 u Qα=4.26628 38693 5 MeV Kα=4.19573 64506 9 MeV γ=1.00112 53451 3 β=4.74014 42424 1⁳⁻² AYα=234 ZYα=90 ]
'ROOT(Ⓔα Decay;[N;Δm;Qα;Kα;γ;β;AYα;ZYα];[1;1_u;1_MeV;1_MeV;1;1;1;1])'
```
* **Example 2** For the α decay of Pu239 into U235, to calculate `[N;Δm_u;Qα_MeV;Kα_MeV;γ;β;AYα;ZYα]` (Number of neutron of Pu239; Mass default; Net energy balance; Kinetic energy of the α particle, Lorentz factor; Relativistic speed ratio; Mass number & Proton number of the daughter nuclide) from 6 known variables:
```rpl
A=239  Z=94  AXα=239  ZXα=94  mX=239.052157_u  mY=235.043924_u
@ Expecting[ [ N=145 Δm=0.0064 u Qα=5.9614 MeV Kα=5.86324 MeV γ=1.00157 β=0.05684 AYα=235 ZYα=92 ]
'ROOT(Ⓔα Decay;[N;Δm;Qα;Kα;γ;β;AYα;ZYα];[1;1_u;1_MeV;1_MeV;1;1;1;1])'
```

#### β⊖ Decay

The β⊖ Decay reaction has 3 products: the daughter nuclide, an electron & an antineutrino having a negligible mass. Due to their weak masses, the resulting kinetic energy is essentially split between the last two particles. The energy spectrum of the antineutrino being continuous and possibly very small, the energy reaction can therefore be the maximum kinetic energy `Kmax` of the emitted electron.

* **Example 1** For the β⊖ decay of Th234 into Pa234, to calculate `[N;Δm_u;Qβ⊖_MeV;Kmax_MeV;γmax;βmax;AYβ⊖;ZYβ⊖]` (Number of neutron of Th234; Mass default; Reaction energy; Maximum kinetic energy of the electron, Maximum Lorentz factor; Maximum relativistic speed ratio; Mass number & Proton number of the daughter nuclide) from 6 known variables:
```rpl
A=234  Z=90  AXβ⊖=234  ZXβ⊖=90  mX=234.0436014_u  mY=234.0433085_u
@ Expecting [ N=144 Δm=0.00029 29 u Qβ⊖=0.27283 45044 57 MeV Kmax=0.27283 45044 57 MeV γmax=1.53392 40376 3 βmax=0.75828 53739 86 AYβ⊖=234 ZYβ⊖=91 ]
'ROOT(Ⓔβ⊖ Decay;[N;Δm;Qβ⊖;Kmax;γmax;βmax;AYβ⊖;ZYβ⊖];[1;1_u;1_MeV;1_MeV;1;1;1;1])'
```
* **Example 2** For the β⊖ decay of C14 into N14, to calculate `[N;Δm_u;Qβ⊖_MeV;Kmax_MeV;γmax;βmax;AYβ⊖;ZYβ⊖]` (Number of neutron of C14; Mass default; Reaction energy; Maximum kinetic energy of the electron, Maximum Lorentz factor; Maximum relativistic speed ratio; Mass number & Proton number of the daughter nuclide) from 6 known variables:
```rpl
A=14  Z=6  AXβ⊖=14  ZXβ⊖=6  mX=14.0032419884_u  mY=14.00307400443_u
@ Expecting [ N=8 Δm=0.00016 79839 7 u Qβ⊖=0.15647 60096 MeV Kmax=0.15647 60096 MeV γmax=1.30621 60447 9 βmax=0.64335 24392 36 AYβ⊖=14 ZYβ⊖=7 ]
'ROOT(Ⓔβ⊖ Decay;[N;Δm;Qβ⊖;Kmax;γmax;βmax;AYβ⊖;ZYβ⊖];[1;1_u;1_MeV;1_MeV;1;1;1;1])'
```

#### β⊕ Decay

The β⊕ Decay reaction has 3 products: the daughter nuclide, a positron & a neutrino having a negligible mass. Due to their weak masses, the resulting kinetic energy is essentially split between the last two particles. The energy spectrum of the neutrino being continuous and possibly very small, the energy reaction can therefore be the maximum kinetic energy `Kmax` of the emitted positron.

* For the β⊕ decay of K40 (present in bananas) into Ar40, to calculate `[N;Δm_u;Qβ⊕_MeV;Kmax_MeV;γmax;βmax;AYβ⊕;ZYβ⊕]` (Number of neutron of K40; Mass default; Reaction energy; Maximum kinetic energy of the electron, Maximum Lorentz factor; Maximum relativistic speed ratio; Mass number & Proton number of the daughter nuclide) from 6 known variables:
```rpl
A=40  Z=19  AXβ⊕=40  ZXβ⊕=19  mX=39.963998166_u  mY=39.9623831237_u
@ Expecting [ N=21 Δm=5.17882 48191 5⁳⁻⁴ u Qβ⊕=0.48240 42687 62 MeV Kmax=0.48240 42687 62 MeV γmax=1.94404 20135 3 βmax=0.85755 50653 48 AYβ⊕=40 ZYβ⊕=18 ]
'ROOT(Ⓔβ⊕ Decay;[N;Δm;Qβ⊕;Kmax;γmax;βmax;AYβ⊕;ZYβ⊕];[1;1_u;1_MeV;1_MeV;1;1;1;1])'
```

#### General Nuclear Reaction

* **Example 1**  For the nuclear reaction: α + N14 → O17 + p (represented as a + X → Y + b), to calculate `[N;Δm_u;Q_MeV;ΔKtot_MeV;AY;ZY]` (Number of neutron of N14; Mass default; Reaction energy; Variation of total kinetic energy, Mass number & Proton number of the daughter nuclide) from 12 known variables (note: to balance `Z`, the α & p are replaced here by the neutral atoms He4 & H1):
```rpl
A=14  Z=7  AX=14  ZX=7  Aa=4  Ab=1  Za=2  Zb=1  mX=14.00307400443_u  mY=16.99913175650_u  ma=4.00260325413_u  mb=1.00782503223_u
@ Expecting [ N=7 Δm=-0.00127 95301 7 u Q=-1.19187 42911 2 MeV ΔKtot=-1.19187 42911 2 MeV AY=17 ZY=8 ]
'ROOT(ⒺGeneral Nuclear Reaction;[N;Δm;Q;ΔKtot;AY;ZY];[1;1_u;1_MeV;1_MeV;1;1])'
```
* **Example 2**  For the nuclear reaction: α + Al27 → P30 + n (represented as a + X → Y + b), to calculate `[N;Δm_u;Q_MeV;ΔKtot_MeV;AY;ZY]` (Number of neutron of Al27; Mass default; Reaction energy; Variation of total kinetic energy, Mass number & Proton number of the daughter nuclide) from 12 known variables (note: to balance `Z`, α is replaced by the neutral atom He4):
```rpl
A=27  Z=13  AX=27  ZX=13  Aa=4  Ab=1  Za=2  Zb=0  mX=14.00307400443_u  mY=16.99913175650_u  ma='ⒸmHe'  mb='Ⓒmn'
@ Expecting [ N=14 Δm=-2.11941 39960 6⁳⁻³ u Q=-1.97422 07830 5 MeV ΔKtot=-1.97422 07830 5 MeV AY=30 ZY=15 ]
'ROOT(ⒺGeneral Nuclear Reaction;[N;Δm;Q;ΔKtot;AY;ZY];[1;1_u;1_MeV;1_MeV;1;1])'
```
* **Example 3**  For the fusion nuclear reaction: D2 + Li6 → He4 + He4 (represented as a + X → Y + b), to calculate `[N;Δm_u;Q_MeV;ΔKtot_MeV;AY;ZY]` (Number of neutron of Li6; Mass default; Reaction energy; Variation of total kinetic energy, Mass number & Proton number of one of the daughter nuclide) from 12 known variables :
```rpl
A=6  Z=3  AX=6  ZX=3  Aa=2  Ab=4  Za=1  Zb=2  mX=6.0151228874_u  mY=4.00260325413_u  ma=2.01410177812_u  mb='ⒸmHe'
@ Expecting [ N=3 Δm=0.02401 81572 6 u Q=22.37276 21509 MeV ΔKtot=22.37276 21509 MeV AY=4 ZY=2 ]
'ROOT(ⒺGeneral Nuclear Reaction;[N;Δm;Q;ΔKtot;AY;ZY];[1;1_u;1_MeV;1_MeV;1;1])'
```

#### Fission Reaction

* **Example 1** For the fission reaction: n + U235 → Xe140 + Sr94 + 2n (represented as n + X → Y1 + Y2 + `nn`*n where `nn` is the number of produced neutrons), to calculate `[N;Δm_u;Q_MeV;ΔKtot_MeV;AY1;ZY1]` (Number of neutron of U235; Mass default; Reaction energy; Variation of total kinetic energy; Mass number & Proton number of one of the two products of fission, Xe140) from 10 known variables:
```rpl
A=235  Z=92  AX=235  ZX=92  AY2=94  ZY2=38  mX=235.043924_u  mY1=139.9216458_u  mY2=93.915361_u  nn=2
@ Expecting [ N=143 Δm=0.19825 22839 44 u Q=184.67075 332 MeV ΔKtot=184.67075 332 MeV AY1=140 ZY1=54 ]
'ROOT(ⒺFission Reaction;[N;Δm;Q;ΔKtot;AY1;ZY1];[1;1_u;1_MeV;1_MeV;1;1])'
```
* **Example 2** For the fission reaction: n + Pu239 → Xe134 + Zr103 + 3n (represented as n + X → Y1 + Y2 + `nn`*n where `nn` is the number of produced neutrons), to calculate `[N;Δm_u;Q_MeV;ΔKtot_MeV;AY1;ZY1]` (Number of neutron of Pu239; Mass default; Reaction energy; Variation of total kinetic energy; Mass number & Proton number of one of the two products of fission, Xe134) from 10 known variables:
```rpl
A=239  Z=94  AX=239  ZX=94  AY2=103  ZY2=40  mX=239.052157_u  mY1=133.90539466_u  mY2=102.926597_u  nn=3
@ Expecting [ N=145 Δm=0.20283 55078 88 u Q=188.93999 7545 MeV ΔKtot=188.93999 7545 MeV AY1=134 ZY1=54 ]
'ROOT(ⒺFission Reaction;[N;Δm;Q;ΔKtot;AY1;ZY1];[1;1_u;1_MeV;1_MeV;1;1])'
```


## Chemistry

Solutions and their colligative properties, chemical equilibrium, kinetics
and thermochemistry, acids and bases and their titration, solubility,
electrochemistry, mixtures of gases, and the absorption of light by a
solution, at the level of a first course of general chemistry and of its
laboratory, in twelve submenus:
[Solutions](#solutions),
[Colligative Properties](#colligative properties),
[Equilibria](#equilibria),
[Kinetics](#kinetics),
[Thermochemistry](#thermochemistry),
[Acids & Bases](#acids & bases),
[Polyprotic Acids](#polyprotic acids),
[Titrations](#titrations),
[Solubility](#solubility),
[Electrochemistry](#electrochemistry),
[Gas Mixtures](#gas mixtures) and
[Spectrophotometry](#spectrophotometry).

**Units.** The concentrations are amount concentrations, in mol/l: DB48x has
no unit M, and 0.5 M is entered as `0.5_mol/l`. DB48x writes the liter l,
as the HP calculators, and the milliliter ml. The molalities are in mol/kg.
Masses and volumes can be entered in any unit, and DB48x converts.

**Temperatures.** A temperature, like the boiling point `Tb0`, can be entered
in °C or in K, and a difference of temperature, like `ΔTb`, in K: DB48x
converts each one.

**Logarithms.** A pH or a pK is the decimal logarithm of a number, with a
minus sign: the equations divide the concentrations by 1 mol/l, and the
ionization constants `Ka` and `Kb` are numbers, without unit. They are written
`[H₃O⁺] = 10^−pH` rather than `pH = −log [H₃O⁺]`: the solver then finds either
one from the other, without leaving the domain of the logarithm.

**Water.** The ion product of water is the constant ⒸpKwH2O, 13.994 at 25 °C
with a standard uncertainty of 0.03 [2]. The textbooks round it to 14, which
is within this uncertainty; but a pH computed from a pOH is then 0.006 higher
than here, and the examples give the difference.

**Sources.** The numbers of most examples come from the examples of the
textbook *Chemistry 2e* [1]. They are computed again here, and the rounded
result of the book is given with each of them.

The 178 variables in the Chemistry section are:

* `msl`: Mass of the solute (dim.: mass, in SI: g)
* `MMsl`: Molar mass of the solute (dim.: mass/amount, in SI: g/mol)
* `nsl`: Amount of solute (dim.: amount, in SI: mol)
* `Vsn`: Volume of the solution (dim.: volume, in SI: l)
* `Csl`: Amount concentration of the solute, its molarity (dim.: amount/volume,
  in SI: mol/l)
* `ρsn`: Density of the solution (dim.: mass/volume, in SI: g/ml)
* `msn`: Mass of the solution (dim.: mass, in SI: g)
* `wsl`: Mass fraction of the solute: 0.372 for 37.2 % by mass
* `Csk`, `Vsk`: Concentration and volume of the stock solution
* `Cdl`, `Vdl`: Concentration and volume of the diluted solution
* `Cm1`, `Vm1`, `Cm2`, `Vm2`: Concentrations and volumes of the two solutions
  that are mixed
* `Cmix`, `Vmix`: Concentration and volume of the mixture
* `msv`: Mass of the solvent (dim.: mass, in SI: g)
* `MMsv`: Molar mass of the solvent (dim.: mass/amount, in SI: g/mol)
* `nsv`: Amount of solvent (dim.: amount, in SI: mol)
* `bm`: Molality of the solute, its amount per mass of solvent (dim.:
  amount/mass, in SI: mol/kg)
* `xsl`: Mole fraction of the solute
* `xsv`: Mole fraction of the solvent
* `Psv0`: Vapor pressure of the pure solvent (dim.: pressure)
* `Psn`: Vapor pressure of the solvent over the solution (dim.: pressure)
* `ΔPv`: Lowering of the vapor pressure (dim.: pressure)
* `ivh`: Van ’t Hoff factor, the number of particles that a formula unit gives
  in solution: 1 for a solute that does not dissociate
* `Keb`: Ebullioscopic constant of the solvent; for water, the constant ⒸKbH2O,
  0.513 K·kg/mol (dim.: temperature·mass/amount)
* `Tb0`, `Tbs`: Boiling points of the pure solvent and of the solution (dim.:
  temperature)
* `ΔTb`: Elevation of the boiling point (dim.: temperature difference)
* `Kcr`: Cryoscopic constant of the solvent; for water, the constant ⒸKfH2O,
  1.861 K·kg/mol (dim.: temperature·mass/amount)
* `Tf0`, `Tfs`: Freezing points of the pure solvent and of the solution (dim.:
  temperature)
* `ΔTf`: Depression of the freezing point (dim.: temperature difference)
* `Posm`: Osmotic pressure (dim.: pressure)
* `Tos`: Temperature of the solution (dim.: temperature)
* `cR1`, `cR2`: Concentrations of the two reactants, at the moment considered or
  at equilibrium (dim.: amount/volume)
* `cP1`, `cP2`: Concentrations of the two products (dim.: amount/volume)
* `νR1`, `νR2`, `νP1`, `νP2`: Stoichiometric coefficients of the reactants and
  of the products: 0 for a species that is absent, whose concentration is then
  set to 1 mol/l
* `Qc`: Reaction quotient in concentrations
* `Kcq`: Equilibrium constant in concentrations, Kc
* `lQK`: Decimal logarithm of `Qc` over `Kcq`: negative, the reaction goes
  forward; positive, it goes back
* `Kp`: Equilibrium constant in partial pressures, in atm
* `Δng`: Change of the number of moles of gas, from the reactants to the
  products
* `Teq`: Temperature of the reaction (dim.: temperature)
* `Keq`: Thermodynamic equilibrium constant
* `Qr`: Thermodynamic reaction quotient
* `ΔG0`: Standard Gibbs energy of reaction (dim.: energy/amount, in SI: kJ/mol)
* `ΔGr`: Gibbs energy of reaction under the conditions given (dim.:
  energy/amount)
* `Keq1`, `Keq2`: Equilibrium constants at the temperatures `Teq1` and `Teq2`
* `Teq1`, `Teq2`: Two temperatures (dim.: temperature)
* `ΔHr`: Standard enthalpy of reaction, taken as constant between `Teq1` and
  `Teq2` (dim.: energy/amount, in SI: kJ/mol)
* `pH`: Decimal logarithm, with a minus sign, of the concentration of the
  hydronium ion over 1 mol/l
* `pOH`: The same for the hydroxide ion
* `cH3O`: Concentration of the hydronium ion H₃O⁺ (dim.: amount/volume, in SI:
  mol/l)
* `cOH`: Concentration of the hydroxide ion OH⁻ (dim.: amount/volume, in SI:
  mol/l)
* `Ca`: Concentration of a weak acid as prepared, before it ionizes
* `Ka`, `pKa`: Ionization constant of the acid, a number, and its decimal
  logarithm with a minus sign
* `Cb`: Concentration of a weak base as prepared
* `Kb`, `pKb`: Ionization constant of the base, and its decimal logarithm with a
  minus sign
* `PIon`: Percent ionization of the acid
* `Cacid`, `Cbase`: Concentrations of the acid and of its conjugate base in a
  buffer
* `nacid`, `nbase`: Amounts of the acid and of its conjugate base in a buffer
  (dim.: amount, in SI: mol)
* `cA0`, `cAt`: Concentrations of a reactant at the start and at the time `trx`
  (dim.: amount/volume)
* `trx`: Time elapsed since the start of the reaction (dim.: time)
* `thalf`: Half-life of the reactant (dim.: time)
* `kr0`, `kr1`, `kr2`: Rate constants of a reaction of order 0, in mol/(l·s), of
  order 1, in s⁻¹, and of order 2, in l/(mol·s)
* `kT1`, `kT2`: Rate constants at the temperatures `Teq1` and `Teq2`, as numbers
  in the same unit
* `Eact`: Activation energy (dim.: energy/amount, in SI: kJ/mol)
* `Afr`: Frequency factor of Arrhenius, in the unit of the rate constants
* `kEy`: Rate constant of an elementary step by the equation of Eyring (dim.:
  1/time)
* `ΔGa`: Gibbs energy of activation (dim.: energy/amount, in SI: kJ/mol)
* `v0`: Initial rate of an enzymatic reaction (dim.: amount/(volume·time))
* `Vmax`: Maximum rate, at saturating substrate (dim.: amount/(volume·time))
* `KMm`: Michaelis constant, the concentration of substrate at half the maximum
  rate (dim.: amount/volume)
* `cS`: Concentration of the substrate (dim.: amount/volume)
* `ΔH1`, `ΔH2`, `ΔH3`: Enthalpies of the reactions that are combined (dim.:
  energy/amount)
* `nh1`, `nh2`, `nh3`: Number of times each of them is taken: negative in
  reverse, 0 if unused
* `HfP1`, `HfP2`, `HfR1`, `HfR2`: Standard enthalpies of formation of the
  products and of the reactants, used with the coefficients `νP1`, `νP2`, `νR1`,
  `νR2` (dim.: energy/amount)
* `ΔHk1`, `ΔHk2`: Enthalpies of reaction at the temperatures `Teq1` and `Teq2`
  (dim.: energy/amount)
* `ΔCpr`: Molar heat capacity of the products less that of the reactants (dim.:
  energy/(amount·temperature), in SI: J/(mol·K))
* `ΔSr`: Entropy of reaction (dim.: energy/(amount·temperature), in SI:
  J/(mol·K))
* `Tsp`: Temperature at which the Gibbs energy of reaction is zero (dim.:
  temperature)
* `βbuf`: Buffer capacity (dim.: amount/volume, in SI: mol/l)
* `Cbuf`: Total concentration of the acid and of its conjugate base in a buffer
  (dim.: amount/volume)
* `Ecat0`, `Eano0`: Standard reduction potentials of the cathode and of the
  anode (dim.: voltage, in SI: V)
* `Ecl0`, `Ecl`: Potential of the cell, standard and under the conditions given
  (dim.: voltage, in SI: V)
* `nel`: Number of electrons exchanged in the reaction as written
* `Iel`: Current of the electrolysis (dim.: current, in SI: A)
* `tel`: Duration of the electrolysis (dim.: time)
* `Qel`: Charge passed (dim.: charge, in SI: C)
* `nelm`: Amount of electrons passed (dim.: amount, in SI: mol)
* `zel`: Number of electrons per ion deposited or released
* `mdep`: Mass deposited or released at the electrode (dim.: mass)
* `κel`: Conductivity of the solution (dim.: conductance/length, in SI: S/cm)
* `Λmc`, `Λm0`: Molar conductivity, at the concentration given and at infinite
  dilution (in SI: S·cm²/mol)
* `Kkr`: Coefficient of Kohlrausch’s law, for the concentration in mol/l (in SI:
  S·cm²/mol)
* `ng1`, `ng2`, `ng3`: Amounts of the gases of a mixture (dim.: amount, in SI:
  mol)
* `ngt`: Total amount of gas (dim.: amount, in SI: mol)
* `Ptot`: Total pressure of the mixture (dim.: pressure)
* `Vg`, `Tg`: Volume and temperature of the mixture
* `xg1`, `xg2`: Mole fractions of the first two gases
* `Pg1`, `Pg2`: Partial pressures of the first two gases (dim.: pressure)
* `rg1`, `rg2`: Rates of effusion of two gases, as numbers in the same unit
* `MMg1`, `MMg2`: Molar masses of the two gases (dim.: mass/amount, in SI:
  g/mol)
* `Cg`: Concentration of a dissolved gas (dim.: amount/volume)
* `Pg`: Partial pressure of the gas above the solution (dim.: pressure)
* `kHen`: Henry constant of the gas in the solvent, at one temperature (in SI:
  mol/(l·kPa))
* `Cpa`: Concentration of a polyprotic acid as prepared (dim.: amount/volume)
* `Ka1`, `Ka2`, `Ka3`: Successive ionization constants of the polyprotic acid
* `pKa1`, `pKa2`, `pKa3`: Their decimal logarithms, with a minus sign
* `fp0`, `fp1`, `fp2`, `fp3`: Fractions of the acid that have lost 0, 1, 2 or 3
  protons
* `Cta`, `Vta`: Concentration and volume of the acid that is titrated
* `Ctb`: Concentration of the strong base used as titrant
* `Vtb`: Volume of base added (dim.: volume)
* `Veq`: Volume of base at the equivalence point (dim.: volume)
* `Ksp`: Solubility product
* `νM`, `νX`: Numbers of cations and of anions of one formula unit of the salt
* `ssol`: Molar solubility of the salt (dim.: amount/volume)
* `Sg`: Solubility of the salt in grams per liter (dim.: mass/volume)
* `cM0`, `cX0`: Concentrations of the cation and of the anion already present,
  from another salt (dim.: amount/volume)
* `cMs`, `VMs`, `cXs`, `VXs`: Concentrations and volumes of the two solutions
  that are mixed, one bringing the cation, the other the anion
* `cMi`, `cXi`: Concentrations of the cation and of the anion in the mixture,
  before any precipitation (dim.: amount/volume)
* `Qsp`: Ionic product of the solution
* `SIp`: Saturation index, the decimal logarithm of `Qsp` over `Ksp`: positive,
  the salt precipitates
* `Absb`: Absorbance, the decimal logarithm of the incident intensity over the
  transmitted intensity
* `Tsm`: Transmittance, the transmitted intensity over the incident intensity:
  0.5 for 50 %
* `εm`: Molar absorption coefficient of the solute at the wavelength used (dim.:
  volume/(amount·length), in SI: l/(mol·cm))
* `lp`: Path length of the light in the cell (dim.: length, in SI: cm)

* References:
  [1] P. Flowers, K. Theopold, R. Langley and W. R. Robinson, *Chemistry 2e*,
  OpenStax, Rice University, 2019, examples 3.16, 3.19, 3.21, 3.23, 5.11, 5.13
  to 5.15, 9.14, 9.15, 9.20, 9.22, 11.1, 11.3, 11.6 to 11.13, 12.6 and 12.8
  to 12.13, 13.2 to 13.5, 14.7, 14.8, 14.12, 14.13, 14.14, 14.19 to 14.22,
  15.3 to 15.5, 15.7, 15.8, 15.13, 16.7, 16.8, 16.11 to 16.13, 17.4 and 17.6
  to 17.10, table 11.2, the titration
  table of section 14.7, the buffer of the blood in section 14.6 and the
  ionization constants of phosphoric acid in section 14.5: numbers only, under
  the license CC BY-NC-SA 4.0 ;
  [2] IAPWS R11-24, *Revised Release on the Ionization Constant of H₂O*,
  International Association for the Properties of Water and Steam, 2024 ;
  [3] R. N. Goldberg, N. Kishore and R. M. Lennen, *Thermodynamic Quantities
  for the Ionization Reactions of Buffers*, J. Phys. Chem. Ref. Data 31 (2002)
  231-370 ;
  [4] B. L. Horecker and A. Kornberg, *The extinction coefficients of the
  reduced band of pyridine nucleotides*, J. Biol. Chem. 175 (1948) 385-390.

### Solutions

The concentration of a solution, its dilution and the mixing of two solutions,
and the molality and mole fraction used for the colligative properties.

Entries: [Molar Concentration](#molar concentration),
[Mass Percent](#mass percent),
[Dilution](#dilution),
[Mixing](#mixing) and
[Molality & Mole Fraction](#molality & mole fraction).

#### Molar Concentration

The amount concentration of a solute, its molarity, from its mass and its molar
mass.

* Main results: the amount of solute `nsl` and its concentration `Csl`, from the
  mass `msl` of the solute, its molar mass `MMsl` and the volume `Vsn` of the
  solution.
* The volume is that of the solution, not that of the solvent.

* To calculate: `[nsl;Csl]` (Amount of solute; Concentration) for 25.2 g of acetic acid, of 60.05 g/mol, in 0.500 l of vinegar. The source gives 0.839 mol/l [1]:
```rpl
msl=25.2_g MMsl=60.05_(g/mol) Vsn=0.5_l
@ Expecting [ nsl=0.41965 02914 24 mol Csl=0.83930 05828 48 mol/l ]
'ROOT(ⒺMolar Concentration;[nsl;Csl];[1_mol;1_(mol/l)])'
```

* To calculate: `[nsl;msl]` (Amount and mass of solute) of sodium chloride, of 58.44 g/mol, to prepare 250 ml of a solution at 0.100 mol/l:
```rpl
Csl=0.1_(mol/l) MMsl=58.44_(g/mol) Vsn=250_ml
@ Expecting [ nsl=0.025 mol msl=1.461 g ]
'ROOT(ⒺMolar Concentration;[nsl;msl];[1_mol;1_g])'
```

#### Mass Percent

The mass of solute in a volume of solution, from its mass fraction and the
density of the solution, and the concentration that follows.

* Main results: the mass of the solution `msn`, the mass `msl`, the amount `nsl`
  and the concentration `Csl` of the solute, from the mass fraction `wsl`, the
  density `ρsn` and the volume `Vsn` of the solution, and the molar mass `MMsl`
  of the solute.
* A mass percent of 37.2 % is a mass fraction `wsl` of 0.372.

* To calculate: `[msn;msl;nsl;Csl]` (Mass of the solution; Mass, amount and concentration of the solute) in 500 ml of concentrated hydrochloric acid, of 37.2 % by mass and 1.19 g/ml; HCl is 36.46 g/mol. The source gives 221 g of HCl [1]:
```rpl
wsl=0.372 ρsn=1.19_(g/ml) Vsn=500_ml MMsl=36.46_(g/mol)
@ Expecting [ msn=595. g msl=221.34 g nsl=6.07076 24794 3 mol Csl=12.14152 49589 mol/l ]
'ROOT(ⒺMass Percent;[msn;msl;nsl;Csl];[1_g;1_g;1_mol;1_(mol/l)])'
```

* To calculate: `[msn;Vsn;nsl;Csl]` the other way: the volume of this acid that holds 100 g of HCl. The concentration does not change:
```rpl
wsl=0.372 ρsn=1.19_(g/ml) msl=100_g MMsl=36.46_(g/mol)
@ Expecting [ msn=268.81720 4301 g Vsn=225.89681 0337 ml nsl=2.74273 17608 3 mol Csl=12.14152 49589 mol/l ]
'ROOT(ⒺMass Percent;[msn;Vsn;nsl;Csl];[1_g;1_ml;1_mol;1_(mol/l)])'
```

#### Dilution

The dilution of a stock solution: the amount of solute does not change.

* Main results: one of the concentrations `Csk` and `Cdl` or of the volumes
  `Vsk` and `Vdl` of the stock and of the diluted solutions, from the other
  three.

* To calculate: `[Cdl]` (Concentration of the diluted solution) when 0.850 l of a solution at 5.00 mol/l is diluted to 1.80 l. The source gives 2.36 mol/l [1]:
```rpl
Csk=5_(mol/l) Vsk=0.85_l Vdl=1.8_l
@ Expecting [ Cdl=2.36111 11111 1 mol/l ]
'ROOT(ⒺDilution;[Cdl];[1_(mol/l)])'
```

* To calculate: `[Vsk]` (Volume of the stock solution) to take from a solution at 1.59 mol/l to prepare 5.00 l at 0.100 mol/l. The source gives 0.314 l [1]:
```rpl
Csk=1.59_(mol/l) Cdl=0.1_(mol/l) Vdl=5_l
@ Expecting [ Vsk=0.31446 54088 05 l ]
'ROOT(ⒺDilution;[Vsk];[1_l])'
```

#### Mixing

Two solutions of the same solute, mixed: the amounts of solute add up, and so do
the volumes.

* Main results: the concentration `Cmix` and the volume `Vmix` of the mixture,
  from the concentrations `Cm1`, `Cm2` and the volumes `Vm1`, `Vm2` of the two
  solutions; or the volume of one of them that gives a chosen concentration.
* The volumes of two dilute aqueous solutions add up within a few parts per
  thousand; those of water and ethanol do not.

* To calculate: `[Cmix;Vmix]` (Concentration and volume of the mixture) for 50 ml at 0.100 mol/l mixed with 150 ml at 0.300 mol/l:
```rpl
Cm1=0.1_(mol/l) Vm1=50_ml Cm2=0.3_(mol/l) Vm2=150_ml
@ Expecting [ Cmix=0.25 mol/l Vmix=200 ml ]
'ROOT(ⒺMixing;[Cmix;Vmix];[1_(mol/l);1_ml])'
```

* To calculate: `[Vm2;Vmix]` (Volume to add; Volume of the mixture) of a solution at 1.00 mol/l to add to 100 ml at 0.100 mol/l to reach 0.250 mol/l:
```rpl
Cm1=0.1_(mol/l) Vm1=100_ml Cm2=1_(mol/l) Cmix=0.25_(mol/l)
@ Expecting [ Vm2=20. ml Vmix=120. ml ]
'ROOT(ⒺMixing;[Vm2;Vmix];[1_ml;1_ml])'
```

#### Molality & Mole Fraction

The composition of a solution as the amount of solute per mass of solvent, its
molality, and as the fraction of its molecules that are solute, its mole
fraction: two measures that do not change with the temperature, used for the
colligative properties.

* Main results: the amounts of solute `nsl` and of solvent `nsv`, the molality
  `bm` and the mole fraction `xsl` of the solute, from the masses `msl`, `msv`
  and the molar masses `MMsl`, `MMsv` of the solute and of the solvent.

* To calculate: `[nsl;nsv;bm;xsl]` (Amounts of solute and solvent; Molality; Mole fraction) for an antifreeze of 2 220 g of ethylene glycol, of 62.07 g/mol, in 2 000 g of water, of 18.015 g/mol. The source gives 17.9 mol/kg and 0.244 [1]:
```rpl
msl=2220_g MMsl=62.07_(g/mol) msv=2000_g MMsv=18.015_(g/mol)
@ Expecting [ nsl=35.76607 05655 mol nsv=111.01859 5615 mol bm=17.88303 52827 mol/kg xsl=0.24366 35344 56 ]
'ROOT(ⒺMolality & Mole Fraction;[nsl;nsv;bm;xsl];[1_mol;1_mol;1_(mol/kg);0.5])'
```

* To calculate: `[nsl;msl;nsv;xsl]` (Amount and mass of solute; Amount of solvent; Mole fraction) of sucrose, of 342.30 g/mol, to dissolve in 500 g of water for a molality of 0.100 mol/kg:
```rpl
bm=0.1_(mol/kg) MMsl=342.3_(g/mol) msv=500_g MMsv=18.015_(g/mol)
@ Expecting [ nsl=0.05 mol msl=17.115 g nsv=27.75464 89037 mol xsl=1.79826 04338 3⁳⁻³ ]
'ROOT(ⒺMolality & Mole Fraction;[nsl;msl;nsv;xsl];[1_mol;1_g;1_mol;0.5])'
```

### Colligative Properties

The properties of a solution that depend on the number of dissolved particles,
not on their nature: the lowering of the vapor pressure, the elevation of the
boiling point, the depression of the freezing point and the osmotic pressure.

Entries: [Raoult’s Law](#raoult’s law),
[Boiling Point Elevation](#boiling point elevation),
[Freezing Point Depression](#freezing point depression) and
[Osmotic Pressure](#osmotic pressure).

#### Raoult’s Law

The vapor pressure of a solvent over a solution of a nonvolatile solute, lowered
in proportion to the mole fraction of the solvent.

* Main results: the amounts `nsl` and `nsv`, the mole fraction `xsv` of the
  solvent, the vapor pressure `Psn` of the solution and its lowering `ΔPv`, from
  the masses `msl`, `msv` and the molar masses `MMsl`, `MMsv` of the solute and
  of the solvent, and the vapor pressure `Psv0` of the pure solvent.
* The law holds for an ideal solution, and the solute is taken as nonvolatile.

* To calculate: `[nsl;nsv;xsv;Psn;ΔPv]` (Amounts of solute and solvent; Mole fraction of the solvent; Vapor pressure; Lowering) of a solution of 92.1 g of glycerin, of 92.094 g/mol, in 184.4 g of ethanol, of 46.069 g/mol, whose vapor pressure is 0.178 atm at 40 °C. The source gives 0.142 atm [1]:
```rpl
msl=92.1_g MMsl=92.094_(g/mol) msv=184.4_g MMsv=46.069_(g/mol) Psv0=0.178_atm
@ Expecting [ nsl=1.00006 51508 2 mol nsv=4.00269 16147 5 mol xsv=0.80009 71868 74 Psn=0.14241 72992 64 atm ΔPv=0.03558 27007 36 atm ]
'ROOT(ⒺRaoult’s Law;[nsl;nsv;xsv;Psn;ΔPv];[1_mol;1_mol;0.5;1_atm;1_atm])'
```

* To calculate: `[nsl;nsv;xsv;Psn;ΔPv]` for 20.0 g of glucose, of 180.16 g/mol, in 100.0 g of water, whose vapor pressure is 23.76 torr at 25 °C:
```rpl
msl=20_g MMsl=180.16_(g/mol) msv=100_g MMsv=18.015_(g/mol) Psv0=23.76_torr
@ Expecting [ nsl=0.11101 24333 93 mol nsv=5.55092 97807 4 mol xsv=0.98039 32238 81 Psn=23.29414 29994 torr ΔPv=0.46585 70005 93 torr ]
'ROOT(ⒺRaoult’s Law;[nsl;nsv;xsv;Psn;ΔPv];[1_mol;1_mol;0.5;1_torr;1_torr])'
```

#### Boiling Point Elevation

The boiling point of a solution of a nonvolatile solute, raised in proportion to
its molality.

* Main results: the molality `bm`, the elevation `ΔTb` and the boiling point
  `Tbs` of the solution, from the molality, or from the mass `msl` and the molar
  mass `MMsl` of the solute and the mass `msv` of the solvent, and from the
  ebullioscopic constant `Keb` and the boiling point `Tb0` of the solvent and
  the van ’t Hoff factor `ivh`.
* For water, the textbooks give 0.512 K·kg/mol for `Keb` [1], and the constant
  ⒸKbH2O 0.513.

* To calculate: `[ΔTb;Tbs]` (Elevation; Boiling point) of a solution at 0.33 mol/kg in benzene, of 2.53 K·kg/mol, which boils at 80.1 °C. The source gives 80.9 °C [1]:
```rpl
bm=0.33_(mol/kg) ivh=1 Keb=2.53_(K*kg/mol) Tb0=80.1_°C
@ Expecting [ ΔTb=0.8349 K Tbs=80.9349 °C ]
'ROOT(ⒺBoiling Point Elevation;[ΔTb;Tbs];[1_K;1_°C])'
```

* To calculate: `[nsl;bm;ΔTb;Tbs]` (Amount; Molality; Elevation; Boiling point) of a solution of 92.1 g of iodine, of 253.81 g/mol, in 800.0 g of chloroform, of 3.63 K·kg/mol, which boils at 61.26 °C. The source gives 62.91 °C [1]:
```rpl
msl=92.1_g MMsl=253.81_(g/mol) msv=800_g ivh=1 Keb=3.63_(K*kg/mol) Tb0=61.26_°C
@ Expecting [ nsl=0.36286 98632 84 mol bm=0.45358 73291 04 mol/kg ΔTb=1.64652 20046 5 K Tbs=62.90652 20046 °C ]
'ROOT(ⒺBoiling Point Elevation;[nsl;bm;ΔTb;Tbs];[1_mol;1_(mol/kg);1_K;1_°C])'
```

#### Freezing Point Depression

The freezing point of a solution, lowered in proportion to its molality;
measured, it gives the molar mass of the solute.

* Main results: the molality `bm`, the depression `ΔTf` and the freezing point
  `Tfs` of the solution, from the molality, or from the mass `msl` and the molar
  mass `MMsl` of the solute and the mass `msv` of the solvent, and from the
  cryoscopic constant `Kcr` and the freezing point `Tf0` of the solvent and the
  van ’t Hoff factor `ivh`; or the molar mass `MMsl` from a measured freezing
  point.
* For water, the textbooks give 1.86 K·kg/mol for `Kcr` [1], and the constant
  ⒸKfH2O 1.861.
* `ivh` is 1 for a solute that does not dissociate, and 2 for NaCl if it
  dissociates completely; the measured factor is lower, as ions pair.

* To calculate: `[ΔTf;Tfs]` (Depression; Freezing point) of a solution at 0.33 mol/kg in benzene, of 5.12 K·kg/mol, which freezes at 5.5 °C. The source gives 3.8 °C [1]:
```rpl
bm=0.33_(mol/kg) ivh=1 Kcr=5.12_(K*kg/mol) Tf0=5.5_°C
@ Expecting [ ΔTf=1.6896 K Tfs=3.8104 °C ]
'ROOT(ⒺFreezing Point Depression;[ΔTf;Tfs];[1_K;1_°C])'
```

* To calculate: `[ΔTf;bm;nsl;MMsl]` (Depression; Molality; Amount; Molar mass) of a solute of which 4.00 g in 55.0 g of benzene freeze at 2.32 °C. The source gives 1.1·10² g/mol [1]:
```rpl
msl=4_g msv=55_g ivh=1 Kcr=5.12_(K*kg/mol) Tf0=5.5_°C Tfs=2.32_°C
@ Expecting [ ΔTf=3.18 K bm=0.62109 375 mol/kg nsl=0.03416 01562 5 mol MMsl=117.09548 3133 g/mol ]
'ROOT(ⒺFreezing Point Depression;[ΔTf;bm;nsl;MMsl];[1_K;1_(mol/kg);1_mol;1_(g/mol)])'
```

* To calculate: `[nsl;bm;ΔTf;Tfs]` of 4.2 g of NaCl, of 58.44 g/mol, in 125 g of water, taken as fully dissociated. The source gives −2.1 °C [1]:
```rpl
msl=4.2_g MMsl=58.44_(g/mol) msv=125_g ivh=2 Kcr=1.86_(K*kg/mol) Tf0=0_°C
@ Expecting [ nsl=0.07186 85831 62 mol bm=0.57494 86652 98 mol/kg ΔTf=2.13880 90349 1 K Tfs=-2.13880 90349 1 °C ]
'ROOT(ⒺFreezing Point Depression;[nsl;bm;ΔTf;Tfs];[1_mol;1_(mol/kg);1_K;1_°C])'
```

#### Osmotic Pressure

The osmotic pressure of a solution, by the equation of van ’t Hoff; measured, it
gives the molar mass of a large molecule.

* Main results: the osmotic pressure `Posm`, from the concentration `Csl` of the
  solute, or from its mass `msl`, its molar mass `MMsl` and the volume `Vsn` of
  the solution, and from the temperature `Tos` and the van ’t Hoff factor `ivh`;
  or the molar mass from a measured pressure.
* The gas constant is ⒸR.

* To calculate: `[Posm]` (Osmotic pressure) of a solution of glucose at 0.30 mol/l, at 37 °C. The source gives 7.6 atm [1]:
```rpl
Csl=0.3_(mol/l) ivh=1 Tos=37_°C
@ Expecting [ Posm=7.63502 7627 atm ]
'ROOT(ⒺOsmotic Pressure;[Posm];[1_atm])'
```

* To calculate: `[Csl;nsl;MMsl]` (Concentration; Amount; Molar mass) of hemoglobin, of which 10.0 g in 0.500 l give an osmotic pressure of 5.9 torr at 22 °C. The source gives 6.2·10⁴ g/mol [1]:
```rpl
msl=10_g Vsn=0.5_l Posm=5.9_torr ivh=1 Tos=22_°C
@ Expecting [ Csl=3.20536 91972 3⁳⁻⁴ mol/l nsl=1.60268 45986 2⁳⁻⁴ mol MMsl=62 395.30852 57 g/mol ]
'ROOT(ⒺOsmotic Pressure;[Csl;nsl;MMsl];[1_(mol/l);1_mol;1_(g/mol)])'
```

### Equilibria

Chemical equilibrium: the reaction quotient and the direction of a reaction, the
constants in concentrations and in pressures, the Gibbs energy and the
equilibrium constant, and the effect of temperature.

Entries: [Reaction Quotient](#reaction quotient),
[Kp & Kc](#kp & kc),
[Free Energy & K](#free energy & k) and
[Van ’t Hoff](#van ’t hoff).

#### Reaction Quotient

The reaction quotient of a reaction with up to two reactants and two products,
νR1 R1 + νR2 R2 ⇌ νP1 P1 + νP2 P2, and the direction in which it goes.

* Main results: the quotient `Qc` from the concentrations `cR1`, `cR2`, `cP1`,
  `cP2` and the coefficients `νR1`, `νR2`, `νP1`, `νP2`; with the equilibrium
  constant `Kcq`, the decimal logarithm `lQK` of `Qc` over `Kcq`: negative, the
  reaction goes forward; positive, it goes back; zero, it is at equilibrium.
* With the concentrations at equilibrium, `Qc` is the equilibrium constant
  itself.
* For a species that is absent, set its coefficient to 0 and its concentration
  to 1 mol/l.

* To calculate: `[Qc;lQK]` (Quotient; Logarithm of Q over K) of CO + H₂O ⇌ CO₂ + H₂, of Kc 0.64, with 0.020 mol/l of CO and of H₂O and 0.0040 mol/l of CO₂ and of H₂. The source gives 0.040: the reaction goes forward [1]:
```rpl
cR1=0.02_(mol/l) cR2=0.02_(mol/l) cP1=0.004_(mol/l) cP2=0.004_(mol/l) νR1=1 νR2=1 νP1=1 νP2=1 Kcq=0.64
@ Expecting [ Qc=0.04 lQK=-1.20411 99826 6 ]
'ROOT(ⒺReaction Quotient;[Qc;lQK];[1;0])'
```

* To calculate: `[Qc;lQK]` with 0.011 mol/l of CO, 0.0011 of H₂O, 0.037 of CO₂ and 0.046 of H₂. The source gives 1.4·10²: the reaction goes back [1]:
```rpl
cR1=0.011_(mol/l) cR2=0.0011_(mol/l) cP1=0.037_(mol/l) cP2=0.046_(mol/l) νR1=1 νR2=1 νP1=1 νP2=1 Kcq=0.64
@ Expecting [ Qc=140.66115 7025 lQK=2.34199 42114 5 ]
'ROOT(ⒺReaction Quotient;[Qc;lQK];[1;0])'
```

* To calculate: `[Qc]` (Quotient) of 2 NO₂ ⇌ N₂O₄ at equilibrium, with 0.016 mol/l of NO₂ and 0.042 of N₂O₄: its equilibrium constant. The source gives 1.6·10² [1]:
```rpl
cR1=0.016_(mol/l) νR1=2 cR2=1_(mol/l) νR2=0 cP1=0.042_(mol/l) νP1=1 cP2=1_(mol/l) νP2=0
@ Expecting [ Qc=164.0625 ]
'ROOT(ⒺReaction Quotient;[Qc];[1])'
```

#### Kp & Kc

The equilibrium constant of a reaction between gases, in partial pressures and
in concentrations.

* Main results: `Kp` from `Kcq`, or the reverse, at the temperature `Teq`, with
  the change `Δng` of the number of moles of gas.
* The pressures are in atm and the concentrations in mol/l, as in the textbooks.

* To calculate: `[Kp]` (Constant in pressures) of CS₂ + 4 H₂ ⇌ CH₄ + 2 H₂S, of Kc 0.28 at 900 °C, where two moles of gas are lost. The source gives 3.0·10⁻⁵ [1]:
```rpl
Kcq=0.28 Teq=900_°C Δng=-2
@ Expecting [ Kp=3.02145 26741⁳⁻⁵ ]
'ROOT(ⒺKp & Kc;[Kp];[1E-5])'
```

* To calculate: `[Kp]` of N₂ + 3 H₂ ⇌ 2 NH₃, of Kc 0.50 at 400 °C [1]:
```rpl
Kcq=0.5 Teq=400_°C Δng=-2
@ Expecting [ Kp=1.63874 41667⁳⁻⁴ ]
'ROOT(ⒺKp & Kc;[Kp];[1E-4])'
```

#### Free Energy & K

The equilibrium constant of a reaction from its standard Gibbs energy, and the
Gibbs energy of the reaction away from equilibrium.

* Main results: the equilibrium constant `Keq` from the standard Gibbs energy
  `ΔG0` and the temperature `Teq`, or the reverse; and the Gibbs energy `ΔGr`
  for the reaction quotient `Qr`: negative, the reaction goes forward.
* The relation is written `K = exp(−ΔG°/RT)` rather than `ΔG° = −RT ln K`, for
  the same reason as the pH.

* To calculate: `[Keq]` (Equilibrium constant) of AgCl ⇌ Ag⁺ + Cl⁻, whose standard Gibbs energy is 55.7 kJ/mol at 25 °C: the solubility product. The source gives 1.74·10⁻¹⁰ [1]:
```rpl
ΔG0=55.7_(kJ/mol) Teq=298.15_K
@ Expecting [ Keq=1.74494 67881 9⁳⁻¹⁰ ]
'ROOT(ⒺFree Energy & K;[Keq];[1E-10])'
```

* To calculate: `[Keq;ΔGr]` (Equilibrium constant; Gibbs energy) of 2 NH₃ ⇌ 3 H₂ + N₂, of 33.0 kJ/mol at 298 K, with 0.250 atm of H₂, 0.870 atm of N₂ and 12.9 atm of NH₃: Q = 0.250³·0.870/12.9². The source gives 9.68 kJ/mol [1]:
```rpl
ΔG0=33_(kJ/mol) Teq=298_K Qr=8.16883E-5
@ Expecting [ Keq=1.64338 77817 6⁳⁻⁶ ΔGr=9.67830 87317 2 kJ/mol ]
'ROOT(ⒺFree Energy & K;[Keq;ΔGr];[1E-6;1_(kJ/mol)])'
```

#### Van ’t Hoff

The change of an equilibrium constant with the temperature, by the equation of
van ’t Hoff.

* Main results: the constant `Keq2` at the temperature `Teq2`, from the constant
  `Keq1` at `Teq1` and the standard enthalpy of reaction `ΔHr`; or the enthalpy
  from two constants.
* The enthalpy of reaction is taken as constant between the two temperatures. An
  endothermic reaction, of positive `ΔHr`, goes further when it is heated.

* To calculate: `[Keq2]` (Constant at the second temperature) at 350 K of a reaction of 57.2 kJ/mol whose constant is 0.15 at 25 °C:
```rpl
Keq1=0.15 Teq1=25_°C Teq2=350_K ΔHr=57.2_(kJ/mol)
@ Expecting [ Keq2=4.57753 61732 1 ]
'ROOT(ⒺVan ’t Hoff;[Keq2];[1])'
```

* To calculate: `[ΔHr]` (Enthalpy of reaction) of a reaction whose constant goes from 0.15 at 25 °C to 4.0 at 350 K:
```rpl
Keq1=0.15 Teq1=25_°C Keq2=4 Teq2=350_K
@ Expecting [ ΔHr=54.94320 30076 kJ/mol ]
'ROOT(ⒺVan ’t Hoff;[ΔHr];[10_(kJ/mol)])'
```

### Kinetics

The rate of a reaction: the integrated rate laws of order 0, 1 and 2 and their
half-lives, the effect of temperature by Arrhenius and Eyring, and the kinetics
of an enzyme.

![Energy profile and activation energy](img/ActivationEnergy.bmp)

Entries: [First Order Reaction](#first order reaction),
[Second Order Reaction](#second order reaction),
[Zero Order Reaction](#zero order reaction),
[Arrhenius](#arrhenius),
[Eyring](#eyring) and
[Michaelis Menten](#michaelis menten).

#### First Order Reaction

A reaction of first order: the concentration of the reactant decays
exponentially, with a constant half-life.

* Main results: the concentration `cAt` at the time `trx`, from the initial
  concentration `cA0` and the rate constant `kr1`; the time to reach a
  concentration; and the half-life `thalf` from the rate constant, or the
  reverse.
* Only the ratio of the two concentrations matters: for a reactant 80 %
  decomposed, take 1 and 0.2 mol/l.

* To calculate: `[trx;thalf]` (Time; Half-life) for cyclobutane, of rate constant 9.2·10⁻³ s⁻¹ at 500 °C, to be 80.0 % decomposed. The source gives 1.7·10² s [1]:
```rpl
kr1=9.2E-3_(s^-1) cA0=1_(mol/l) cAt=0.2_(mol/l)
@ Expecting [ trx=174.93890 3525 s thalf=75.34208 48435 s ]
'ROOT(ⒺFirst Order Reaction;[trx;thalf];[100_s;100_s])'
```

* To calculate: `[kr1]` (Rate constant) of the decomposition of hydrogen peroxide at 40 °C, of half-life 2.16·10⁴ s. The source gives 3.21·10⁻⁵ s⁻¹ [1]:
```rpl
thalf=2.16E4_s
@ Expecting [ kr1=3.20901 47248 1⁳⁻⁵ s⁻¹ ]
'ROOT(ⒺFirst Order Reaction;[kr1];[1E-5_(s^-1)])'
```

#### Second Order Reaction

A reaction of second order in one reactant: the inverse of its concentration
grows linearly with time.

* Main results: the concentration `cAt` at the time `trx`, from the initial
  concentration `cA0` and the rate constant `kr2`; and the half-life `thalf`,
  which depends on the initial concentration.
* The equation is 1/[A] = 1/[A]₀ + k·t, written without inverse.

* To calculate: `[cAt;thalf]` (Concentration; Half-life) of butadiene after 10.0 min of dimerization, from 0.200 mol/l, with a rate constant of 5.76·10⁻² l/(mol·min). The source gives 0.179 mol/l and 86.8 min [1]:
```rpl
kr2=5.76E-2_(l/(mol*min)) cA0=0.2_(mol/l) trx=10_min
@ Expecting [ cAt=0.17934 00286 94 mol/l thalf=86.80555 55556 min ]
'ROOT(ⒺSecond Order Reaction;[cAt;thalf];[0.1_(mol/l);10_min])'
```

* To calculate: `[kr2]` (Rate constant) of butadiene, whose concentration falls from 1.00·10⁻² to 5.04·10⁻³ mol/l in 1600 s. The source gives 0.0614 l/(mol·s), from five points [1]:
```rpl
cA0=1E-2_(mol/l) cAt=5.04E-3_(mol/l) trx=1600_s
@ Expecting [ kr2=0.06150 79365 08 l/(mol·s) ]
'ROOT(ⒺSecond Order Reaction;[kr2];[0.01_(l/(mol*s))])'
```

#### Zero Order Reaction

A reaction of zero order, such as a decomposition on a saturated surface: the
concentration falls linearly with time.

* Main results: the concentration `cAt` at the time `trx`, from the initial
  concentration `cA0` and the rate constant `kr0`; the rate constant from two
  concentrations; and the half-life `thalf`.

* To calculate: `[kr0;thalf]` (Rate constant; Half-life) of the decomposition of ammonia on tungsten, from 0.0028 to 0.0015 mol/l in 1000 s. The source gives 1.3·10⁻⁶ mol/(l·s) [1]:
```rpl
cA0=0.0028_(mol/l) cAt=0.0015_(mol/l) trx=1000_s
@ Expecting [ kr0=0.00000 13 mol/(l·s) thalf=1 076.92307 692 s ]
'ROOT(ⒺZero Order Reaction;[kr0;thalf];[1E-6_(mol/(l*s));100_s])'
```

#### Arrhenius

The rate constant of a reaction at two temperatures, its activation energy and
its frequency factor, by the equation of Arrhenius.

![Energy profile and activation energy](img/ActivationEnergy.bmp)

* Main results: the activation energy `Eact` from the rate constants `kT1` and
  `kT2` at the temperatures `Teq1` and `Teq2`, or a rate constant at another
  temperature; and the frequency factor `Afr`.
* The rate constants and the frequency factor are numbers, all in the same unit,
  whatever the order of the reaction.

* To calculate: `[Eact;Afr]` (Activation energy; Frequency factor) of the decomposition of HI, whose rate constant is 3.52·10⁻⁷ l/(mol·s) at 555 K and 3.95·10⁻² at 781 K. The source gives 1.8·10⁵ J/mol [1]:
```rpl
kT1=3.52E-7 Teq1=555_K kT2=3.95E-2 Teq2=781_K
@ Expecting [ Eact=185.43064 5792 kJ/mol Afr=9.96046 10165 6⁳¹⁰ ]
'ROOT(ⒺArrhenius;[Eact;Afr];[100_(kJ/mol);1E10])'
```

* To calculate: `[Eact]` (Activation energy) of the decomposition of N₂O₅, of rate constants 1.66 at 650 K and 7.39 at 700 K. The source gives 1.1·10⁵ J/mol [1]:
```rpl
kT1=1.66 Teq1=650_K kT2=7.39 Teq2=700_K
@ Expecting [ Eact=112.98624 86 kJ/mol ]
'ROOT(ⒺArrhenius;[Eact];[100_(kJ/mol)])'
```

* To calculate: `[kT2]` (Rate constant) at 35 °C of a reaction of 50 kJ/mol whose rate constant is 1 at 25 °C: the rule of the doubling every 10 °C:
```rpl
kT1=1 Teq1=25_°C Teq2=35_°C Eact=50_(kJ/mol)
@ Expecting [ kT2=1.92426 48158 3 ]
'ROOT(ⒺArrhenius;[kT2];[2])'
```

#### Eyring

The rate constant of an elementary step from its Gibbs energy of activation, by
the equation of Eyring of transition state theory.

* Main results: the rate constant `kEy` from the Gibbs energy of activation
  `ΔGa` and the temperature `Teq`, or the reverse.
* The transmission coefficient is taken as 1. The constants of Boltzmann and
  Planck are Ⓒk and Ⓒh.

* To calculate: `[kEy]` (Rate constant) at 25 °C of a step of 80 kJ/mol:
```rpl
ΔGa=80_(kJ/mol) Teq=25_°C
@ Expecting [ kEy=0.05996 09411 24 s⁻¹ ]
'ROOT(ⒺEyring;[kEy];[1_(s^-1)])'
```

* To calculate: `[ΔGa]` (Gibbs energy of activation) of a step of 1 s⁻¹ at 37 °C:
```rpl
kEy=1_(s^-1) Teq=37_°C
@ Expecting [ ΔGa=76.06490 32691 kJ/mol ]
'ROOT(ⒺEyring;[ΔGa];[50_(kJ/mol)])'
```

#### Michaelis Menten

The initial rate of a reaction catalyzed by an enzyme, as a function of the
concentration of the substrate.

![Saturation curve of an enzyme](img/MichaelisMenten.bmp)

* Main results: the initial rate `v0` from the maximum rate `Vmax`, the
  Michaelis constant `KMm` and the concentration `cS` of the substrate; or the
  concentration that gives a chosen rate.
* At a concentration equal to `KMm`, the rate is half of `Vmax`.

* To calculate: `[v0]` (Initial rate) for a substrate at 0.50 mmol/l, with a maximum rate of 100 µmol/(l·min) and a Michaelis constant of 2.0 mmol/l:
```rpl
Vmax=100_(µmol/(l*min)) KMm=2_(mmol/l) cS=0.5_(mmol/l)
@ Expecting [ v0=20. µmol/(l·min) ]
'ROOT(ⒺMichaelis Menten;[v0];[1_(µmol/(l*min))])'
```

* To calculate: `[cS]` (Concentration of the substrate) that gives three quarters of the maximum rate:
```rpl
Vmax=100_(µmol/(l*min)) KMm=2_(mmol/l) v0=75_(µmol/(l*min))
@ Expecting [ cS=6. mmol/l ]
'ROOT(ⒺMichaelis Menten;[cS];[1_(mmol/l)])'
```

### Thermochemistry

The heat of a reaction: Hess’s law, the enthalpies of formation, the change of
an enthalpy with temperature, and the Gibbs energy that tells whether the
reaction is spontaneous.

Entries: [Hess’s Law](#hess’s law),
[Formation Enthalpies](#formation enthalpies),
[Kirchhoff’s Law](#kirchhoff’s law) and
[Gibbs Energy](#gibbs energy).

#### Hess’s Law

The enthalpy of a reaction that is the sum of up to three others, each taken a
number of times.

* Main results: the enthalpy of reaction `ΔHr` from the enthalpies `ΔH1`, `ΔH2`,
  `ΔH3` of the steps and their multipliers `nh1`, `nh2`, `nh3`: negative for a
  step taken in reverse, 0 for a step that is not used.

* To calculate: `[ΔHr]` (Enthalpy of reaction) of formation of FeCl₃, from the steps Fe + Cl₂ → FeCl₂, of −341.8 kJ, and FeCl₂ + ½ Cl₂ → FeCl₃, of −57.7 kJ. The source gives −399.5 kJ/mol [1]:
```rpl
nh1=1 ΔH1=-341.8_(kJ/mol) nh2=1 ΔH2=-57.7_(kJ/mol) nh3=0 ΔH3=0_(kJ/mol)
@ Expecting [ ΔHr=-399.5 kJ/mol ]
'ROOT(ⒺHess’s Law;[ΔHr];[1_(kJ/mol)])'
```

* To calculate: `[ΔHr]` of ClF + F₂ → ClF₃, from three reactions of −49.4, +214.0 and +236.2 kJ taken −½, +½ and −1 times. The source gives −104.5 kJ [1]:
```rpl
nh1=-0.5 ΔH1=-49.4_(kJ/mol) nh2=0.5 ΔH2=214_(kJ/mol) nh3=-1 ΔH3=236.2_(kJ/mol)
@ Expecting [ ΔHr=-104.5 kJ/mol ]
'ROOT(ⒺHess’s Law;[ΔHr];[1_(kJ/mol)])'
```

#### Formation Enthalpies

The enthalpy of a reaction from the standard enthalpies of formation of its
products and of its reactants.

* Main results: the enthalpy of reaction `ΔHr` from the enthalpies of formation
  `HfP1`, `HfP2` of the products and `HfR1`, `HfR2` of the reactants, with their
  coefficients `νP1`, `νP2`, `νR1`, `νR2`; or one enthalpy of formation from a
  measured enthalpy of reaction.
* The enthalpy of formation of an element in its standard state is 0.

* To calculate: `[ΔHr]` (Enthalpy of reaction) of the combustion of ethanol, C₂H₅OH + 3 O₂ → 2 CO₂ + 3 H₂O, with −394, −286 and −278 kJ/mol for CO₂, H₂O and ethanol. The source gives −1368 kJ/mol [1]:
```rpl
νP1=2 HfP1=-394_(kJ/mol) νP2=3 HfP2=-286_(kJ/mol) νR1=1 HfR1=-278_(kJ/mol) νR2=3 HfR2=0_(kJ/mol)
@ Expecting [ ΔHr=-1 368 kJ/mol ]
'ROOT(ⒺFormation Enthalpies;[ΔHr];[1_(kJ/mol)])'
```

* To calculate: `[HfR1]` (Enthalpy of formation) of ozone, from 3 O₂ → 2 O₃, of +286 kJ: the ozone is the product, so the reaction is entered in reverse, with −286 kJ. The source gives +143 kJ/mol [1]:
```rpl
ΔHr=-286_(kJ/mol) νP1=3 HfP1=0_(kJ/mol) νP2=0 HfP2=0_(kJ/mol) νR1=2 νR2=0 HfR2=0_(kJ/mol)
@ Expecting [ HfR1=143 kJ/mol ]
'ROOT(ⒺFormation Enthalpies;[HfR1];[1_(kJ/mol)])'
```

#### Kirchhoff’s Law

The change of an enthalpy of reaction with the temperature, from the difference
of the heat capacities of the products and of the reactants.

* Main results: the enthalpy `ΔHk2` at the temperature `Teq2`, from the enthalpy
  `ΔHk1` at `Teq1` and the difference `ΔCpr` of the molar heat capacities, taken
  as constant between the two.

* To calculate: `[ΔHk2]` (Enthalpy at the second temperature) of vaporization of water at 100 °C, from 44.01 kJ/mol at 25 °C, with heat capacities of 33.6 J/(mol·K) for the vapor and 75.3 for the liquid, a difference of −41.7. The accepted value is 40.65 kJ/mol:
```rpl
ΔHk1=44.01_(kJ/mol) Teq1=25_°C Teq2=100_°C ΔCpr=-41.7_(J/(mol*K))
@ Expecting [ ΔHk2=40.8825 kJ/mol ]
'ROOT(ⒺKirchhoff’s Law;[ΔHk2];[1_(kJ/mol)])'
```

#### Gibbs Energy

The Gibbs energy of a reaction from its enthalpy and its entropy, and the
temperature at which it changes sign.

* Main results: the Gibbs energy `ΔGr` at the temperature `Teq`, from the
  enthalpy `ΔHr` and the entropy `ΔSr` of reaction: negative, the reaction is
  spontaneous; and the temperature `Tsp` at which `ΔGr` is zero, where the
  reaction turns.
* For a change of state, `Tsp` is the temperature of the transition: the boiling
  point for a vaporization.
* The enthalpy and the entropy are taken as constant with the temperature.

* To calculate: `[ΔGr;Tsp]` (Gibbs energy; Temperature of the turn) of the vaporization of water at 298 K, of enthalpy 44.01 kJ/mol and entropy 118.8 J/(mol·K). The source gives +8.6 kJ and a boiling point of 370.5 K [1]:
```rpl
ΔHr=44.01_(kJ/mol) ΔSr=118.8_(J/(mol*K)) Teq=298_K
@ Expecting [ ΔGr=8.6076 kJ/mol Tsp=370.45454 5455 K ]
'ROOT(ⒺGibbs Energy;[ΔGr;Tsp];[1_(kJ/mol);300_K])'
```

* To calculate: `[ΔGr;Tsp]` of the decomposition of HgO, of 90.46 kJ/mol and 107.4 J/(mol·K), at 25 °C. The source gives +58.4 kJ/mol [1]:
```rpl
ΔHr=90.46_(kJ/mol) ΔSr=107.4_(J/(mol*K)) Teq=298.15_K
@ Expecting [ ΔGr=58.43869 kJ/mol Tsp=842.27188 0819 K ]
'ROOT(ⒺGibbs Energy;[ΔGr;Tsp];[1_(kJ/mol);300_K])'
```

### Acids & Bases

The acidity of aqueous solutions at 25 °C: the pH and the pOH, weak acids and
weak bases, conjugate pairs and buffers.

Entries: [pH & pOH](#ph & poh),
[Weak Acid](#weak acid),
[Weak Base](#weak base),
[Percent Ionization](#percent ionization),
[Conjugate Pair](#conjugate pair),
[Buffer](#buffer) and
[Buffer Capacity](#buffer capacity).

#### pH & pOH

The pH and the pOH of an aqueous solution, and the concentrations of the
hydronium and hydroxide ions.

* Main results: three of the values `pH`, `pOH`, `cH3O` and `cOH`, from the
  fourth.
* The pH and the pOH add up to ⒸpKwH2O, 13.994 at 25 °C, and not to the rounded
  14 of the textbooks.

* To calculate: `[pH;pOH;cOH]` (pH; pOH; Concentration of the hydroxide ion) for a concentration of hydronium ions of 4.0·10⁻⁴ mol/l. With 14, the pOH would be 10.60:
```rpl
cH3O=4.0E-4_(mol/l)
@ Expecting [ pH=3.39794 00086 7 pOH=10.59605 99913 cOH=2.53477 84643 4⁳⁻¹¹ mol/l ]
'ROOT(ⒺpH & pOH;[pH;pOH;cOH];[7;7;1_(mol/l)])'
```

* To calculate: `[cH3O;pOH;cOH]` (Concentrations of the ions; pOH) for a blood plasma of pH 7.40:
```rpl
pH=7.4
@ Expecting [ cH3O=3.98107 17055 3⁳⁻⁸ mol/l pOH=6.594 cOH=2.54683 02525 9⁳⁻⁷ mol/l ]
'ROOT(ⒺpH & pOH;[cH3O;pOH;cOH];[1_(mol/l);7;1_(mol/l)])'
```

#### Weak Acid

A weak acid HA in water, HA + H₂O ⇌ H₃O⁺ + A⁻: its ionization constant and the
pH of its solution.

* Main results: the concentration `cH3O` of the hydronium ion and the `pH`, from
  the concentration `Ca` of the acid as prepared and its ionization constant
  `Ka` or its `pKa`; or `Ka` and `pKa` from a measured pH.
* The equilibrium is solved without the approximation √(Ka·Ca) of the textbooks,
  which holds only for an acid ionized less than about 5 %.
* The ions given by the water itself are neglected, which holds while `cH3O`
  exceeds 10⁻⁶ mol/l. For a very dilute or very weak acid, the WeakAcid equation
  of the Labs section of config/equations.csv makes the complete balance.

* To calculate: `[pKa;cH3O;pH]` (pKa; Concentration of the hydronium ion; pH) of a solution of formic acid at 0.534 mol/l, of Ka 1.8·10⁻⁴. The source gives 2.01 [1]:
```rpl
Ca=0.534_(mol/l) Ka=1.8E-4
@ Expecting [ pKa=3.74472 74949 cH3O=9.71449 38676 1⁳⁻³ mol/l pH=2.01257 98215 4 ]
'ROOT(ⒺWeak Acid;[pKa;cH3O;pH];[4;0.01_(mol/l);2])'
```

* To calculate: `[pKa;cH3O;pH]` of a solution of hydrogen sulfate HSO₄⁻ at 0.50 mol/l, of Ka 1.2·10⁻². The source gives 1.14; the approximation would give 1.11 [1]:
```rpl
Ca=0.5_(mol/l) Ka=1.2E-2
@ Expecting [ pKa=1.92081 87539 5 cH3O=7.16916 98398 2⁳⁻² mol/l pH=1.14453 11309 2 ]
'ROOT(ⒺWeak Acid;[pKa;cH3O;pH];[2;0.01_(mol/l);2])'
```

#### Weak Base

A weak base B in water, B + H₂O ⇌ BH⁺ + OH⁻: its ionization constant, and the
pOH and the pH of its solution.

* Main results: the concentration `cOH` of the hydroxide ion, the `pOH` and the
  `pH`, from the concentration `Cb` of the base as prepared and its ionization
  constant `Kb` or its `pKb`.
* As for a weak acid, the equilibrium is solved exactly and the ions given by
  the water are neglected.
* The pH is ⒸpKwH2O minus the pOH: 0.006 lower than with the 14 of the
  textbooks.

* To calculate: `[pKb;cOH;pOH;pH]` (pKb; Concentration of the hydroxide ion; pOH; pH) of a solution of trimethylamine at 0.25 mol/l, of Kb 6.3·10⁻⁵. The source gives 2.40 and 11.60, with 14 [1]:
```rpl
Cb=0.25_(mol/l) Kb=6.3E-5
@ Expecting [ pKb=4.20065 94505 5 cOH=3.93725 19763 8⁳⁻³ mol/l pOH=2.40480 67903 3 pH=11.58919 32097 ]
'ROOT(ⒺWeak Base;[pKb;cOH;pOH;pH];[4;0.01_(mol/l);2;12])'
```

* To calculate: `[Kb;cOH;pOH;pH]` of ammonia at 0.10 mol/l, of pKb 4.75:
```rpl
Cb=0.1_(mol/l) pKb=4.75
@ Expecting [ Kb=1.77827 94100 4⁳⁻⁵ cOH=1.32465 96769 6⁳⁻³ mol/l pOH=2.87789 56835 4 pH=11.11610 43165 ]
'ROOT(ⒺWeak Base;[Kb;cOH;pOH;pH];[1E-5;0.01_(mol/l);2;12])'
```

#### Percent Ionization

The fraction of a weak acid that is ionized, from the pH of its solution.

* Main results: the concentration `cH3O` of the hydronium ion and the percent
  ionization `PIon`, from the `pH` and the concentration `Ca` of the acid as
  prepared; or the pH from the percent ionization.
* A weak acid ionizes more when it is more dilute.

* To calculate: `[cH3O;PIon]` (Concentration of the hydronium ion; Percent ionization) of a solution of nitrous acid at 0.125 mol/l, of pH 2.09. The source gives 6.5 % [1]:
```rpl
Ca=0.125_(mol/l) pH=2.09
@ Expecting [ cH3O=8.12830 51616 4⁳⁻³ mol/l PIon=6.50264 41293 1 ]
'ROOT(ⒺPercent Ionization;[cH3O;PIon];[0.01_(mol/l);5])'
```

* To calculate: `[cH3O;pH]` (Concentration of the hydronium ion; pH) of an acid at 0.050 mol/l that is 3.0 % ionized:
```rpl
Ca=0.05_(mol/l) PIon=3
@ Expecting [ cH3O=0.0015 mol/l pH=2.82390 87409 4 ]
'ROOT(ⒺPercent Ionization;[cH3O;pH];[0.01_(mol/l);2])'
```

#### Conjugate Pair

An acid and its conjugate base, such as HNO₂ and NO₂⁻: the product of their
ionization constants is the ion product of water.

* Main results: three of the values `Ka`, `pKa`, `Kb` and `pKb` of the pair,
  from the fourth.
* The product of `Ka` and `Kb` is 10^−13.994 = 1.014·10⁻¹⁴, not the 1.0·10⁻¹⁴ of
  the textbooks: a constant computed from the other is 1.4 % higher.

* To calculate: `[pKb;pKa;Ka]` (pKb; pKa; Ka) of nitrous acid, from the Kb of the nitrite ion, 2.17·10⁻¹¹. The source gives 4.6·10⁻⁴, with 1.0·10⁻¹⁴ [1]:
```rpl
Kb=2.17E-11
@ Expecting [ pKb=10.66354 02662 pKa=3.33045 97338 5 Ka=4.67240 26992 5⁳⁻⁴ ]
'ROOT(ⒺConjugate Pair;[pKb;pKa;Ka];[10;3;1E-3])'
```

* To calculate: `[pKb;Kb]` (pKb; Kb) of ammonia, from the pKa 9.25 of the ammonium ion:
```rpl
pKa=9.25
@ Expecting [ pKb=4.744 Kb=1.80301 77408 6⁳⁻⁵ ]
'ROOT(ⒺConjugate Pair;[pKb;Kb];[5;1E-5])'
```

#### Buffer

A buffer, a weak acid and its conjugate base in comparable amounts: the equation
of Henderson and Hasselbalch.

* Main results: the `pH` of the buffer, from the `pKa` or the `Ka` of the acid
  and the concentrations `Cacid` and `Cbase` of the acid and of its conjugate
  base, or from their amounts `nacid` and `nbase` in the volume `Vsn` of the
  buffer.
* Only the ratio of the two concentrations matters, which is that of the
  amounts.
* The equation holds while this ratio stays between 0.1 and 10.
* For acetic acid, the constant ⒸpKaAcetic gives 4.756 [3]; the textbooks take a
  Ka of 1.8·10⁻⁵, or a pKa of 4.74.

* To calculate: `[pH]` (pH) of the blood, buffered by hydrogen carbonate at 0.024 mol/l and carbonic acid at 0.0012 mol/l, with the pKa 6.4 of the source, which gives 7.7 [1]:
```rpl
pKa=6.4 Cbase=0.024_(mol/l) Cacid=0.0012_(mol/l)
@ Expecting [ pH=7.70102 99956 6 ]
'ROOT(ⒺBuffer;[pH];[7])'
```

* To calculate: `[pKa;pH]` (pKa; pH) of a buffer of acetic acid and sodium acetate, both at 0.10 mol/l, with a Ka of 1.8·10⁻⁵. The source gives 4.74 [1]:
```rpl
Ka=1.8E-5 Cbase=0.1_(mol/l) Cacid=0.1_(mol/l)
@ Expecting [ pKa=4.74472 74949 pH=4.74472 74949 ]
'ROOT(ⒺBuffer;[pKa;pH];[5;5])'
```

* To calculate: `[Cacid;Cbase;pKa;pH]` (Concentrations; pKa; pH) of 100 ml of this buffer after the addition of 1.0 ml of sodium hydroxide at 0.10 mol/l: 0.0099 mol of acid and 0.0101 mol of base in 101 ml. The source gives 4.75 [1]:
```rpl
Ka=1.8E-5 nacid=0.0099_mol nbase=0.0101_mol Vsn=101_ml
@ Expecting [ Cacid=0.09801 98019 8 mol/l Cbase=0.1 mol/l pKa=4.74472 74949 pH=4.75341 36740 8 ]
'ROOT(ⒺBuffer;[Cacid;Cbase;pKa;pH];[0.1_(mol/l);0.1_(mol/l);5;5])'
```

#### Buffer Capacity

The buffer capacity of a solution of a weak acid and its conjugate base: the
amount of strong base, per liter, that would raise its pH by one unit, taken at
the pH considered.

* Main results: the buffer capacity `βbuf` at a `pH`, from the total
  concentration `Cbuf` of the acid and of its conjugate base and the `Ka` or the
  `pKa` of the acid.
* A small addition `Δc` of strong base changes the pH by about `Δc` over `βbuf`.
  The capacity is largest at a pH equal to the pKa, where it is 0.576 times
  `Cbuf`.

* To calculate: `[pKa;βbuf]` (pKa; Buffer capacity) of the buffer of acetic acid and acetate, both at 0.10 mol/l, at its pH of 4.7447, with a Ka of 1.8·10⁻⁵. Adding 0.00099 mol/l of base, as in the third example of Buffer, then raises the pH by 0.0086:
```rpl
Cbuf=0.2_(mol/l) Ka=1.8E-5 pH=4.7447
@ Expecting [ pKa=4.74472 74949 βbuf=0.11517 07049 87 mol/l ]
'ROOT(ⒺBuffer Capacity;[pKa;βbuf];[5;0.1_(mol/l)])'
```

* To calculate: `[pKa;βbuf]` of the same buffer at pH 5.74, one unit above its pKa:
```rpl
Cbuf=0.2_(mol/l) Ka=1.8E-5 pH=5.74
@ Expecting [ pKa=4.74472 74949 βbuf=3.84035 63971 5⁳⁻² mol/l ]
'ROOT(ⒺBuffer Capacity;[pKa;βbuf];[5;0.1_(mol/l)])'
```

### Polyprotic Acids

Acids that give up two or three protons, one after the other: the pH of their
solutions and the fraction of each of their forms.

![Distribution of the forms of a triprotic acid](img/TriproticDistribution.bmp)

Entries: [Diprotic Acid](#diprotic acid) and
[Triprotic Acid](#triprotic acid).

#### Diprotic Acid

A diprotic acid H₂A, such as carbonic acid: the pH of its solution, and the
fractions of H₂A, HA⁻ and A²⁻.

* Main results: the `pH` of a solution of the acid at the concentration `Cpa`,
  from its constants `Ka1` and `Ka2` or `pKa1` and `pKa2`; and the fractions
  `fp0`, `fp1` and `fp2` of the acid that have lost 0, 1 and 2 protons, at that
  pH or at a pH given.
* The concentration of each form is its fraction times `Cpa`.
* The equation is the balance of the charges, with the ions of the water, as for
  the titrations.

* To calculate: `[pKa1;pKa2;pH;fp0;fp1;fp2]` (pKa; pH; Fractions) of carbonic acid at 0.033 mol/l, of Ka1 4.3·10⁻⁷ and Ka2 4.7·10⁻¹¹. The source gives 1.2·10⁻⁴ mol/l of H₃O⁺ and of HCO₃⁻, and 4.7·10⁻¹¹ mol/l of CO₃²⁻ [1]:
```rpl
Cpa=0.033_(mol/l) Ka1=4.3E-7 Ka2=4.7E-11
@ Expecting [ pKa1=6.36653 15444 2 pKa2=10.32790 21421 pH=3.92479 23216 8 fp0=0.99639 67594 58 fp1=3.60323 91177 8⁳⁻³ fp2=1.42424 0277⁳⁻⁹ ]
'ROOT(ⒺDiprotic Acid;[pKa1;pKa2;pH;fp0;fp1;fp2];[6;10;4;0.5;0.5;0.5])'
```

* To calculate: `[fp0;fp1;fp2]` (Fractions) of the carbonate forms at pH 8.30:
```rpl
pH=8.3 Ka1=4.3E-7 Ka2=4.7E-11
@ Expecting [ fp0=0.01141 54138 09 fp1=0.97940 00342 86 fp2=9.18455 19045 5⁳⁻³ ]
'ROOT(ⒺDiprotic Acid;[fp0;fp1;fp2];[0.5;0.5;0.5])'
```

#### Triprotic Acid

A triprotic acid H₃A, such as phosphoric acid: the pH of its solution, and the
fractions of its four forms.

![Distribution of the forms of a triprotic acid](img/TriproticDistribution.bmp)

* Main results: the `pH` of a solution of the acid at the concentration `Cpa`,
  from its constants `Ka1`, `Ka2` and `Ka3` or their pK; and the fractions `fp0`
  to `fp3` of the acid that have lost 0 to 3 protons, at that pH or at a pH
  given.
* Near pH 7, the phosphate forms H₂PO₄⁻ and HPO₄²⁻ make the buffer of the cells
  and of many biochemical media.

* To calculate: `[pKa1;pKa2;pKa3;pH;fp0;fp1]` (pKa; pH; Fractions) of phosphoric acid at 0.10 mol/l, of Ka 7.5·10⁻³, 6.2·10⁻⁸ and 4.2·10⁻¹³ [1]:
```rpl
Cpa=0.1_(mol/l) Ka1=7.5E-3 Ka2=6.2E-8 Ka3=4.2E-13
@ Expecting [ pKa1=2.12493 87366 1 pKa2=7.20760 83105 pKa3=12.37675 07096 pH=1.62175 21749 2 fp0=0.76108 31951 57 fp1=0.23891 61848 46 ]
'ROOT(ⒺTriprotic Acid;[pKa1;pKa2;pKa3;pH;fp0;fp1];[2;7;12;2;0.5;0.5])'
```

* To calculate: `[fp0;fp1;fp2;fp3]` (Fractions) of the phosphate forms at pH 7.40:
```rpl
pH=7.4 Ka1=7.5E-3 Ka2=6.2E-8 Ka3=4.2E-13
@ Expecting [ fp0=2.07558 99005⁳⁻⁶ fp1=0.39102 34581 34 fp2=0.60896 80417 1 fp3=6.42456 59570 2⁳⁻⁶ ]
'ROOT(ⒺTriprotic Acid;[fp0;fp1;fp2;fp3];[0.5;0.5;0.5;0.5])'
```

### Titrations

The pH of an acid while it is titrated by a strong base, and the volume of base
at the equivalence point.

![Titration curve of a weak acid](img/WeakAcidTitration.bmp)

Entries: [Strong Acid Titration](#strong acid titration) and
[Weak Acid Titration](#weak acid titration).

#### Strong Acid Titration

A strong acid, such as HCl, titrated by a strong base, such as NaOH.

* Main results: the equivalence volume `Veq`, and the `pH` after a volume `Vtb`
  of base, from the concentration `Cta` and the volume `Vta` of the acid and the
  concentration `Ctb` of the base; or the volume of base that gives a chosen pH.
* The equation is the balance of the charges, with the ions of the water: it
  holds before, at and after the equivalence point, which is at pH 6.997, half
  of ⒸpKwH2O. The volumes are taken to add up.

* To calculate: `[Veq;pH]` (Equivalence volume; pH) of 25.00 ml of hydrochloric acid at 0.100 mol/l, after 12.50 ml of sodium hydroxide at 0.100 mol/l. The source gives 0.0333 mol/l of hydronium ions, pH 1.477 [1]:
```rpl
Cta=0.1_(mol/l) Vta=25_ml Ctb=0.1_(mol/l) Vtb=12.5_ml
@ Expecting [ Veq=25. ml pH=1.47712 12547 2 ]
'ROOT(ⒺStrong Acid Titration;[Veq;pH];[1_ml;7])'
```

* To calculate: `[Veq;pH]` after 37.50 ml of base. The source gives 12.30 [1]:
```rpl
Cta=0.1_(mol/l) Vta=25_ml Ctb=0.1_(mol/l) Vtb=37.5_ml
@ Expecting [ Veq=25. ml pH=12.29502 99957 ]
'ROOT(ⒺStrong Acid Titration;[Veq;pH];[1_ml;7])'
```

* To calculate: `[Vtb]` (Volume of base) that brings the pH to 3.00. The table of the source gives pH 3.00 for 24.5 ml [1]:
```rpl
Cta=0.1_(mol/l) Vta=25_ml Ctb=0.1_(mol/l) pH=3
@ Expecting [ Vtb=24.50495 05 ml ]
'ROOT(ⒺStrong Acid Titration;[Vtb];[20_ml])'
```

#### Weak Acid Titration

A weak acid, such as acetic acid, titrated by a strong base.

![Titration curve of a weak acid](img/WeakAcidTitration.bmp)

* Main results: the equivalence volume `Veq`, and the `pH` after a volume `Vtb`
  of base, from the concentration `Cta` and the volume `Vta` of the acid, its
  ionization constant `Ka` or its `pKa`, and the concentration `Ctb` of the
  base.
* One equation, the balance of the charges, holds over the whole titration: at
  the start, in the buffer region, at the equivalence point and beyond. The
  textbooks treat each region with its own approximation, and agree with it to
  their rounding.
* At half the equivalence volume, the pH is close to the pKa; at the equivalence
  point it is above 7, the conjugate base being basic.

* To calculate: `[pKa;Veq;pH]` (pKa; Equivalence volume; pH) of 25.00 ml of acetic acid at 0.100 mol/l, of Ka 1.8·10⁻⁵, before any sodium hydroxide at 0.100 mol/l. The source gives 2.87 [1]:
```rpl
Cta=0.1_(mol/l) Vta=25_ml Ka=1.8E-5 Ctb=0.1_(mol/l) Vtb=0_ml
@ Expecting [ pKa=4.74472 74949 Veq=25. ml pH=2.87527 70603 ]
'ROOT(ⒺWeak Acid Titration;[pKa;Veq;pH];[5;1_ml;7])'
```

* To calculate: `[pKa;Veq;pH]` after 12.50 ml of base, half the equivalence volume. The source gives 4.74, the pKa [1]:
```rpl
Cta=0.1_(mol/l) Vta=25_ml Ka=1.8E-5 Ctb=0.1_(mol/l) Vtb=12.5_ml
@ Expecting [ pKa=4.74472 74949 Veq=25. ml pH=4.74519 60125 6 ]
'ROOT(ⒺWeak Acid Titration;[pKa;Veq;pH];[5;1_ml;7])'
```

* To calculate: `[pKa;Veq;pH]` at the equivalence point, after 25.00 ml of base. The source gives 8.72 [1]:
```rpl
Cta=0.1_(mol/l) Vta=25_ml Ka=1.8E-5 Ctb=0.1_(mol/l) Vtb=25_ml
@ Expecting [ pKa=4.74472 74949 Veq=25. ml pH=8.71890 38730 1 ]
'ROOT(ⒺWeak Acid Titration;[pKa;Veq;pH];[5;1_ml;7])'
```

### Solubility

The solubility of a sparingly soluble salt: its solubility product, the effect
of a common ion, and whether a mixture precipitates.

Entries: [Molar Solubility](#molar solubility),
[Common Ion Effect](#common ion effect) and
[Precipitation](#precipitation).

#### Molar Solubility

The molar solubility of a salt MνM XνX in pure water, from its solubility
product, or the reverse.

* Main results: the molar solubility `ssol` and the solubility `Sg` in grams per
  liter, from the solubility product `Ksp`, the numbers `νM` and `νX` of cations
  and anions of one formula unit, and the molar mass `MMsl`; or `Ksp` from a
  measured solubility.
* The ions are taken as not reacting with water and as ideal.

* To calculate: `[ssol]` (Molar solubility) of CuBr, of Ksp 6.3·10⁻⁹. The source gives 7.9·10⁻⁵ mol/l [1]:
```rpl
Ksp=6.3E-9 νM=1 νX=1
@ Expecting [ ssol=7.93725 39331 9⁳⁻⁵ mol/l ]
'ROOT(ⒺMolar Solubility;[ssol];[1E-5_(mol/l)])'
```

* To calculate: `[ssol;Sg]` (Molar and mass solubility) of Ca(OH)₂, of Ksp 1.3·10⁻⁶ and 74.09 g/mol. The source gives 6.9·10⁻³ mol/l [1]:
```rpl
Ksp=1.3E-6 νM=1 νX=2 MMsl=74.09_(g/mol)
@ Expecting [ ssol=6.87534 43353 7⁳⁻³ mol/l Sg=0.50939 42618 08 g/l ]
'ROOT(ⒺMolar Solubility;[ssol;Sg];[1E-3_(mol/l);1_(g/l)])'
```

* To calculate: `[ssol;Ksp]` (Molar solubility; Solubility product) of PbCrO₄, of 323.19 g/mol, from its solubility of 4.6·10⁻⁶ g/l. The source gives 2.0·10⁻¹⁶ [1]:
```rpl
Sg=4.6E-6_(g/l) MMsl=323.19_(g/mol) νM=1 νX=1
@ Expecting [ ssol=1.42331 13648 3⁳⁻⁸ mol/l Ksp=2.02581 52412 6⁳⁻¹⁶ ]
'ROOT(ⒺMolar Solubility;[ssol;Ksp];[1E-8_(mol/l);1E-16])'
```

#### Common Ion Effect

The molar solubility of a salt in a solution that already holds one of its ions.

* Main results: the molar solubility `ssol` from the solubility product `Ksp`,
  the numbers `νM` and `νX` of ions of one formula unit, and the concentrations
  `cM0` and `cX0` of the cation and of the anion already present; one of them is
  usually 0.

* To calculate: `[ssol]` (Molar solubility) of CdS, of Ksp 1.0·10⁻²⁸, in a solution of CdBr₂ at 0.010 mol/l. The source gives 1.0·10⁻²⁶ mol/l [1]:
```rpl
Ksp=1.0E-28 νM=1 νX=1 cM0=0.01_(mol/l) cX0=0_(mol/l)
@ Expecting [ ssol=1.⁳⁻²⁶ mol/l ]
'ROOT(ⒺCommon Ion Effect;[ssol];[1E-20_(mol/l)])'
```

* To calculate: `[ssol]` of AgCl, of Ksp 1.6·10⁻¹⁰, in a solution of NaCl at 0.10 mol/l; in pure water it would be 1.3·10⁻⁵ mol/l:
```rpl
Ksp=1.6E-10 νM=1 νX=1 cM0=0_(mol/l) cX0=0.1_(mol/l)
@ Expecting [ ssol=1.59999 99744⁳⁻⁹ mol/l ]
'ROOT(ⒺCommon Ion Effect;[ssol];[1E-8_(mol/l)])'
```

#### Precipitation

Whether a salt precipitates, from the ionic product of a solution or of a
mixture of two solutions.

* Main results: the concentrations `cMi` and `cXi` of the ions after mixing,
  from the concentrations `cMs`, `cXs` and the volumes `VMs`, `VXs` of the two
  solutions; the ionic product `Qsp`, and the saturation index `SIp`, the
  decimal logarithm of `Qsp` over `Ksp`: positive, the salt precipitates;
  negative, it does not.
* For a single solution, give `cMi` and `cXi` directly.

* To calculate: `[cMi;cXi;Qsp;SIp]` (Concentrations after mixing; Ionic product; Saturation index) of 100 ml of AgNO₃ and 100 ml of NaCl, both at 2.0·10⁻⁴ mol/l, for AgCl of Ksp 1.6·10⁻¹⁰. The source gives 1.0·10⁻⁸: AgCl precipitates [1]:
```rpl
cMs=2E-4_(mol/l) VMs=100_ml cXs=2E-4_(mol/l) VXs=100_ml νM=1 νX=1 Ksp=1.6E-10
@ Expecting [ cMi=0.0001 mol/l cXi=0.0001 mol/l Qsp=0.00000 001 SIp=1.79588 00173 4 ]
'ROOT(ⒺPrecipitation;[cMi;cXi;Qsp;SIp];[1E-4_(mol/l);1E-4_(mol/l);1E-8;1])'
```

* To calculate: `[Qsp;SIp]` (Ionic product; Saturation index) of a solution with 0.0537 mol/l of Mg²⁺ and 0.0010 mol/l of OH⁻, for Mg(OH)₂ of Ksp 8.9·10⁻¹². The source gives 5.4·10⁻⁸: Mg(OH)₂ precipitates [1]:
```rpl
cMi=0.0537_(mol/l) cXi=0.001_(mol/l) νM=1 νX=2 Ksp=8.9E-12
@ Expecting [ Qsp=0.00000 00537 SIp=3.78058 42790 5 ]
'ROOT(ⒺPrecipitation;[Qsp;SIp];[1E-8;1])'
```

### Electrochemistry

Galvanic cells and electrolysis: the potential of a cell, its Gibbs energy and
its equilibrium constant, the Nernst equation, Faraday’s laws and the
conductivity of a solution.

![Galvanic cell](img/GalvanicCell.bmp)

Entries: [Cell Potential](#cell potential),
[Nernst Equation](#nernst equation),
[Electrolysis](#electrolysis) and
[Molar Conductivity](#molar conductivity).

#### Cell Potential

The standard potential of a galvanic cell from the standard reduction potentials
of its two electrodes, with the Gibbs energy and the equilibrium constant of its
reaction.

![Galvanic cell](img/GalvanicCell.bmp)

* Main results: the standard cell potential `Ecl0` from the reduction potentials
  `Ecat0` of the cathode and `Eano0` of the anode; the standard Gibbs energy
  `ΔG0` and the equilibrium constant `Keq` of the reaction, for `nel` electrons
  exchanged, at the temperature `Teq`.
* A positive cell potential means a spontaneous reaction. The Faraday constant
  is ⒸF.

* To calculate: `[Ecl0;ΔG0;Keq]` (Cell potential; Gibbs energy; Equilibrium constant) of 2 Ag⁺ + Fe ⇌ 2 Ag + Fe²⁺ at 25 °C, with +0.7996 V for silver and −0.447 V for iron. The source gives +1.247 V, −240.6 kJ/mol and 1.3·10⁴² [1]:
```rpl
Ecat0=0.7996_V Eano0=-0.447_V nel=2 Teq=25_°C
@ Expecting [ Ecl0=1.2466 V ΔG0=-240.55723 005 kJ/mol Keq=1.39252 61505 9⁳⁴² ]
'ROOT(ⒺCell Potential;[Ecl0;ΔG0;Keq];[1_V;1_(kJ/mol);1E40])'
```

* To calculate: `[Ecl0;ΔG0]` of Cu + 2 Ag⁺ → Cu²⁺ + 2 Ag, with +0.34 V for copper. The source gives +0.46 V [1]:
```rpl
Ecat0=0.7996_V Eano0=0.34_V nel=2
@ Expecting [ Ecl0=0.4596 V ΔG0=-88.68931 72877 kJ/mol ]
'ROOT(ⒺCell Potential;[Ecl0;ΔG0];[1_V;1_(kJ/mol)])'
```

#### Nernst Equation

The potential of a cell away from the standard conditions, from the reaction
quotient.

* Main results: the cell potential `Ecl` from the standard potential `Ecl0`, the
  reaction quotient `Qr`, the number `nel` of electrons and the temperature
  `Teq`; or the quotient from a measured potential.
* The equation is E = E° − (RT/nF)·ln Q, written with the exponential, for the
  same reason as the pH.
* In a concentration cell, `Ecl0` is 0.

* To calculate: `[Ecl]` (Cell potential) of Co + Fe²⁺ → Co²⁺ + Fe at 298 K, of standard potential −0.167 V, with 1.94 mol/l of Fe²⁺ and 0.15 mol/l of Co²⁺: Q = 0.15/1.94. The source gives −0.14 V [1]:
```rpl
Ecl0=-0.167_V Qr=0.0773196 nel=2 Teq=298_K
@ Expecting [ Ecl=-0.13413 25118 46 V ]
'ROOT(ⒺNernst Equation;[Ecl];[0.1_V])'
```

* To calculate: `[Ecl]` of a zinc concentration cell, 0.10 and 0.50 mol/l, at 298 K. The source gives +0.021 V [1]:
```rpl
Ecl0=0_V Qr=0.2 nel=2 Teq=298_K
@ Expecting [ Ecl=2.06649 03655 7⁳⁻² V ]
'ROOT(ⒺNernst Equation;[Ecl];[0.1_V])'
```

#### Electrolysis

The mass of a substance deposited or released at an electrode, by Faraday’s
laws.

* Main results: the charge `Qel`, the amount of electrons `nelm` and the mass
  `mdep` deposited, from the current `Iel`, the time `tel`, the molar mass
  `MMsl` and the number `zel` of electrons per ion; or the time needed for a
  mass.

* To calculate: `[Qel;nelm;mdep]` (Charge; Amount of electrons; Mass) of silver, of 107.9 g/mol, plated in one hour by a current of 10.23 A. The source gives 0.3817 mol and 41.19 g [1]:
```rpl
Iel=10.23_A tel=1_h zel=1 MMsl=107.9_(g/mol)
@ Expecting [ Qel=36 828. C nelm=0.38169 53229 01 mol mdep=41.18492 5341 g ]
'ROOT(ⒺElectrolysis;[Qel;nelm;mdep];[1_C;1_mol;1_g])'
```

* To calculate: `[nelm;Qel;tel]` (Amount of electrons; Charge; Time) to plate 237 g of chromium, of 52.00 g/mol, from Cr³⁺ with 33.46 A. The source gives 1.32·10⁶ C and 11.0 h [1]:
```rpl
mdep=237_g zel=3 MMsl=52_(g/mol) Iel=33.46_A
@ Expecting [ nelm=13.67307 69231 mol Qel=1 319 251.36807 C tel=10.95214 32562 h ]
'ROOT(ⒺElectrolysis;[nelm;Qel;tel];[1_mol;1_C;1_h])'
```

#### Molar Conductivity

The molar conductivity of an electrolyte from the conductivity of its solution,
and Kohlrausch’s law for a strong electrolyte.

* Main results: the molar conductivity `Λmc` from the conductivity `κel` and the
  concentration `Csl`; and by Kohlrausch’s law, the limiting molar conductivity
  `Λm0` or the coefficient `Kkr`.
* Kohlrausch’s law, Λm = Λm° − K·√c, holds for a dilute strong electrolyte.

* To calculate: `[Λmc;Kkr]` (Molar conductivity; Kohlrausch coefficient) of potassium chloride at 0.0100 mol/l, of conductivity 1.413 mS/cm at 25 °C, with a limiting molar conductivity of 149.86 S·cm²/mol:
```rpl
κel=1.413_(mS/cm) Csl=0.01_(mol/l) Λm0=149.86_(S*cm^2/mol)
@ Expecting [ Λmc=141.3 S·cm↑2/mol Kkr=85.6 S·cm↑2/mol ]
'ROOT(ⒺMolar Conductivity;[Λmc;Kkr];[100_(S*cm^2/mol);100_(S*cm^2/mol)])'
```

### Gas Mixtures

Mixtures of gases: partial pressures, effusion, and the solubility of a gas in a
liquid.

Entries: [Dalton’s Law](#dalton’s law),
[Graham’s Law](#graham’s law) and
[Henry’s Law](#henry’s law).

#### Dalton’s Law

A mixture of up to three ideal gases: its total pressure, and the mole fractions
and partial pressures of the first two.

* Main results: the total amount `ngt` and the total pressure `Ptot` in the
  volume `Vg` at the temperature `Tg`; the mole fractions `xg1`, `xg2` and the
  partial pressures `Pg1`, `Pg2`, from the amounts `ng1`, `ng2` and `ng3`.
* For two gases, set `ng3` to 0. The partial pressure of the third gas is the
  rest of the total pressure.

* To calculate: `[ngt;xg1;xg2;Pg1;Pg2]` (Total amount; Mole fractions; Partial pressures) of 2.83 mol of O₂ and 8.41 mol of N₂O at 192 kPa. The source gives 0.252, 0.748, 48.4 kPa and 144 kPa [1]:
```rpl
ng1=2.83_mol ng2=8.41_mol ng3=0_mol Ptot=192_kPa
@ Expecting [ ngt=11.24 mol xg1=0.25177 93594 31 xg2=0.74822 06405 69 Pg1=48.34163 70107 kPa Pg2=143.65836 2989 kPa ]
'ROOT(ⒺDalton’s Law;[ngt;xg1;xg2;Pg1;Pg2];[1_mol;0.5;0.5;1_kPa;1_kPa])'
```

* To calculate: `[ngt;Ptot;xg1;Pg1]` for 2.50·10⁻³ mol of H₂, 1.00·10⁻³ mol of He and 3.00·10⁻⁴ mol of Ne in 10.0 l at 35 °C. The source gives 9.61·10⁻³ atm in all and 6.32·10⁻³ atm of H₂ [1]:
```rpl
ng1=2.5E-3_mol ng2=1E-3_mol ng3=3E-4_mol Vg=10_l Tg=35_°C
@ Expecting [ ngt=0.0038 mol Ptot=9.60867 13959 8⁳⁻³ atm xg1=0.65789 47368 42 Pg1=6.32149 43394 6⁳⁻³ atm ]
'ROOT(ⒺDalton’s Law;[ngt;Ptot;xg1;Pg1];[1_mol;1_atm;0.5;1_atm])'
```

#### Graham’s Law

The rates of effusion of two gases through a small hole, in the inverse ratio of
the square roots of their molar masses.

* Main results: the rate of effusion `rg2` of a gas of molar mass `MMg2` from
  the rate `rg1` of a gas of molar mass `MMg1`; or a molar mass from two rates.
* The two rates are numbers in the same unit. The times of effusion of equal
  amounts are in the inverse ratio of the rates.

* To calculate: `[rg2]` (Rate of effusion) of SO₂, of 64.06 g/mol, when N₂, of 28.01 g/mol, effuses at 79 ml/s. The source gives 52 ml/s [1]:
```rpl
rg1=79 MMg1=28.01_(g/mol) MMg2=64.06_(g/mol)
@ Expecting [ rg2=52.23843 75273 ]
'ROOT(ⒺGraham’s Law;[rg2];[10])'
```

* To calculate: `[MMg1]` (Molar mass) of a gas that effuses 1.66 times faster than CO₂, of 44.0 g/mol. The source gives 16.0 g/mol [1]:
```rpl
rg1=1.66 rg2=1 MMg2=44_(g/mol)
@ Expecting [ MMg1=15.96748 43954 g/mol ]
'ROOT(ⒺGraham’s Law;[MMg1];[10_(g/mol)])'
```

#### Henry’s Law

The solubility of a gas in a liquid, proportional to its partial pressure above
the solution.

* Main results: the concentration `Cg` of the dissolved gas from its partial
  pressure `Pg` and its Henry constant `kHen` in that solvent, at one
  temperature; or the constant from a measured solubility.

* To calculate: `[kHen]` (Henry constant) of oxygen in water at 20 °C, of solubility 1.38·10⁻³ mol/l under 101.3 kPa. The source gives 1.36·10⁻⁵ mol/(l·kPa) [1]:
```rpl
Cg=1.38E-3_(mol/l) Pg=101.3_kPa
@ Expecting [ kHen=1.36229 02270 5⁳⁻⁵ mol/(l·kPa) ]
'ROOT(ⒺHenry’s Law;[kHen];[1E-5_(mol/(l*kPa))])'
```

* To calculate: `[Cg]` (Concentration) of oxygen under its partial pressure in air, 20.7 kPa. The source gives 2.82·10⁻⁴ mol/l [1]:
```rpl
kHen=1.36229E-5_(mol/(l*kPa)) Pg=20.7_kPa
@ Expecting [ Cg=0.00028 19940 3 mol/l ]
'ROOT(ⒺHenry’s Law;[Cg];[1E-4_(mol/l)])'
```

### Spectrophotometry

The absorption of light by a solution, the basis of the spectrophotometric
assays.

![Light through a cell](img/BeerLambert.bmp)

Entry: [Beer Lambert Law](#beer lambert law).

#### Beer Lambert Law

The absorbance of a solution at one wavelength is proportional to the
concentration of the absorbing solute and to the path length of the light: the
Beer-Lambert law.

![Light through a cell](img/BeerLambert.bmp)

* Main results: the absorbance `Absb` and the transmittance `Tsm`, from the
  molar absorption coefficient `εm` of the solute, the path length `lp` and the
  concentration `Csl`; or the concentration from a measured absorbance.
* The law holds for dilute solutions, usually for absorbances below about 1.
* The coefficient `εm` depends on the wavelength. For NADH, it is 6 220
  l/(mol·cm) at 340 nm [4], the wavelength of the enzymatic assays that follow
  its appearance or its disappearance.

* To calculate: `[Absb;Tsm]` (Absorbance; Transmittance) of a solution of NADH at 50 µmol/l in a cell of 1 cm, at 340 nm:
```rpl
εm=6220_(l/(mol*cm)) lp=1_cm Csl=50_(µmol/l)
@ Expecting [ Absb=0.311 Tsm=0.48865 23593 43 ]
'ROOT(ⒺBeer Lambert Law;[Absb;Tsm];[0.5;0.5])'
```

* To calculate: `[Csl;Tsm]` (Concentration; Transmittance) of NADH in a cell of 1 cm that absorbs 0.622 at 340 nm:
```rpl
εm=6220_(l/(mol*cm)) lp=1_cm Absb=0.622
@ Expecting [ Csl=100. µmol/l Tsm=0.23878 11282 91 ]
'ROOT(ⒺBeer Lambert Law;[Csl;Tsm];[1_(µmol/l);0.5])'
```


## Finance

The `Finance` section contains equations to compute time value of money (TVM).
The variables in the Finance section include:

* `n`: The number of compounding periods. For example, a 30 years loan with
       monthly payments has 360 compounding periods.
* `I%Yr`: Interest rate per year in percent
* `PYr`: Payments per year.
* `Pmt`: The periodic payment amount.
* `PV`: The present value of a series of future cash flows,
        or the initial cash flow.
* `FV`: The future value, that is the final cash flow
        (balloon payment or remaining balance),
        or the compounded value of a series of prior cash flows.

### TVMBeg

Time value of money equation when payments are made at the beginning of the
period.

```rpl
n='9*12' I%Yr=5.75 PV=-155 Pmt=0 PYr=12
@ Expecting FV=259.74210 1025
'ROOT(ⒺTVMBeg;FV;0)'
```

### TVMEnd

Time value of money equation when payments are made at the end of the period.

```rpl
n='5*12' I%Yr=13 PV=-63000 FV=10000 PYr=12
@ Expecting Pmt=1 314.24620 468
'ROOT(ⒺTVMEnd;Pmt;0)'
```

## Rocketry

The 110 variables in the Rocketry section are:

* `α`: Divergent cone half-angle
* `Δt`: Elapsed time or Burn duration time
* `ΔV`: Velocity change (dim.: speed)
* `ΔV1`: First stage velocity change (dim.: speed)
* `ΔV2`: Second stage velocity change (dim.: speed)
* `ΔVtot`: Total velocity change (dim.: speed)
* `ε`: Expansion ratio
* `λ`: Exit-gas momentum correction factor
* `ρp`: Solid rocket propellant density (dim.: mass/volume, in SI: g/ml)
* `ρAl`: Solid rocket propellant Aluminium density (dim.: mass/volume, in SI: g/ml)
* `ρAP`: Solid rocket propellant Ammonium Perchlorate density (dim.: mass/volume, in SI: g/ml)
* `ρHTPB`: Solid rocket propellant HTPB density (dim.: mass/volume, in SI: g/ml)
* `θ`: Convergent cone half-angle
* `a`: Solid rocket propellant burn rate coefficient
* `Ab`: Area of the cylindrical burning surface (in solid rocket motor)
* `Ae`: Nozzle exit area
* `AeAt`: Ratio of nozzle exit area over sonic throat area
* `At`: Nozzle sonic throat area
* `C`: Effective exhaust gas velocity (dim.: speed)
* `C1`: Stage 1 effective exhaust gas velocity (dim.: speed)
* `C2`: Stage 2 effective exhaust gas velocity (dim.: speed)
* `D`: Solid Rocket combustion diameter
* `Dc`: Combustion chamber diameter
* `Cstar`: Characteristic exhaust velocity (dim.: speed)
* `CtnRatio`: Contraction ratio of the major cross-sectional area of the combuster divided by the throat area
* `Dt`: Throat diameter
* `Fnet`: Net engine thrust (dim.: force, in SI: N)
* `H`: Starting height of rocket engine
* `Isp`: Specific impulse (dim.: time, in SI: s)
* `Isp1`: First stage specific impulse (dim.: time, in SI: s)
* `Isp2`: Second stage specific impulse (dim.: time, in SI: s)
* `k`: Specific heat ratio
* `L`: Solid Rocket combustion length
* `Lc`: Combustion chamber length
* `Li`: Fractional axial length based on a 15-degree conical nozzle
* `Lstar`: Combustion chamber characteristic length for a given propellant
* `M`: average molecular weight of the exhaust gases
* `Md`: Spacecraft's dry mass
* `Md1`: Spacecraft's stage 1 dry mass
* `Md2`: Spacecraft's stage 2 dry mass
* `Mf`: Spacecraft's total mass
* `Mf1`: Total vehicle mass when stage 1 is burned out but not yet discarded
* `Mf2`: Total vehicle mass when stage 2 is burned out but not yet discarded
* `Mo`: Spacecraft's initial mass
* `Mo1`: Total vehicle mass when stage 1 is ignited
* `Mo2`: Total vehicle mass when stage 2 is ignited
* `Mp`: Spacecraft's propellant mass
* `Mp1`: Spacecraft's stage 1 propellant mass
* `Mp2`: Spacecraft's stage 2 propellant mass
* `Mpl`: Spacecraft's payload mass
* `MplMo`: Ratio of payload to initial masses
* `Nm`: Mach number as the ratio of the gas velocity to the local speed of sound
* `Pa`: Ambient external pressure (dim.: force/area, in SI: kPa)
* `Pc`: Combustion chamber pressure (dim.: force/area, in SI: MPa)
* `Pe`: Pressure at the nozzle exit (dim.: force/area, in SI: MPa)
* `Pt`: Gas pressure at the nozzle throat (dim.: force/area, in SI: MPa)
* `Q`: Propellant consumption mass flow rate (dim.: mass/time, in SI: kg/s)
* `Qs`: Solid rocket combustion product generation rate (dim.: mass/time, in SI: kg/s)
* `R`: Conical nozzle circular arc radius (dim.: length, in SI: m)
* `r`: Solid rocket propellant burn rate (dim.: mass/time, in SI: kg/s)
* `ts`: Propellant stay-time
* `Tc`: Combustion chamber temperature
* `Tt`: Gas temperature at the nozzle throat
* `V`: Average specific volume
* `Vc`: Combustion chamber volume
* `Ve`: Exhaust gas velocity (dim.: speed)
* `Vi`: Initial rocket velocity (dim.: speed)
* `Vf`: Final rocket velocity (dim.: speed)
* `wAl`: Solid rocket propellant Aluminium fraction by mass
* `wAP`: Solid rocket propellant Ammonium Perchlorate fraction by mass
* `wHTPB`: Solid rocket propellant HTPB fraction by mass

* `Cfx`: Thrust coefficient (dim.: dimensionless)
* `It`: Total impulse (dim.: force*time, in SI: N*s)
* `Vbo`: Burnout velocity (dim.: speed)
* `n`: Number of rocket stages ([Optimal Staging](#Optimal Staging)), or Solid propellant burn-rate pressure exponent ([Solid Rocket Burn Rate](#Solid Rocket Burn Rate))
* `MR`: Per-stage mass ratio (dim.: dimensionless)
* `Rt`: Nozzle throat radius (dim.: length)
* `Rex`: Nozzle exit radius (dim.: length)
* `Rarc`: Nozzle throat downstream circular-arc radius (dim.: length)
* `Lnz`: Bell nozzle length from throat to exit plane (dim.: length)
* `Fsl`: Sea-level thrust (dim.: force, in SI: N)
* `Fvac`: Vacuum thrust (dim.: force, in SI: N)
* `ΔF`: Thrust gain from sea level to vacuum (dim.: force, in SI: N)
* `horb`: Orbital altitude above the surface (dim.: length)
* `rorb`: Orbital radius from the body center (dim.: length)
* `Vcirc`: Circular-orbit velocity (dim.: speed)
* `Vesc`: Escape velocity (dim.: speed)
* `gsurf`: Surface gravity (dim.: length/time^2, in SI: m/s^2)
* `LNose`: Length of nose (dim.: length)
* `dN`: Diameter at base of nose (dim.: length)
* `dF`: Diameter at front of transition (dim.: length)
* `dR`: Diameter at rear of transition (dim.: length)
* `LT`: Length of transition (dim.: length)
* `XP`: Distance from tip of nose to front of transition (dim.: length)
* `CR`: Fin root chord (dim.: length)
* `CT`: Fin tip chord (dim.: length)
* `SFs`: Fin semispan (dim.: length)
* `LF`: Length of fin mid-chord line (dim.: length)
* `RB`: Radius of body at aft end (dim.: length)
* `XR`: Distance between fin root leading edge and fin tip leading edge parallel to body (dim.: length)
* `XB`: Distance from nose tip to fin root chord leading edge (dim.: length)
* `NF`: Number of fins
* `XN`: Center of pressure of the nose, from the nose tip (dim.: length)
* `CNN`: Force coefficient of the nose
* `CNT`: Force coefficient of the transition
* `XT`: Center of pressure of the transition, from the nose tip (dim.: length)
* `CNF`: Force coefficient of the fins
* `XF`: Center of pressure of the fins, from the nose tip (dim.: length)
* `CNR`: Force coefficient of the rocket
* `XCP`: Center of pressure of the rocket, from the nose tip (dim.: length)

* References: [1]: http://www.braeunig.us/space/problem.htm
& [2] http://www.braeunig.us/space/sup1.htm
The 24 simulations are inspired from the solutions of P#1 to #12 of [1] and ex. 1 to 3 of [2].

#### Thrust

These equations derive from the conservation of momentum during the propulsion phase of a rocket whose engine ejects gas at velocity `Ve`, consuming fuel at rate `Q` to produce thrust `Fnet`. After burn duration `Δt` this results in a change in velocity, `ΔV`, for the rocket.

![Thrust](img/RocketPropulsion.bmp)

* To calculate: `[Fnet_kN]` (Rocket thrust) from 7 known variables:
```rpl
Q=30_kg/s  Ve=3100_m/s  Ae=0.7_m↑2  Pe=5_kPa  Pa=0_kPa  Δt=60_s  Mo=30000_kg
@ Expecting [ Fnet=96.5 kN ]
'ROOT(ⒺThrust;[Fnet];[1_kN])'
```

#### Rocket ΔV

* To calculate: `[ΔV_m/s]` (Velocity change) from 7 known variables:
```rpl
Q=30_kg/s  Ve=3100_m/s  Ae=0.7_m↑2  Pe=5_kPa  Pa=0_kPa  Δt=60_s  Mo=30000_kg
@ Expecting [ ΔV=191.81375 1526 m/s ]
'ROOT(ⒺRocket ΔV;[ΔV];[1_m/s])'

```
#### Tsiolkovsky & Propellant Mass

* To calculate: `[Mo_kg;Mp_kg]` (Spacecraft's Initial & Propellant mass) from 3 known variables:
```rpl
Mf=75000_kg  C=3100_m/s  ΔV=700_m/s
@ Expecting [ Mo=93 999.97959 06 kg Mp=18 999.97959 06 kg ]
'ROOT(ⒺTsiolkovsky & Propellant Mass;[Mo;Mp];[1_kg;1_kg])'
```

#### Burn Duration

![Burn Duration](img/CombustionChamberNozzle.bmp)

* To calculate: `[ΔV_m/s;Δt_s]` (Velocity change; Burn duration) from 5 known variables:
```rpl
Mo=5000_kg  C=3000_m/s  Vf=12000_m/s  Vi=7790_m/s  Q=10_kg/s
@ Expecting [ ΔV=4 210 m/s Δt=377.11182 8738 s ]
'ROOT(ⒺBurn Duration;[ΔV;Δt];[1_m/s;1_s])'
```

#### Rocket Engine Exhaust Velocity

* To calculate: `[Ve_m/s]` (Exhaust velocity) from 5 known variables:
```rpl
Pc=50_atm  Pe=1_atm  Tc=3470_K  M=21.40_(g/mol)   k=1.221
@ Expecting [ Ve=2 749.35021 959 m/s ]
'ROOT(ⒺRocket Engine Exhaust Velocity;[Ve];[1_m/s])'
```

#### Rocket Engine Specific Impulse

* To calculate: `[Isp_s]` (Specific impulse) from 2 known variables:
```rpl
Fnet=1000000_N  Q=400_kg/s
@ Expecting [ Isp=254.92905 3244 s ]
'ROOT(ⒺRocket Engine Specific Impulse;[Isp];[1_s])'
```

#### Exhaust Nozzle Throat Parameters

* To calculate: `[Pt_MPa  Tt_K  At_m↑2]` (Gas Pressure & Temperature at the nozzle throat; Nozzle sonic throat area) from 5 known variables:
```rpl
Pc=5.066_MPa  Tc=3470_K  M=21.40_(g/mol)  k=1.221  Q=500_kg/s
@ Expecting [ Pt=2.83909 72868 7 MPa Tt=3 124.71859 523 K At=0.17560 93193 07 m↑2 ]
'ROOT(ⒺExhaust Nozzle Throat Parameters;[Pt;Tt;At];[1_MPa;1_K;1_m²])'
```

#### Exhaust Nozzle Characteristic Velocity

* To calculate: `[Pt_MPa;Tt_K;At_m↑2;Cstar_m/s]` (Gas Pressure & Temperature at the nozzle throat; Nozzle sonic throat area;Characteristic velocity) from 5 known variables:
```rpl
Pc=5.066_MPa  Tc=3470_K  M=21.40_(g/mol)  k=1.221  Q=500_kg/s
@ Expecting [ Pt=2.83909 72868 7 MPa Tt=3 124.71859 523 K At=0.17560 93193 07 m↑2 Cstar=1 779.27362 321 m/s ]
'ROOT(ⒺExhaust Nozzle Characteristic Velocity;[Pt;Tt;At;Cstar];[1_MPa;1_K;1_m²;1_m/s])'
```

#### Nozzle Mach number & Optimal Exit Area

* The following simulations explore the optimization of rocket engines allowing them to function in different planetary atmospheric conditions, either on Earth (`♁`), Mars (`♂`) or Venus (`♀`).

![Nozzle Mach number & Optimal Exit Area](img/RocketEgineGeometry2.bmp)

* To calculate: `[Nm_1;Ae_m²;AeAt_1;Pe_MPa]` (Nozzle Mach number; Nozzle exit area; Ratio of nozzle exit area over sonic throat area; Pressure at the nozzle exit) from 4 known variables:
```rpl
Pc=5.066_MPa At=0.1756_m↑2  k=1.221 Pa=0.0795_MPa
@ Expecting [ Nm=3.18533 80971 1 Ae=1.42446 95429 9 m↑2 AeAt=8.11201 33427 5 Pe=0.0795 MPa ]
'ROOT(ⒺNozzle Mach number & Optimal Exit Area;[Nm;Ae;AeAt;Pe];[1_1;1_m²;1_1;1_MPa])'
```

#### Optimised Third Stage Rocket Nozzle

* For a third stage rocket nozzle optimised for `H=5000_m` in Earth atmosphere (`♁`).
To calculate: `[Nm_1;Ae_m²;AeAt_1;Pa_MPa;Pe_MPa]` (Nozzle Mach number; Nozzle exit area; Ratio of nozzle exit area over sonic throat area; Ambient pressure; Pressure at the nozzle exit) from 4 known variables:
```rpl
Pc=5.066_MPa At=0.1756_m↑2  k=1.221  H=5000_m
@ Expecting [ Nm=3.39632 79963 7 Ae=1.89765 87728 9 m↑2 AeAt=10.80671 28297 Pa=0.05404 82540 61 MPa Pe=0.05404 82540 61 MPa ]
'ROOT(ⒺOptimised Third Stage Rocket Nozzle;[Nm;Ae;AeAt;Pa;Pe];[1_1;1_m²;1_1;1_MPa;1_MPa])'
```

#### Optimised First Stage Rocket Nozzle

* For a first stage rocket nozzle optimised for `H=3_m` on Earth (`♁`).
To calculate: `[Nm_1;Ae_m²;AeAt_1;Pa_MPa;Pe_MPa]` (Nozzle Mach number; Nozzle exit area; Ratio of nozzle exit area over sonic throat area; Ambient pressure; Pressure at the nozzle exit) from 4 known variables:
```rpl
Pc=5.066_MPa  At=0.1756_m↑2  k=1.221  H=3_m
@ Expecting [ Nm=3.05335 36461 Ae=1.19222 07953 2 m↑2 AeAt=6.78941 22740 3 Pa=0.10128 89657 59 MPa Pe=0.10128 89657 59 MPa ]
'ROOT(ⒺOptimised First Stage Rocket Nozzle;[Nm;Ae;AeAt;Pa;Pe];[1_1;1_m²;1_1;1_MPa;1_MPa])'
```

#### Optimised Second Stage Rocket Nozzle

* For a second stage rocket nozzle optimised for `H` unknown in Earth atmosphere (`♁`).
To calculate: `[Nm_1;Ae_m²;AeAt_1;H_m;Pe_MPa]`  (Nozzle Mach number; Nozzle exit area; Ratio of nozzle exit area over sonic throat area; Starting height of rocket engine; Pressure at the nozzle exit) from 4 known variables:
```rpl
Pc=5.066_MPa At=0.1756_m↑2  k=1.221 Pa=0.0795_MPa
@ Expecting [ Nm=3.18533 80971 1 Ae=1.42446 95429 9 m↑2 AeAt=8.11201 33427 5 H=2 000.14258 71 m Pe=0.0795 MPa ]
'ROOT(ⒺOptimised Second Stage Rocket Nozzle;[Nm;Ae;AeAt;H;Pe];[1_1;1_m²;1_1;1_m;1_MPa])'
```

#### Unrealistic Nozzle Optimised for Mars

* This simulation shows that it is unrealistic to have a first stage rocket nozzle optimised in Mars atmosphere (`♂`) during day time.
To calculate: `[Nm_1;Ae_m²;AeAt_1;Pa_MPa;Pe_MPa]` (Nozzle Mach number; Nozzle exit area; Ratio of nozzle exit area over sonic throat area; Ambient pressure; Pressure at the nozzle exit) from 4 known variables:
```rpl
Pc=5.066_MPa At=0.1756_m↑2  k=1.221 H=2_m
@ Expecting [ Nm=6.10680 95604 3 Ae=62.28237 61777 m↑2 AeAt=354.68323 5636 Pa=6.10396 15628 2⁳⁻⁴ MPa Pe=6.10396 15628 2⁳⁻⁴ MPa ]
'ROOT(ⒺUnrealistic Nozzle Optimised for Mars;[Nm;Ae;AeAt;Pa;Pe];[1_1;1_m²;1_1;1_MPa;1_MPa])'
```

#### Mars Day Time Optimized Nozzle

* At what height in Mars atmosphere (`♂`) at day time a given rocket nozzle will be optimised ?
To calculate: `[Nm_1;Ae_m²;AeAt_1;H_m;Pe_MPa]` (Nozzle Mach number; Nozzle exit area; Ratio of nozzle exit area over sonic throat area; Starting height of rocket engine; Pressure at the nozzle exit) from 4 known variables:
```rpl
Pc=5.066_MPa At=0.1756_m↑2  k=1.221 Pa=0.00061_MPa
@ Expecting [ Nm=6.10725 54433 1 Ae=62.31461 31367 m↑2 AeAt=354.86681 7407 H=9.63271 37837 7 m Pe=0.00061 MPa ]
'ROOT(ⒺMars Day Time Optimized Nozzle;[Nm;Ae;AeAt;H;Pe];[1_1;1_m²;1_1;1_m;1_MPa])'
```

#### Mars Night Time Optimized Nozzle

* At what height in Mars atmosphere (`♂`) at night time a given rocket nozzle will be optimised ?
To calculate: `[Nm_1;Ae_m²;AeAt_1;H_m;Pe_MPa]` (Nozzle Mach number; Nozzle exit area; Ratio of nozzle exit area over sonic throat area; Starting height of rocket engine; Pressure at the nozzle exit) from 4 known variables:
```rpl
Pc=5.066_MPa At=0.1756_m↑2  k=1.221 Pa=0.00061_MPa
@ Expecting [ Nm=6.10725 54433 1 Ae=62.31461 31367 m↑2 AeAt=354.86681 7407 H=8.34690 83813 4 m Pe=0.00061 MPa ]
'ROOT(ⒺMars Night Time Optimized Nozzle;[Nm;Ae;AeAt;H;Pe];[1_1;1_m²;1_1;1_m;1_MPa])'

```
#### Venus First stage Optimized Nozzle

* At what height in Venus atmosphere (`♀`) a given rocket nozzle will be optimised ?
To calculate: `[Nm_1;Ae_m²;AeAt_1;H_m;Pe_MPa]` (Nozzle Mach number; Nozzle exit area; Ratio of nozzle exit area over sonic throat area; Starting height of rocket engine; Pressure at the nozzle exit) from 4 known variables:
```rpl
Pc=25_MPa At=0.1756_m↑2  k=1.221 Pa=9.33_MPa
@ Expecting [ Nm=1.32945 59203 Ae=0.19118 07663 16 m↑2 AeAt=1.08872 87375 6 H=3.39862 99663 6 m Pe=9.33 MPa ]
'ROOT(ⒺVenus First stage Optimized Nozzle;[Nm;Ae;AeAt;H;Pe];[1_1;1_m²;1_1;1_m;1_MPa])'
```

#### Venus Second Stage Optimized Nozzle

* At what height in Venus atmosphere (`♀`) a given rocket nozzle will be optimised ?
To calculate: `[Nm_1;Ae_m²;AeAt_1;H_m;Pe_MPa]` (Nozzle Mach number; Nozzle exit area; Ratio of nozzle exit area over sonic throat area; Starting height of rocket engine; Pressure at the nozzle exit) from 4 known variables:
```rpl
Pc=10.066_MPa At=0.1756_m↑2  k=1.221 Pa=0.08_MPa  @Pa='P♀Atm(52.1_km)' Eval
@ Expecting [ Nm=3.55835 99705 9 Ae=2.36748 85818 9 m↑2 AeAt=13.48228 12181 H=52.09922 71871 km Pe=0.08 MPa ]
'ROOT(ⒺVenus Second Stage Optimized Nozzle;[Nm;Ae;AeAt;H;Pe];[1_1;1_m²;1_1;1_km;1_MPa])'
```

#### Properly Adapted Conic Nozzle

* The following three simulations explore the optimization of rocket engines in terms of their conic nozzle geometry.

![Properly Adapted Conic Nozzle](img/VariousConicNozzles.bmp)

* When the exhaust nozzle pressure `Pe` equals the ambient pressure `Pa`.
To calculate: `[Pt_MPa;Tt_K;At_m↑2;Nm;Ae_m↑2;Ve_m/s;Fnet_kN]` (Gas Pressure & Temperature at the nozzle throat; Nozzle sonic throat area; Mach number as the ratio of the gas velocity to the local speed of sound; Nozzle exhaust velocity;  Net engine thrust) from 7 known variables:
```rpl
Q=100_kg/s  k=1.2  M=24_(g/mol)  Tc=3600_K  Pc=5_MPa  Pa=0.05_MPa  Pe=0.05_MPa
@ Expecting [ Pt=2.82236 96502 7 MPa Tt=3 272.72727 273 K At=0.03443 98985 18 m↑2 Nm=3.39769 72938 Ae=0.40883 75186 38 m↑2 Ve=2 831.85728 461 m/s Fnet=283.18572 8461 kN ]
'ROOT(ⒺProperly Adapted Conic Nozzle;[Pt;Tt;At;Nm;Ae;Ve;Fnet];[1_MPa;1_K;1_m↑2;1_1;1_m↑2;1_m/s;1_kN])'
```

#### Under Extended Conic Nozzle

* The previous and the next 2 simulations prove that the highest value of thrust Fnet is found with adapted Conic Nozzle (Pa/Pe=1) as shown in the figure.

![Under-Extended Conic Nozzle](img/OptimalThrust.bmp)

* When the exhaust nozzle pressure `Pe` is greater than the ambient pressure `Pa`.
To calculate: `[Pt_MPa;Tt_K;At_m↑2;Nm;Ae_m↑2;Ve_m/s;Fnet_kN]` (Gas Pressure & Temperature at the nozzle throat; Nozzle sonic throat area; Mach number as the ratio of the gas velocity to the local speed of sound; Nozzle exhaust velocity;  Net engine thrust) from 7 known variables:
```rpl
Q=100_kg/s  k=1.2  M=24_(g/mol)  Tc=3600_K  Pc=5_MPa  Pa=0.05_MPa  Pe=0.10_MPa
@ Expecting [ Pt=2.82236 96502 7 MPa Tt=3 272.72727 273 K At=0.03443 98985 18 m↑2 Nm=3.03213 30836 Ae=0.24268 50403 71 m↑2 Ve=2 677.44630 755 m/s Fnet=279.87888 2774 kN ]
'ROOT(ⒺUnder Extended Conic Nozzle;[Pt;Tt;At;Nm;Ae;Ve;Fnet];[1_MPa;1_K;1_m↑2;1_1;1_m↑2;1_m/s;1_kN])'
```

#### Over Extended Conic Nozzle

* When the exhaust nozzle pressure `Pe` is less than the ambient pressure `Pa`.
To calculate: `[Pt_MPa;Tt_K;At_m↑2;Nm;Ae_m↑2;Ve_m/s;Fnet_kN]` (Gas Pressure & Temperature at the nozzle throat; Nozzle sonic throat area; Mach number as the ratio of the gas velocity to the local speed of sound; Nozzle exhaust velocity;  Net engine thrust) from 7 known variables:
```rpl
Q=100_kg/s  k=1.2  M=24_(g/mol)  Tc=3600_K  Pc=5_MPa  Pa=0.05_MPa  Pe=0.025_MPa
@ Expecting [ Pt=2.82236 96502 7 MPa Tt=3 272.72727 273 K At=0.03443 98985 18 m↑2 Nm=3.76599 41252 2 Ae=0.69630 57034 83 m↑2 Ve=2 962.65092 497 m/s Fnet=278.85744 991 kN ]
'ROOT(ⒺOver Extended Conic Nozzle;[Pt;Tt;At;Nm;Ae;Ve;Fnet];[1_MPa;1_K;1_m↑2;1_1;1_m↑2;1_m/s;1_kN])'
```

#### Characteristic Nozzle Geometry

![Characteristic Nozzle Geometry](img/RocketEgineGeometry.bmp)

![Characteristic Nozzle Geometry](img/ChamberLengthVSThroatDiameter.bmp)

- To calculate: `[Dt_m;Vc_cm³;Lc_cm;Dc_cm;Ac_cm²;CtnRatio]` (Throat diameter; Combustion chamber volume; Combustion chamber length; Combustion chamber diameter; Contraction ratio of the major cross-sectional area of the combuster divided by the throat area) from 3 known variables:
```rpl
At=1756_cm↑2  θ=20_°  Lstar=110_cm @For LOX/RP-1 propellant combination
@ Expecting [ Dt=47.28433 82163 cm Vc=193 160 cm↑3 Lc=65.60406 06668 cm Dc=56.69736 55569 cm Ac=2 524.73407 254 cm↑2 CtnRatio=1.43777 56677 3 ]
'ROOT(ⒺCharacteristic Nozzle Geometry;[Dt;Vc;Lc;Dc;Ac;CtnRatio];[1_cm;1_cm³;1_cm;1_cm;1_cm²;1_1])'
```

#### Solid Rocket Burn Rate

![Solid Rocket Burn Rate](img/SolidRocket1.bmp)

- For a solid rocket motor, we search the combustion product generation rate `Qs` and the propellant burn rate `r` when the chamber pressure is `Pc=5.0 MPa`.
To calculate: `[Ab_m²;r_mm/s;Qs_kg/s]` (Solid rocket: Area of the cylindrical burning surface & Propellant burn rate; Combustion product generation rate) from 6 known variables.
```rpl
a=0.1  n=0.3  Pc=5_MPa  ρp=1.7_g/ml  L=10_m  D=1_m
@ Expecting [ Ab=31.41592 65359 m↑2 r=10.22565 18256 mm/s Qs=546.12215 5111 kg/s ]
'ROOT(ⒺSolid Rocket Burn Rate;[Ab;r;Qs];[1_m²;1_mm/s;1_kg/s])'
```

#### Solid Rocket Propellant Ideal Density

* To calculate: `[ρp_g/ml]` (Solid rocket propellant ideal density) from 6 known variables.
```rpl
ρAl=2.70_g/ml  ρAP=1.95_g/ml  ρHTPB=0.93_g/ml  wAl=0.18  wAP=0.68  wHTPB=0.14
@ Expecting [ ρp=1.76702 71850 3 g/ml ]
'ROOT(ⒺSolid Rocket Propellant Ideal Density;[ρp];[1_g/ml])'
```

#### Multi Stages Rocket ΔV

* To calculate: `[C1_m/s; C2_m/s; Mo1_kg; Mf1_kg; Mo2_kg; Mf2_kg; Mo_kg; MplMo; ΔV1_m/s; ΔV2_m/s; ΔVtot_m/s]` (Stage 1 & 2 effective exhaust gas velocity; Stage 1 initial & final mass; Stage 2 initial & final mass; Total initial mass; Payload over initial mass ratio; Stage 1 & 2 velocity change; Total velocity change) from 7 known variables.
```rpl
Isp1=260_s  Isp2=320_s  Mp1=120000_kg  Md1=9000_kg  Mp2=30000_kg  Md2=3000_kg  Mpl=3000_kg
@ Expecting [ C1=2 549.729 m/s C2=3 138.128 m/s Mo1=165 000 kg Mf1=45 000 kg Mo2=36 000 kg Mf2=6 000 kg Mo=201 000 kg MplMo=1.49253 73134 3⁳⁻² ΔV1=3 312.81950 384 m/s ΔV2=5 622.77055 965 m/s ΔVtot=8 935.59006 349 m/s ]
'ROOT(ⒺMulti Stages Rocket ΔV;[C1;C2;Mo1;Mf1;Mo2;Mf2;Mo;MplMo;ΔV1;ΔV2;ΔVtot];[1_m/s;1_m/s;1_kg;1_kg;1_kg;1_kg;1_kg;1_1;1_m/s;1_m/s;1_m/s])'
```

#### Conical Nozzle Divergence Loss

A conical nozzle's exhaust momentum is reduced by its divergence half-angle `α` through the
correction factor `λ=(1+cos α)/2`; the net thrust falls by that factor. Shown for the adapted case
(`Pe=Pa`), where the pressure term vanishes.

![Conical Nozzle Divergence Loss](img/VariousConicNozzles.bmp)

* To calculate: `[λ;Fnet_kN]` (Divergence-loss factor; Net engine thrust) from 6 known variables:
```rpl
α=15_°  Q=100_kg/s  Ve=2831.85728_m/s  Pe=0.05_MPa  Pa=0.05_MPa  Ae=0.40883751863782_m↑2
@ Expecting [ λ=0.98296 29131 45 Fnet=278.36106 8156 kN ]
'ROOT(ⒺConical Nozzle Divergence Loss;[λ;Fnet];[1_1;1_kN])'
```

#### Bell Nozzle Contour

Geometry of a thrust-optimised parabolic (bell) nozzle after Rao: throat and exit areas from the
expansion ratio `ε` and throat radius `Rt`, the downstream throat arc `Rarc=0.382·Rt`, and the bell
length `Lnz` as the fraction `Li` of the reference 15° conical length. The wall angles `θn` (initial)
and `θe` (exit) are read from the Rao chart and label the figure.

![Bell Nozzle Contour](img/BellNozzle.bmp)

* To calculate: `[At_cm↑2;Ae_cm↑2;Rex_cm;Rarc_cm;Lnz_cm]` (Throat & exit areas; Exit radius; Throat arc radius; Bell length) from 3 known variables:
```rpl
ε=11.87  Rt=10.470225_cm  Li=0.8
@ Expecting [ At=344.39901 5893 cm↑2 Ae=4 088.01631 865 cm↑2 Rex=36.07292 6262 cm Rarc=3.99962 595 cm Lnz=76.44046 55367 cm ]
'ROOT(ⒺBell Nozzle Contour;[At;Ae;Rex;Rarc;Lnz];[1_cm↑2;1_cm↑2;1_cm;1_cm;1_cm])'
```

#### Combustion Chamber Stay Time

Propellant residence time `ts` in the chamber, from the ideal-gas specific volume `V` (chamber `Tc`,
`Pc`, mean molar mass `M`), the chamber volume `Vc=Lstar·At`, and the mass flow `Q`.

![Combustion Chamber Stay-Time](img/CombustionChamberNozzle.bmp)

* To calculate: `[V_m↑3/kg;Vc_m↑3;ts_ms]` (Specific volume; Chamber volume; Stay-time) from 6 known variables:
```rpl
Lstar=1.1_m  At=0.0344398985_m↑2  Q=100_kg/s  Tc=3600_K  Pc=5_MPa  M=24_(g/mol)
@ Expecting [ V=0.24943 38785 45 m↑3/kg Vc=0.03788 38883 5 m↑3 ts=1.51879 48233 4 ms ]
'ROOT(ⒺCombustion Chamber Stay Time;[V;Vc;ts];[1_m↑3/kg;1_m↑3;1_ms])'
```

#### Thrust Coefficient

The dimensionless thrust coefficient `Cfx` isolates the nozzle's contribution to thrust; it links the
throat (characteristic velocity `Cstar`) and the nozzle to specific impulse via `Isp=Cfx·Cstar/Ⓒg`,
and gives `Fnet=Cfx·Pc·At`. Shown for the adapted case — reproducing the thrust of « Properly Adapted
Conic Nozzle ».

![Thrust Coefficient](img/RocketEgineGeometry2.bmp)

* To calculate: `[Cfx;Cstar_m/s;Isp_s;Fnet_kN]` (Thrust coefficient; Characteristic velocity; Specific impulse; Thrust) from 7 known variables:
```rpl
k=1.2  Pc=5_MPa  Pe=0.05_MPa  Pa=0.05_MPa  At=0.03443989851769_m↑2  Ae=0.40883751863782_m↑2  Q=100_kg/s
@ Expecting [ Cfx=1.64452 12712 6 Cstar=1 721.99492 588 m/s Isp=288.76907 8596 s Fnet=283.18572 8461 kN ]
'ROOT(ⒺThrust Coefficient;[Cfx;Cstar;Isp;Fnet];[1_1;1_m/s;1_s;1_kN])'
```

#### Total Impulse

Total impulse delivered by a burn: `It=Isp·Ⓒg·Mp` (specific impulse × standard gravity × propellant
mass), equivalently `Fnet·Δt`; the mean thrust over the burn is `Fnet=It/Δt`.

* To calculate: `[It_N·s;Fnet_kN]` (Total impulse; Mean thrust) from 3 known variables:
```rpl
Isp=300_s  Mp=10000_kg  Δt=120_s
@ Expecting [ It=29 419 950. N·s Fnet=245.16625 kN ]
'ROOT(ⒺTotal Impulse;[It;Fnet];[1_N·s;1_kN])'
```

#### Vertical Ascent with Gravity Loss

Burnout velocity of a vertically-launched stage: the ideal Tsiolkovsky increment `C·ln(Mo/Mf)` minus
the constant-gravity loss `Ⓒg·Δt`, with effective exhaust velocity `C=Isp·Ⓒg` and burn time
`Δt=Mp/Q`.

![Vertical Ascent with Gravity Loss](img/RocketPropulsion.bmp)

* To calculate: `[C_m/s;Mf_kg;Δt_s;Vbo_m/s]` (Exhaust velocity; Final mass; Burn time; Burnout velocity) from 4 known variables:
```rpl
Isp=300_s  Mo=50000_kg  Mp=40000_kg  Q=500_kg/s
@ Expecting [ C=2 941.995 m/s Mf=10 000 kg Δt=80 s Vbo=3 950.42629 119 m/s ]
'ROOT(ⒺVertical Ascent with Gravity Loss;[C;Mf;Δt;Vbo];[1_m/s;1_kg;1_s;1_m/s])'
```

#### Optimal Staging

For a multi-stage vehicle with equal specific impulse across stages, the minimum-mass strategy is an
**equal split of ΔV** among the `n` stages; each then carries the same mass ratio `MR=exp(ΔV1/C)`,
with `ΔV1=ΔVtot/n` and `C=Isp·Ⓒg`.

* To calculate: `[C_m/s;ΔV1_m/s;MR]` (Exhaust velocity; Per-stage ΔV; Stage mass ratio) from 3 known variables:
```rpl
ΔVtot=9400_m/s  n=2  Isp=320_s
@ Expecting [ C=3 138.128 m/s ΔV1=4 700 m/s MR=4.47142 96415 3 ]
'ROOT(ⒺOptimal Staging;[C;ΔV1;MR];[1_m/s;1_m/s;1_1])'
```

#### Sea level vs Vacuum Thrust

The same fixed engine loses thrust at sea level through the ambient back-pressure term `Pa·Ae`; the
gain from sea level to vacuum is exactly `ΔF=Pa·Ae`. `Pa` may be supplied by the atmosphere function
`P♁StdAtm(0_m)`.

![Sea-level vs Vacuum Thrust](img/OptimalThrust.bmp)

* To calculate: `[Fsl_kN;Fvac_kN;ΔF_kN]` (Sea-level thrust; Vacuum thrust; Thrust gain) from 5 known variables:
```rpl
Q=100_kg/s  Ve=2831.85728_m/s  Ae=0.40883751863782_m↑2  Pe=0.05_MPa  Pa=0.101325_MPa
@ Expecting [ Fsl=262.20214 2356 kN Fvac=303.62760 3932 kN ΔF=41.42546 1576 kN ]
'ROOT(ⒺSea level vs Vacuum Thrust;[Fsl;Fvac;ΔF];[1_kN;1_kN;1_kN])'
```

#### Multi Planet Launch ΔV

The circular-orbit velocity `Vcirc` at a low orbit **is** the ideal launch ΔV to reach that orbit;
`Vesc` is the escape speed there and `gsurf` the surface gravity. The central-body constant selects
the planet — swap `ⒸGM♁/ⒸReq♁` for `♂` or `♀` to compare Earth, Mars and Venus. Bridges Rocketry with
the planetary constants and, for drag/thermal loss, the atmosphere functions `ρ♁/♂/♀StdAtm`.

![Multi-Planet Launch ΔV](img/LaunchToSpace.bmp)

* To calculate: `[rorb_km;Vcirc_m/s;Vesc_m/s;gsurf_m/s↑2]` (Orbital radius; Circular-orbit velocity; Escape velocity; Surface gravity) from 1 known variable:
```rpl
horb=200_km
@ Expecting [ rorb=6 578.1 km Vcirc=7 784.28323 254 m/s Vesc=11 008.63892 08 m/s gsurf=9.79839 81336 7 m/s↑2 ]
'ROOT(ⒺMulti Planet Launch ΔV;[rorb;Vcirc;Vesc;gsurf];[1_km;1_m/s;1_m/s;1_m/s↑2])'
```
Swap the body constant to compare: **Mars** (♂) → `[ 3 596.2 km; 3 450.99146 m/s; 4 880.43892 m/s; 3.71317 22 m/s↑2 ]` · **Venus** (♀) → `[ 6 251.8 km; 7 208.49565 m/s; 10 194.35231 m/s; 8.87003 28 m/s↑2 ]`.
#### Barrowman Method

Subsonic centre of pressure of a finned rocket, by the algebraic method James S. Barrowman published
in 1967 at NASA's Sounding Rocket Branch. Each part contributes a normal-force coefficient and its own
centre of pressure, measured from the nose tip; the rocket's `XCP` is their coefficient-weighted mean.
The nose always contributes `CNN=2`, and a transition that narrows rearward gives a **negative** `CNT`.
Shown for an ogive nose — for a conical nose replace `0.466` by `0.666` in `XN`. The vehicle is stable
when its centre of gravity lies ahead of `XCP`, conventionally by one to two body calibers `dN`.

`LF` is not independent: it is the fin mid-chord length `√(SFs↑2+(XR+CT/2-CR/2)↑2)`, here `√(245↑2+65↑2)`.

![Barrowman Method](img/BarrowmanMethod.bmp)

* To calculate: `[XN_mm;CNN;CNT;XT_mm;CNF;XF_mm;CNR;XCP_mm]` (Nose CP; Nose, transition and fin force coefficients; Transition and fin CP; Rocket force coefficient; Rocket centre of pressure) from 14 known variables:
```rpl
LNose=405_mm  dN=205_mm  dF=205_mm  dR=165_mm  LT=125_mm  XP=905_mm  CR=245_mm  CT=125_mm  SFs=245_mm  LF=253.475837112732_mm  RB=85_mm  XR=125_mm  XB=1765_mm  NF=3
@ Expecting [ XN=188.73 mm CNN=2 CNT=-0.70434 26531 83 XT=965.24774 7748 mm CNF=7.99426 99069 4 XF=1 868.61486 486 mm CNR=9.28992 72537 6 XCP=1 575.44898 065 mm ]
'ROOT(ⒺBarrowman Method;[XN;CNN;CNT;XT;CNF;XF;CNR;XCP];[1_mm;1_1;1_1;1_mm;1_1;1_mm;1_1;1_mm])'
```

## Astronautics

### Geocentric

Earth-centred orbits, in two submenus: [Stationary](#geocentric-/-stationary),
for orbits of fixed geometry, and [Trajectory](#geocentric-/-trajectory), for
transfers between circular orbits.

### Heliocentric

Sun-centred orbits, in two submenus: [Stationary](#heliocentric-/-stationary),
for stationary conditions and libration points, and
[Trajectory](#heliocentric-/-trajectory), for interplanetary transfers and
mission analysis.

### Stationary

Two submenus of Astronautics are named Stationary:
[Geocentric / Stationary](#geocentric-/-stationary), for Earth-centred orbits
of fixed geometry, and [Heliocentric / Stationary](#heliocentric-/-stationary),
for Sun-referenced stationary conditions and libration points.

### Trajectory

Two submenus of Astronautics are named Trajectory:
[Geocentric / Trajectory](#geocentric-/-trajectory), for transfers between
circular Earth orbits, and [Heliocentric / Trajectory](#heliocentric-/-trajectory),
for interplanetary transfers and mission analysis.

### Geocentric / Stationary

Earth-centered (`♁`) orbits of fixed geometry, from the two-body results (circular
velocity, Kepler's third law, angular momentum, vis-viva). Radii geocentric, referenced
to `ⒸReq♁`.

The variables of the Geocentric / Stationary section are:

* `Δa`: Semi-major-axis decay per revolution (atmospheric drag)
* `ΔP`: Orbital-period decrease per revolution (atmospheric drag)
* `Δt`: Elapsed time
* `Δv`: Velocity gain per revolution (atmospheric drag) (dim.: speed)
* `ρa`: Atmospheric density at the orbit altitude (dim.: mass/volume, in SI: kg/m^3)
* `ν`: True anomaly
* `ν0`: Initial true anomaly
* `ω`: Argument of perigee
* `Ω`: Right ascension of the ascending node (celestial)
* `a`: Semi-major axis
* `Ad`: Drag (frontal) area
* `argLat`: Argument of latitude (`ω`+`ν`)
* `Az`: Burnout azimuth
* `C`: Launch quadratic parameter (`2·ⒸGM♁/(r1·v1²)`)
* `Cd`: Drag coefficient
* `dlon`: Longitude increment from the node to burnout
* `dΩJ2`: Nodal-regression rate from J₂ (dim.: angle/time, in SI: °/d)
* `dΩM`: Nodal-regression rate from the Moon (dim.: angle/time, in SI: °/d)
* `dΩS`: Nodal-regression rate from the Sun (dim.: angle/time, in SI: °/d)
* `dωJ2`: Apsidal-precession rate from J₂ (dim.: angle/time, in SI: °/d)
* `dωM`: Apsidal-precession rate from the Moon (dim.: angle/time, in SI: °/d)
* `dωS`: Apsidal-precession rate from the Sun (dim.: angle/time, in SI: °/d)
* `Ea`: Eccentric anomaly
* `Ea0`: Initial eccentric anomaly
* `ecc`: Eccentricity (not `e`, reserved for Euler's number)
* `fpa`: Flight-path angle
* `H`: Altitude above the equatorial radius
* `H1`: Burnout altitude
* `Ha`: Altitude at apogee
* `Hp`: Altitude at perigee
* `Hs`: Atmospheric scale height
* `inc`: Inclination
* `lat`: Burnout latitude
* `Life`: Orbital lifetime
* `lon2`: Burnout longitude
* `lonAN`: Longitude of the ascending node
* `M`: Mean anomaly
* `M0`: Initial mean anomaly
* `msat`: Satellite mass
* `n`: Revolutions per day
* `P`: Orbital period
* `r`: Geocentric orbital radius (circular orbit)
* `r1`: Geocentric radius at burnout
* `Ra`: Geocentric radius at apogee
* `Rp`: Geocentric radius at perigee
* `Rsoi`: Sphere-of-influence radius
* `v`: Circular orbital velocity (dim.: speed)
* `v1`: Burnout speed (dim.: speed)
* `Va`: Velocity at apogee (dim.: speed)
* `Vc`: Reference circular velocity at perigee radius (dim.: speed)
* `Vc1`: Circular velocity at the burnout radius (dim.: speed)
* `Vesc`: Escape velocity (dim.: speed)
* `Vp`: Velocity at perigee (dim.: speed)
* `zen`: Zenith angle at burnout

* Reference: [1] http://www.braeunig.us/space/problem.htm — problems 4.1–4.7, 4.25, 4.30.

#### Circular Orbit

Circular velocity `v=√(ⒸGM♁/r)` and period `P=2π√(r³/ⒸGM♁)`, with `r=ⒸReq♁+H`.

![Conic Sections](img/ConicSections.bmp)

* To calculate: `[v_m/s;P_s]` (Circular velocity; Orbital period) from 1 known variable:
```rpl
H=200_km
@ Expecting [ v=7 784.28323 254 m/s P=5 309.59884 609 s ]
'ROOT(ⒺCircular Orbit;[v;P];[1_m/s;1_s])'
```

#### Geosynchronous Orbit

Period = sidereal day `ⒸProt♁`; Kepler's third law inverted gives radius, altitude and
speed (geostationary if inclination = 0).

* To calculate: `[r_km;H_km;v_m/s]` (Orbital radius; Altitude; Circular velocity) from 1 known variable:
```rpl
P=ⒸProt♁
@ Expecting [ r=42 164.17089 06 km H=35 786.07089 06 km v=3 074.65989 213 m/s ]
'ROOT(ⒺGeosynchronous Orbit;[r;H;v];[1_km;1_km;1_m/s])'
```

#### Elliptic Orbit Velocities

Perigee/apogee speeds from angular momentum + energy: `Vp=√(2·ⒸGM♁·Ra/(Rp·(Ra+Rp)))`,
`Va` symmetric.

![Elliptic Kinematics](img/EllipticKinematics.bmp)

* To calculate: `[Rp_km;Ra_km;Vp_m/s;Va_m/s]` (Perigee & apogee radii; Perigee & apogee velocities) from 2 known variables:
```rpl
Hp=250_km  Ha=500_km
@ Expecting [ Rp=6 628.1 km Ra=6 878.1 km Vp=7 826.30901 201 m/s Va=7 541.84422 479 m/s ]
'ROOT(ⒺElliptic Orbit Velocities;[Rp;Ra;Vp;Va];[1_km;1_km;1_m/s;1_m/s])'
```

#### Elliptic Orbit from Perigee State

From perigee state, via `Vc=√(ⒸGM♁/Rp)`: `a=ⒸGM♁/(2·Vc²−Vp²)`, `Ra=2a−Rp`,
`ecc=(Ra−Rp)/(Ra+Rp)`. (Vc first → toutes soustractions de même unité.)

* To calculate: `[Rp_km;Vc_m/s;a_km;Ra_km;Ha_km;ecc]` (Perigee radius; Reference circular velocity; Semi-major axis; Apogee radius & altitude; Eccentricity) from 2 known variables:
```rpl
Hp=200_km  Vp=7850_m/s
@ Expecting [ Rp=6 578.1 km Vc=7 784.28323 254 m/s a=6 691.56040 037 km Ra=6 805.02080 075 km Ha=426.92080 0749 km ecc=1.69557 46281 2⁳⁻² ]
'ROOT(ⒺElliptic Orbit from Perigee State;[Rp;Vc;a;Ra;Ha;ecc];[1_km;1_m/s;1_km;1_km;1_km;1_1])'
```

#### Elliptic Orbit Apsides

Apsidal radii `Rp=a·(1−ecc)`, `Ra=a·(1+ecc)`; altitudes minus `ⒸReq♁`.

* To calculate: `[Rp_km;Ra_km;Hp_km;Ha_km]` (Perigee & apogee radii; Perigee & apogee altitudes) from 2 known variables:
```rpl
a=6700_km  ecc=0.01
@ Expecting [ Rp=6 633. km Ra=6 767. km Hp=254.9 km Ha=388.9 km ]
'ROOT(ⒺElliptic Orbit Apsides;[Rp;Ra;Hp;Ha];[1_km;1_km;1_km;1_km])'
```

#### Escape Velocity

`Vesc=√(2·ⒸGM♁/r)` — a factor √2 above circular velocity.

* To calculate: `[Vesc_m/s]` (Escape velocity) from 1 known variable:
```rpl
H=200_km
@ Expecting [ Vesc=11 008.63892 08 m/s ]
'ROOT(ⒺEscape Velocity;[Vesc];[1_m/s])'
```

#### Earth’s Sphere Of Influence

`Rsoi=Dsp·(Mp/Ms)^(2/5)`, using the GM ratio `ⒸGMs♁/ⒸGM☉` (G cancels → no G-uncertainty).
The sphere extends beyond the Moon, so the mass is the one of the Earth-Moon system.
Same formula for a moon (moon↔planet, planet↔Sun).

* To calculate: `[Rsoi_km]` (Sphere-of-influence radius) from constants only:
```rpl
@ Expecting [ Rsoi=929 179.38758 7 km ]
'ROOT(ⒺEarth’s Sphere Of Influence;[Rsoi];[1_km])'
```

---

#### Launch to Orbit

From the burnout state — altitude `H1`, speed `v1`, zenith angle `zen` — the launch
quadratic (roots of `Rp/r1`) gives perigee and apogee, then `ecc`, true anomaly `ν`
and semi-major axis `a`. `C=2·ⒸGM♁/(r1·v1²)`; smaller root = `Rp`, larger = `Ra`.

![Launch to space](img/LaunchToSpace.bmp)

* To calculate: `[r1_km;Vc1_m/s;C;Rp_km;Ra_km;Hp_km;Ha_km;a_km;ecc;ν_°]` from `H1`, `v1`, `zen`:
```rpl
H1=250_km  v1=7900_m/s  zen=89_°
@ Expecting [ r1=6 628.1 km Vc1=7 754.86673 564 m/s C=1.92718 98121 3 Rp=6 601.71066 64 km Ra=7 174.97952 871 km Hp=223.61066 6398 km Ha=796.87952 8709 km a=6 888.34509 755 km ecc=0.04161 15085 84 ν=25.79753 14366 ° ]
'ROOT(ⒺLaunch to Orbit;[r1;Vc1;C;Rp;Ra;Hp;Ha;a;ecc;ν];[1_km;1_m/s;1_1;1_km;1_km;1_km;1_km;1_km;1_1;1_°])'
```

---

#### Orbit Orientation

From burnout azimuth `Az`, latitude `lat`, longitude `lon2` and true anomaly `ν`:
`cos(inc)=cos(lat)·sin(Az)`; `argLat=atan(tan(lat)/cos(Az))=ω+ν`; `ω=argLat−ν`;
`dlon=atan(sin(lat)·tan(Az))`; ascending-node longitude `lonAN=lon2−dlon`.
Celestial `Ω` = local sidereal time at `lonAN` (see Time functions).

![Orbital elements](img/OrbitalElements.bmp)

* To calculate: `[inc_°;argLat_°;ω_°;dlon_°;lonAN_°;Ω_°]` from `Az`, `lat`, `lon2`, `ν`:
```rpl
Az=86_°  lat=32_°  lon2=-60_°  ν=25.7975314366_°  JDbo=2451838.125
@ Expecting [ inc=32.22266 62584 ° argLat=83.63023 3328 ° ω=57.83270 18914 ° dlon=82.48282 4052 ° lonAN=-142.48282 4052 ° Ω=111.89567 8587 ° ]
'ROOT(ⒺOrbit Orientation;[inc;argLat;ω;dlon;lonAN;Ω];[1_°;1_°;1_°;1_°;1_°;1_°])'
```

---

#### Time in Elliptic 1

Time from `ν0` to `ν`: eccentric anomaly `cos(Ea)=(ecc+cos ν)/(1+ecc·cos ν)`; mean anomaly
`M=Ea−ecc·sin(Ea)` (deg via `180/π`); period `P=2π√(a³/ⒸGM♁)`; `Δt=(M−M0)/360·P`.
(`acos()` branch valid for `ν` in 0…180°.)

* To calculate: `[Ea0_°;Ea_°;M0_°;M_°;P_s;Δt_s]` from `a`, `ecc`, `ν0`, `ν`:
```rpl
a=7500_km  ecc=0.1  ν0=30_°  ν=90_°
@ Expecting [ Ea0=27.24802 84436 ° Ea=84.26082 95227 ° M0=24.62477 94313 ° M=78.55997 14413 ° P=6 464.02307 884 s Δt=968.43979 4205 s ]
'ROOT(ⒺTime in Elliptic 1;[Ea0;Ea;M0;M;P;Δt];[1_°;1_°;1_°;1_°;1_s;1_s])'
```

#### Time in Elliptic 2

True anomaly after `Δt`: `M=M0+Δt/P·360`; Kepler `Ea=M+ecc·sin(Ea)` (deg, solved by `Root(...)`);
then `ν` from `Ea` via `→Polar(ℝ→ℂ(...))` (correct quadrant).

* To calculate: `[Ea0_°;M0_°;P_s;M_°;Ea_°;ν_°]` from `a`, `ecc`, `ν0`, `Δt`:
```rpl
a=7500_km  ecc=0.1  ν0=90_°  Δt=1200_s
@ Expecting [ Ea0=84.26082 95227 ° M0=78.55997 14413 ° P=6 464.02307 884 s M=145.39141 5997 ° Ea=148.39413 3722 ° ν=151.28053 6894 ° ]
'ROOT(ⒺTime in Elliptic 2;[Ea0;M0;P;M;Ea;ν];[1_°;1_°;1_s;1_°;1_°;1_°])'
```

#### Elliptic Position

At true anomaly `ν`: radius `r=a(1−ecc²)/(1+ecc·cos ν)`; flight-path angle
`fpa=atan(ecc·sin ν/(1+ecc·cos ν))`; speed `v=√(ⒸGM♁(2/r−1/a))` (vis-viva).

* To calculate: `[r_km;fpa_°;v_m/s]` from `a`, `ecc`, `ν`:
```rpl
a=7500_km  ecc=0.1  ν=225_°
@ Expecting [ r=7 989.97666 837 km fpa=-4.35131 59135 9 ° v=6 828.49836 178 m/s ]
'ROOT(ⒺElliptic Position;[r;fpa;v];[1_km;1_°;1_m/s])'
```

---

#### Luni Solar Perturbations

Secular rates (°/day) of ascending node and perigee from Moon/Sun, near-circular orbit,
`n` revolutions/day: `dΩ=−k·cos(inc)/n`, `dω=k'·(4−5·sin²inc)/n`.

* To calculate: `[dΩM_°/d;dΩS_°/d;dωM_°/d;dωS_°/d]` from `inc`, `n`:
```rpl
inc=51.6_°  n=15.5
@ Expecting [ dΩM=-1.35450 29015 1⁳⁻⁴ °/d dΩS=-6.17140 37524 4⁳⁻⁵ °/d dωM=1.01304 35959 9⁳⁻⁴ °/d dωS=4.61564 24195 9⁳⁻⁵ °/d ]
'ROOT(ⒺLuni Solar Perturbations;[dΩM;dΩS;dωM;dωS];[1_°/d;1_°/d;1_°/d;1_°/d])'
```

#### J2 Perturbations

Secular rates (°/day) from Earth oblateness (`J₂`), `a` in km:
`dΩ=−2.06474E14·a^(−7/2)·cos(inc)·(1−ecc²)^(−2)`, `dω` with `(4−5·sin²inc)`.

* To calculate: `[dΩJ2_°/d;dωJ2_°/d]` from `a`, `inc`, `ecc`:
```rpl
a=7500_km  inc=28.5_°  ecc=0.1
@ Expecting [ dΩJ2=-5.06732 85721 1 °/d dωJ2=8.25009 83471 3 °/d ]
'ROOT(ⒺJ2 Perturbations;[dΩJ2;dωJ2];[1_°/d;1_°/d])'
```

#### Atmospheric Drag

Per-revolution decay for a circular orbit (`v=√(ⒸGM♁/a)`): `Δa=−2π·Cd·Ad·ρa·a²/msat`;
`ΔP`, `Δv` likewise; rough lifetime `Life=−Hs/Δa` (revolutions). `ρa`, `Hs` from an
atmosphere model at altitude `H`.

* To calculate: `[a_km;v_m/s;Δa_m;ΔP_s;Δv_m/s;Life]` from `H`, `Cd`, `Ad`, `ρa`, `msat`, `Hs`:
```rpl
H=400_km  Cd=2.67  Ad=8_m↑2  ρa=2.62E-12_kg/m³  msat=1000_kg  Hs=58.2_km
@ Expecting [ a=6 778.1 km v=7 668.57870 369 m/s Δa=-16.15467 97044 m ΔP=-1.98543 00923 9⁳⁻² s Δv=9.13850 73063 3⁳⁻³ m/s Life=3 602.67124 232 ]
'ROOT(ⒺAtmospheric Drag;[a;v;Δa;ΔP;Δv;Life];[1_km;1_m/s;1_m;1_s;1_m/s;1_1])'
```

---

### Geocentric / Trajectory

In-plane transfers between two circular geocentric orbits (radii from altitudes over
`ⒸReq♁`). Velocities from vis-viva; total cost is the sum of the two burns.

The variables of the Geocentric / Trajectory section are:

* `Δinc`: Plane-change angle
* `Δt`: Time of flight along the hyperbolic arc
* `Δθ`: Lead angle to a co-orbital target
* `ΔV`: Velocity change (dim.: speed)
* `ΔV1`: First burn velocity change (dim.: speed)
* `ΔV2`: Second burn velocity change (dim.: speed)
* `ΔVA`: Departure burn at A (dim.: speed)
* `ΔVB`: Arrival burn at B (dim.: speed)
* `ΔVT`: Total transfer velocity change (dim.: speed)
* `ΔVtli`: Translunar-injection burn (dim.: speed)
* `ΔVtot`: Total velocity change (dim.: speed)
* `θ`: Angle between the two orbital planes
* `ν`: True anomaly at arrival
* `ν0`: Initial true anomaly
* `Ωf`: Final right ascension of the ascending node
* `Ωi`: Initial right ascension of the ascending node
* `a`: Semi-major axis (negative for a hyperbola)
* `a1`: X-component of the initial plane's unit normal
* `a2`: Y-component of the initial plane's unit normal
* `a3`: Z-component of the initial plane's unit normal
* `ad`: Semi-major axis of the deorbit transfer ellipse
* `aph`: Semi-major axis of the phasing orbit
* `atx`: Transfer-orbit semi-major axis
* `AtoM`: Area-to-mass ratio (dim.: area/mass, in SI: m^2/kg)
* `b1`: X-component of the final plane's unit normal
* `b2`: Y-component of the final plane's unit normal
* `b3`: Z-component of the final plane's unit normal
* `CR`: Radiation-pressure coefficient
* `cx`: X-component of the line-of-nodes vector
* `cy`: Y-component of the line-of-nodes vector
* `cz`: Z-component of the line-of-nodes vector
* `dHmin`: Minimum graveyard rise above GEO
* `dmoon`: Earth-Moon distance
* `Ea`: Eccentric anomaly
* `ecc`: Eccentricity (not `e`, reserved for Euler's number)
* `Fh`: Hyperbolic eccentric anomaly at `ν`
* `Fh0`: Hyperbolic eccentric anomaly at `ν0`
* `fpa`: Flight-path angle
* `H`: Orbit altitude above the equatorial radius
* `H1`: Initial orbit altitude
* `HA`: Altitude of the departure (inner) orbit
* `HB`: Altitude of the destination (outer) orbit
* `Hp`: Parking-orbit altitude
* `hp`: Perigee altitude after the deorbit burn
* `incf`: Final inclination
* `inci`: Initial inclination
* `latN1`: Latitude of the first node
* `latN2`: Latitude of the second node
* `lonN1`: Longitude of the first node
* `lonN2`: Longitude of the second node
* `M`: Mean anomaly
* `Nrev`: Number of phasing revolutions
* `P`: Orbital period
* `Pph`: Phasing-orbit period
* `Ptgt`: Target-orbit period
* `r`: Orbital radius
* `r1`: Initial orbital radius
* `rA`: Radius of the departure (inner) orbit
* `rB`: Radius of the destination (outer) orbit
* `rgeo`: Geostationary-orbit radius
* `rgrave`: Graveyard-orbit radius
* `rp`: Perigee radius
* `TOF`: Time of flight
* `tof`: Time of flight (translunar transfer)
* `v1`: Circular speed on the initial orbit (dim.: speed)
* `va`: Speed at the phasing-orbit apogee (dim.: speed)
* `varr`: Geocentric arrival speed at the Moon (dim.: speed)
* `Vbo`: Burnout speed (dim.: speed)
* `vcg`: Circular speed at GEO (dim.: speed)
* `vdo`: Speed after the deorbit burn (dim.: speed)
* `Vesc`: Escape velocity (dim.: speed)
* `VfB`: Circular speed on the destination orbit (dim.: speed)
* `vgr`: Circular speed at the graveyard radius (dim.: speed)
* `Vi`: Circular orbital speed (dim.: speed)
* `ViA`: Circular speed on the departure orbit (dim.: speed)
* `vinf`: Hyperbolic excess speed (dim.: speed)
* `vp`: Speed at the transfer perigee (dim.: speed)
* `vtli`: Speed after translunar injection (dim.: speed)
* `VtxA`: Transfer-orbit speed at A (dim.: speed)
* `VtxB`: Transfer-orbit speed at B (dim.: speed)

#### Hohmann Transfer

Minimum-energy coplanar transfer: `atx=(rA+rB)/2`; burns `ΔVA=VtxA−ViA`, `ΔVB=VfB−VtxB`;
`ΔVT=ΔVA+ΔVB`.

![Hohmann transfer](img/HohmannTransfer.bmp)

* To calculate: `[rA_km;rB_km;atx_km;ViA_m/s;VfB_m/s;VtxA_m/s;VtxB_m/s;ΔVA_m/s;ΔVB_m/s;ΔVT_m/s]` from `HA`, `HB`:
```rpl
HA=200_km  HB=35786.06815021_km
@ Expecting [ rA=6 578.1 km rB=42 164.16815 02 km atx=24 371.13407 51 km ViA=7 784.28323 254 m/s VfB=3 074.65999 204 m/s VtxA=10 238.88177 3 m/s VtxB=1 597.38448 891 m/s ΔVA=2 454.59854 043 m/s ΔVB=1 477.27550 313 m/s ΔVT=3 931.87404 357 m/s ]
'ROOT(ⒺHohmann Transfer;[rA;rB;atx;ViA;VfB;VtxA;VtxB;ΔVA;ΔVB;ΔVT];[1_km;1_km;1_km;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s])'
```

#### One Tangent Burn

Faster transfer with a chosen `atx` (> Hohmann's). Ellipse `ecc=1−rA/atx`; true anomaly
`ν` and flight-path angle `fpa` at B; `ΔVB` by the law of cosines; time of flight from
Kepler (`Ea`, `M`, `P`).

![Orbit altitude change](img/OrbitAltitudeChange.bmp)

* To calculate: `[rA_km;rB_km;ecc;ν_°;fpa_°;ViA_m/s;VfB_m/s;VtxA_m/s;VtxB_m/s;ΔVA_m/s;ΔVB_m/s;ΔVT_m/s;Ea_°;M_°;P_s;TOF_s]` from `HA`, `HB`, `atx`:
```rpl
HA=200_km  HB=35786.06815021_km  atx=30000_km
@ Expecting [ rA=6 578.1 km rB=42 164.16815 02 km ecc=0.78073 ν=157.67032 2313 ° fpa=46.87570 62536 ° ViA=7 784.28323 254 m/s VfB=3 074.65999 204 m/s VtxA=10 387.65858 55 m/s VtxB=2 370.73577 889 m/s ΔVA=2 603.37535 296 m/s ΔVB=2 260.16869 321 m/s ΔVT=4 863.54404 616 m/s Ea=121.28867 343 ° M=83.06197 14539 ° P=51 712.18463 07 s TOF=11 931.43334 34 s ]
'ROOT(ⒺOne Tangent Burn;[rA;rB;ecc;ν;fpa;ViA;VfB;VtxA;VtxB;ΔVA;ΔVB;ΔVT;Ea;M;P;TOF];[1_km;1_km;1_1;1_°;1_°;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_°;1_°;1_s;1_s])'
```

---

#### Simple Plane Change

Rotate the plane of a circular orbit by `Δinc` at fixed size: `ΔV=2·Vi·sin(Δinc/2)`,
with `Vi=√(ⒸGM♁/r)`. Very costly — do it where `Vi` is smallest.

![Orbit plane change](img/OrbitPlaneChange.bmp)

* To calculate: `[r_km;Vi_m/s;ΔV_m/s]` from `H`, `Δinc`:
```rpl
H=600_km  Δinc=8_°
@ Expecting [ r=6 978.1 km Vi=7 557.88484 727 m/s ΔV=1 054.42279 182 m/s ]
'ROOT(ⒺSimple Plane Change;[r;Vi;ΔV];[1_km;1_m/s;1_m/s])'
```

#### Combined Plane Change & Hohmann

Hohmann to geo with the whole plane change `Δinc` folded into the apogee burn (law of
cosines): `ΔVB=√(VtxB²+VfB²−2·VtxB·VfB·cos Δinc)`. Cheaper than doing them separately.

* To calculate: `[rA_km;rB_km;atx_km;ViA_m/s;VfB_m/s;VtxA_m/s;VtxB_m/s;ΔVA_m/s;ΔVB_m/s;ΔVT_m/s]` from `HA`, `HB`, `Δinc`:
```rpl
HA=200_km  HB=35786.06815021_km  Δinc=28_°
@ Expecting [ rA=6 578.1 km rB=42 164.16815 02 km atx=24 371.13407 51 km ViA=7 784.28323 254 m/s VfB=3 074.65999 204 m/s VtxA=10 238.88177 3 m/s VtxB=1 597.38448 891 m/s ΔVA=2 454.59854 043 m/s ΔVB=1 825.41190 327 m/s ΔVT=4 280.01044 371 m/s ]
'ROOT(ⒺCombined Plane Change & Hohmann;[rA;rB;atx;ViA;VfB;VtxA;VtxB;ΔVA;ΔVB;ΔVT];[1_km;1_km;1_km;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s])'
```

#### Plane Change Between Orbits

Angle `θ` between two orbits (given `inci,Ωi` and `incf,Ωf`) by the dot product of their
normals; the two intersection nodes by the cross product `(cx,cy,cz)`.

* To calculate: `[a1;a2;a3;b1;b2;b3;θ_°;cx;cy;cz;latN1_°;lonN1_°;latN2_°;lonN2_°]` from `inci`, `Ωi`, `incf`, `Ωf`:
```rpl
inci=30_°  Ωi=75_°  incf=32_°  Ωf=80_°
@ Expecting [ a1=0.12940 95225 51 a2=0.48296 29131 45 a3=0.86602 54037 84 b1=0.09201 95145 45 b2=0.52186 85998 87 b3=0.84804 80961 56 θ=3.25917 87194 3 ° cx=-4.23756 85933 5⁳⁻² cy=-0.03005 42619 84 cz=2.30927 53535 3⁳⁻² latN1=23.96543 77646 ° lonN1=125.34554 8282 ° latN2=-23.96543 77646 ° lonN2=305.34554 8282 ° ]
'ROOT(ⒺPlane Change Between Orbits;[a1;a2;a3;b1;b2;b3;θ;cx;cy;cz;latN1;lonN1;latN2;lonN2];[1_1;1_1;1_1;1_1;1_1;1_1;1_°;1_1;1_1;1_1;1_°;1_°;1_°;1_°])'
```

---

#### Hyperbolic Time of Flight

For a hyperbolic arc (`a<0`, `ecc>1`), time between two true anomalies via the hyperbolic
eccentric anomaly `Fh`: `cosh(Fh)=(ecc+cos ν)/(1+ecc·cos ν)`;
`Δt=√((−a)³/ⒸGM♁)·((ecc·sinh Fh−Fh)−(ecc·sinh Fh0−Fh0))`. `Fh` is a pure number.

![Conic sections](img/ConicSections.bmp)

* To calculate: `[Fh0;Fh;Δt_s]` from `a`, `ecc`, `ν0`, `ν`:
```rpl
a=-36000_km  ecc=1.1823  ν0=15_°  ν=120_°
@ Expecting [ Fh0=0.07613 86091 05 Fh=1.10023 10489 Δt=5 035.06871 43 s ]
'ROOT(ⒺHyperbolic Time of Flight;[Fh0;Fh;Δt];[1_1;1_1;1_s])'
```

#### Hyperbolic Excess Velocity

Speed remaining at infinity on a hyperbolic escape: `vinf²=Vbo²−Vesc²`, with local escape
speed `Vesc=√(2·ⒸGM♁/r)` and `r=ⒸReq♁+H`.

![Hyperbolic excess velocity v∞](img/HyperbolicVelocityVinf.bmp)

* To calculate: `[r_km;Vesc_m/s;vinf_m/s]` from `H`, `Vbo`:
```rpl
H=200_km  Vbo=11500_m/s
@ Expecting [ r=6 578.1 km Vesc=11 008.63892 08 m/s vinf=3 325.63815 096 m/s ]
'ROOT(ⒺHyperbolic Excess Velocity;[r;Vesc;vinf];[1_km;1_m/s;1_m/s])'
```

---

#### Coplanar Phasing

Rendezvous with a co-orbital target ahead by `Δθ`: enter a smaller phasing orbit (period
`Pph=Ptgt·(1−Δθ/(360·Nrev))`, made up over `Nrev` revs), `aph` from `Pph`, and
`ΔV=2·(v1−va)` (two vis-viva burns at the common point). Also GEO slot relocation.

* To calculate: `[r_km;v1_m/s;Ptgt_s;Pph_s;aph_km;va_m/s;ΔV_m/s]` from `H`, `Δθ`, `Nrev`:
```rpl
H=400_km  Δθ=20_°  Nrev=3
@ Expecting [ r=6 778.1 km v1=7 668.57870 369 m/s Ptgt=5 553.57908 893 s Pph=5 450.73503 173 s aph=6 694.15933 177 km va=7 620.34738 297 m/s ΔV=96.46264 14344 m/s ]
'ROOT(ⒺCoplanar Phasing;[r;v1;Ptgt;Pph;aph;va;ΔV];[1_km;1_m/s;1_s;1_s;1_km;1_m/s;1_m/s])'
```

#### Controlled Deorbit

End-of-life / debris disposal: one retrograde burn at altitude `H1` drops perigee to `hp`
for reentry. `ad=(r1+rp)/2`, `ΔV=v1−vdo` (vis-viva at the burn point).

* To calculate: `[r1_km;rp_km;ad_km;v1_m/s;vdo_m/s;ΔV_m/s]` from `H1`, `hp`:
```rpl
H1=400_km  hp=50_km
@ Expecting [ r1=6 778.1 km rp=6 428.1 km ad=6 603.1 km v1=7 668.57870 369 m/s vdo=7 566.27730 33 m/s ΔV=102.30140 0385 m/s ]
'ROOT(ⒺControlled Deorbit;[r1;rp;ad;v1;vdo;ΔV];[1_km;1_km;1_km;1_m/s;1_m/s;1_m/s])'
```

#### GEO Graveyard Disposal

Reorbit a GEO satellite to the disposal ("graveyard") region. IADC minimum rise
`dHmin=235+1000·CR·(A/m)` km; then a two-burn Hohmann from `rgeo` to `rgrave`. Only a few
m/s — hence disposal above GEO rather than deorbit.

* To calculate: `[rgeo_km;dHmin_km;rgrave_km;atx_km;vcg_m/s;vp_m/s;vgr_m/s;va_m/s;ΔV1_m/s;ΔV2_m/s;ΔVtot_m/s]` from `CR`, `AtoM`:
```rpl
CR=1.3  AtoM=0.015
@ Expecting [ rgeo=42 164.17089 06 km dHmin=254.5 km rgrave=42 418.67089 06 km atx=42 291.42089 06 km vcg=3 074.65989 213 m/s vp=3 079.28206 606 m/s vgr=3 065.42247 195 m/s va=3 060.80724 661 m/s ΔV1=4.62217 39316 1 m/s ΔV2=4.61522 53372 6 m/s ΔVtot=9.23739 92688 7 m/s ]
'ROOT(ⒺGEO Graveyard Disposal;[rgeo;dHmin;rgrave;atx;vcg;vp;vgr;va;ΔV1;ΔV2;ΔVtot];[1_km;1_km;1_km;1_km;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s])'
```

#### Translunar Injection

Inject from a parking orbit `Hp` onto a geocentric transfer whose apogee reaches the Moon's
distance `dmoon` (simplified patched conic). `ΔVtli=vtli−v1`; `tof=π·√(atx³/ⒸGM♁)` (≈5 d);
`varr` is the geocentric speed on arrival.

* To calculate: `[r1_km;atx_km;v1_m/s;vtli_m/s;ΔVtli_m/s;varr_m/s;tof_s]` from `Hp`, `dmoon`:
```rpl
Hp=185_km  dmoon='Ⓒa☽'
@ Expecting [ r1=6 563.1 km atx=195 481.05 km v1=7 793.17366 605 m/s vtli=10 928.31355 71 m/s ΔVtli=3 135.13989 107 m/s varr=186.58637 173 m/s tof=430 068.86450 5 s ]
'ROOT(ⒺTranslunar Injection;[r1;atx;v1;vtli;ΔVtli;varr;tof];[1_km;1_km;1_m/s;1_m/s;1_m/s;1_m/s;1_s])'
```

---

### Heliocentric / Stationary

Sun-referenced (`☉`) stationary conditions and libration points: the Sun-synchronous nodal-regression condition, the collinear Lagrange points, and the JWST halo orbit at the Sun–Earth L2 point.

The variables of the Heliocentric / Stationary section are:

* `a`: Semi-major axis
* `dSunL2`: Sun-L2 distance
* `dΩsun`: Nodal-regression rate matching the Sun (dim.: angle/time, in SI: °/d)
* `ecc`: Eccentricity (not `e`, reserved for Euler's number)
* `H`: Orbit altitude above the equatorial radius
* `inc`: Inclination
* `P`: Orbital period
* `PL2`: Orbital period about the Sun at L2
* `rapp`: First-approximation L1/L2 distance from Earth
* `rL1`: Sun-Earth L1 distance from Earth
* `rL2`: Sun-Earth L2 distance from Earth
* `VL2`: Heliocentric speed at L2 (dim.: speed)

#### Sun Synchronous Orbit

Inclination that makes the node precess at the Sun's rate (360°/yr) via J2, so the local
solar time is fixed: `inc=acos(dΩsun/(coeffJ2·a^(−7/2)·(1−ecc²)^(−2)))`, needs `inc>90°`.

* To calculate: `[a_km;dΩsun_°/d;inc_°;P_s]` from `H`, `ecc`:
```rpl
H=700_km  ecc=0
@ Expecting [ a=7 078.1 km dΩsun=0.98564 73320 99 °/d inc=98.18778 45391 ° P=5 926.33291 292 s ]
'ROOT(ⒺSun Synchronous Orbit;[a;dΩsun;inc;P];[1_km;1_°/d;1_°;1_s])'
```

#### Collinear Lagrange Points

Sun-Earth L1/L2 from the rotating-frame equilibrium (Sun gravity + Earth gravity =
centrifugal). `rapp=Ⓒa♁·(ⒸGMs♁/3ⒸGM☉)^⅓`; `rL1`/`rL2` solved implicitly. JWST sits at L2.
At 1.5 million km the Moon is inside, so the second mass is the Earth-Moon system.

* To calculate: `[rapp_km;rL2_km;rL1_km]` (constants only):
```rpl
@ Expecting [ rapp=1 502 669.44742 km rL2=1 507 683.31143 km rL1=1 497 620.87809 km ]
'ROOT(ⒺCollinear Lagrange Points;[rapp;rL2;rL1];[1_km;1500000_km;1500000_km])'
```

#### JWST at Sun Earth L2

L2 geometry: `dSunL2=Ⓒa♁+rL2`, period about the Sun `PL2=2π√(Ⓒa♁³/(ⒸGM☉+ⒸGMs♁))` (≈1 yr, so
it tracks Earth), heliocentric speed `VL2`. The real halo orbit is a 3-body periodic orbit.

* To calculate: `[dSunL2_km;PL2_s;VL2_m/s]` from `rL2`:
```rpl
rL2=1507683.31143_km
@ Expecting [ dSunL2=151 105 554.011 km PL2=31 558 148.0452 s VL2=30 084.91485 11 m/s ]
'ROOT(ⒺJWST at Sun Earth L2;[dSunL2;PL2;VL2];[1_km;1_s;1_m/s])'
```

---

### Heliocentric / Trajectory

Sun-centered (`☉`) interplanetary transfers and mission analysis: heliocentric Hohmann and one-tangent transfers, departure and arrival hyperbolae, gravity-assist swing-bys, launch windows, and patched-conic mission capstones.

The variables of the Heliocentric / Trajectory section are:

* `Δν`: Transfer's change in true anomaly
* `ΔVinj`: Injection burn onto the departure hyperbola (dim.: speed)
* `φ`: Departure phase angle (target lead angle)
* `ν`: True anomaly at arrival
* `ωt`: Target planet's mean angular rate (dim.: angle/time, in SI: °/s)
* `ρa`: Atmospheric density at the descent altitude (dim.: mass/volume, in SI: kg/m^3)
* `a`: Semi-major axis of the arrival hyperbola (negative)
* `abe1`: First bi-elliptic transfer semi-major axis
* `abe2`: Second bi-elliptic transfer semi-major axis
* `acap`: Capture-orbit semi-major axis
* `Ad`: Drag (frontal) area
* `aEM`: Earth-Mercury transfer semi-major axis
* `aES`: Earth-Saturn transfer semi-major axis
* `aEV`: Earth-Venus transfer semi-major axis
* `amax`: Peak entry deceleration (dim.: acceleration, in SI: m/s^2)
* `amaxg`: Peak entry deceleration in g
* `aobj`: Incoming object's orbit semi-major axis
* `atx`: Transfer-orbit semi-major axis
* `atxJ`: Jupiter-system transfer semi-major axis
* `atxS`: Saturn-system transfer semi-major axis
* `bimp`: Impact parameter (aiming distance)
* `C3`: Characteristic energy (dim.: speed^2, in SI: km^2/s^2)
* `Cd`: Drag coefficient
* `dgain`: Bi-elliptic Δv saving over Hohmann (dim.: speed)
* `dmiss`: Targeted miss distance
* `dOmega`: Node offset to the target plane
* `dSunL2`: Sun-L2 distance
* `dturn`: Hyperbolic turn angle
* `dv1`: First burn (dim.: speed)
* `dv2`: Second burn (dim.: speed)
* `dv3`: Third burn (dim.: speed)
* `dvBE`: Total bi-elliptic Δv (dim.: speed)
* `dVdep`: Departure-injection burn (dim.: speed)
* `dVesc`: Escape burn from the parking orbit (dim.: speed)
* `dvH`: Total Hohmann Δv (dim.: speed)
* `dVint`: Interception Δv relative to Earth (dim.: speed)
* `dVtot`: Total velocity change (dim.: speed)
* `Ea`: Eccentric anomaly
* `ecc`: Eccentricity (not `e`, reserved for Euler's number)
* `eccV`: Eccentricity of the Venus flyby hyperbola
* `eobj`: Incoming object's orbit eccentricity
* `fpa`: Flight-path angle
* `fpaP`: Planet's heliocentric flight-path angle
* `fpaSf`: Spacecraft's outgoing flight-path angle
* `fpaSi`: Spacecraft's incoming flight-path angle
* `gam`: Approach asymptote angle
* `gmars`: Mars surface gravity (dim.: acceleration, in SI: m/s^2)
* `H`: Parking-orbit altitude (departure hyperbola)
* `Hp`: Parking-orbit altitude
* `Hs`: Atmospheric scale height
* `JD0`: Reference Julian date
* `LST`: Local sidereal time
* `lonE`: East longitude of the launch site
* `MOI`: Mars orbit-insertion burn (dim.: speed)
* `MOIsat`: Saturn orbit-insertion burn (dim.: speed)
* `msat`: Spacecraft mass
* `OmegaT`: Target right ascension of the ascending node
* `P1`: Period of the inner planet
* `P2`: Period of the outer planet
* `PL2`: Orbital period about the Sun at L2
* `r0`: Parking-orbit radius
* `rA`: Departure planet's orbital radius
* `rapo`: Capture-orbit apoapsis radius
* `rB`: Destination planet's orbital radius
* `rEar`: Earth's orbital radius
* `rL2`: Sun-Earth L2 distance from Earth
* `rm`: Capture-orbit radius at the target planet
* `rMars`: Mars's orbital radius
* `rmars`: Mars's physical radius
* `rMe`: Mercury's orbital radius
* `rmoon`: Target moon's orbital radius
* `rp`: Periapsis / parking-orbit radius
* `rpV`: Venus flyby periapsis radius
* `rSa`: Saturn's orbital radius
* `rstar`: Bi-elliptic far turning-point radius
* `rV`: Venus's orbital radius
* `rX`: Radius at which the object crosses Earth's orbit
* `TEI`: Trans-Earth injection burn (dim.: speed)
* `thf`: Outgoing relative-velocity direction angle
* `thi`: Incoming relative-velocity direction angle
* `TMI`: Trans-Mars injection burn (dim.: speed)
* `TOF`: Time of flight
* `tofd`: Transfer time of flight (departure phasing)
* `Tsyn`: Synodic period
* `turnV`: Venus flyby turn angle
* `twait`: Wait time until the launch window
* `Varr`: Heliocentric arrival speed (dim.: speed)
* `Vcap`: Capture-orbit periapsis speed (dim.: speed)
* `Vcirc`: Circular speed at the parking orbit (dim.: speed)
* `VcsA`: Departure planet's circular speed (dim.: speed)
* `VcsB`: Destination planet's circular speed (dim.: speed)
* `vEarth`: Earth's heliocentric speed (dim.: speed)
* `Ventry`: Atmospheric entry speed (dim.: speed)
* `vfly`: Flyby (encounter) speed (dim.: speed)
* `Vhyp`: Hyperbolic arrival speed at periapsis (dim.: speed)
* `vinf`: Hyperbolic excess speed (dim.: speed)
* `vinfA`: Arrival excess speed (dim.: speed)
* `vinfD`: Departure excess speed (dim.: speed)
* `vinfEar`: Excess speed at Earth arrival (dim.: speed)
* `vinfMars`: Excess speed at Mars departure (dim.: speed)
* `vinfMe`: Excess speed at Mercury (dim.: speed)
* `vinfSa`: Excess speed at Saturn (dim.: speed)
* `vinfV`: Excess speed at Venus (dim.: speed)
* `VL2`: Heliocentric speed at L2 (dim.: speed)
* `Vmoon`: Moon's circular orbital speed (dim.: speed)
* `Vo`: Periapsis speed on the departure hyperbola (dim.: speed)
* `vobj`: Incoming object's heliocentric speed (dim.: speed)
* `Vpark`: Parking-orbit circular speed (dim.: speed)
* `Vplanet`: Planet's heliocentric speed (dim.: speed)
* `Vpln`: Planet's heliocentric speed at flyby (dim.: speed)
* `VPx`: Planet velocity, X-component (dim.: speed)
* `VPy`: Planet velocity, Y-component (dim.: speed)
* `vr`: Radial velocity component (dim.: speed)
* `Vrfx`: Outgoing relative velocity, X-component (dim.: speed)
* `Vrfy`: Outgoing relative velocity, Y-component (dim.: speed)
* `Vrix`: Incoming relative velocity, X-component (dim.: speed)
* `Vriy`: Incoming relative velocity, Y-component (dim.: speed)
* `VSf`: Spacecraft outgoing heliocentric speed (dim.: speed)
* `VSfx`: Spacecraft outgoing velocity, X-component (dim.: speed)
* `VSfy`: Spacecraft outgoing velocity, Y-component (dim.: speed)
* `VSi`: Spacecraft incoming heliocentric speed (dim.: speed)
* `VSix`: Spacecraft incoming velocity, X-component (dim.: speed)
* `VSiy`: Spacecraft incoming velocity, Y-component (dim.: speed)
* `Vsun`: Local solar-escape speed (dim.: speed)
* `vt`: Tangential velocity component (dim.: speed)
* `vterm`: Terminal descent speed (dim.: speed)
* `VtxA`: Transfer speed at departure (dim.: speed)
* `VtxB`: Transfer speed at arrival (dim.: speed)

#### Heliocentric Hohmann Transfer

Minimum-energy heliocentric transfer between planetary orbits `rA` and `rB`: transfer
`atx=(rA+rB)/2`, planet circular speeds `Vcs=√(ⒸGM☉/r)`, transfer speeds by vis-viva, and
`vinf=|Vtx−Vcs|` at each end (feeds the departure/arrival hyperbolae). `TOF=π·√(atx³/ⒸGM☉)`.

![Heliocentric Hohmann Earth→Mars](img/HohmannTransferEarthToMars.bmp)

* To calculate: `[atx_au;VcsA_m/s;VcsB_m/s;VtxA_m/s;VtxB_m/s;vinfD_m/s;vinfA_m/s;TOF_s]` from `rA`, `rB`:
```rpl
rA='Ⓒa♁'  rB='Ⓒa♂'
@ Expecting [ atx=1.26183 97204 9 au VcsA=29 784.69182 97 m/s VcsB=24 129.38801 33 m/s VtxA=32 729.38296 23 m/s VtxB=21 480.49129 1 m/s vinfD=2 944.69113 264 m/s vinfA=2 648.89672 221 m/s TOF=22 366 007.4343 s ]
'ROOT(ⒺHeliocentric Hohmann Transfer;[atx;VcsA;VcsB;VtxA;VtxB;vinfD;vinfA;TOF];[1_au;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_s])'
```

#### One Tangent Interplanetary Transfer

Faster-than-Hohmann transfer with a chosen `atx`: `ecc=1−rA/atx`, true anomaly at arrival
`ν=acos((atx(1−ecc²)/rB−1)/ecc)`, eccentric anomaly `Ea`, and `TOF` from Kepler's equation.

![One-tangent interplanetary transfer](img/OneTangentBurnEarthToMars.bmp)

* To calculate: `[ecc;ν_°;Ea_°;TOF_s]` from `rA`, `rB`, `atx`:
```rpl
rA='Ⓒa♁'  rB='Ⓒa♂'  atx=1.3_au
@ Expecting [ ecc=0.23076 92307 69 ν=146.41173 0654 ° Ea=138.21050 0084 ° TOF=16 813 447.6987 s ]
'ROOT(ⒺOne Tangent Interplanetary Transfer;[ecc;ν;Ea;TOF];[1_1;1_°;1_°;1_s])'
```

#### Departure Phase Angle

Angle by which the target planet must lead at departure: `φ=Δν−ωt·tofd`, with `Δν` the
transfer's change in true anomaly and `ωt` the target's mean angular rate.

* To calculate: `[φ_°]` from `Δν`, `ωt`, `tofd`:
```rpl
Δν=146.488_°  ωt=0.5240_°/d  tofd=194.77_d
@ Expecting [ φ=44.42852 ° ]
'ROOT(ⒺDeparture Phase Angle;[φ];[1_°])'
```

---

#### Departure Hyperbola & Injection

From a parking orbit `H` and the required excess speed `vinf`: periapsis speed
`Vo=√(vinf²+2·ⒸGM♁/r0)`, injection `ΔVinj=Vo−√(ⒸGM♁/r0)`, and characteristic energy
`C3=vinf²`.

![Departure hyperbola](img/HyperbolicParameters.bmp)

* To calculate: `[r0_km;Vo_m/s;Vcirc_m/s;ΔVinj_m/s;C3_km²/s²]` from `vinf`, `H`:
```rpl
vinf=3683_m/s  H=200_km
@ Expecting [ r0=6 578.1 km Vo=11 608.38575 72 m/s Vcirc=7 784.28323 254 m/s ΔVinj=3 824.10252 47 m/s C3=13.56448 9 km↑2/s↑2 ]
'ROOT(ⒺDeparture Hyperbola & Injection;[r0;Vo;Vcirc;ΔVinj;C3];[1_km;1_m/s;1_m/s;1_m/s;1_km²/s²])'
```

#### Arrival Hyperbola

Approach hyperbola at the target planet from `vinf` and a targeted miss distance `dmiss`:
impact parameter `bimp=dmiss·sin(gam)`, `a=−ⒸGM♂/vinf²` (<0), `ecc=√(1+bimp²/a²)` (>1),
closest approach `rp=a(1−ecc)`, turn angle `dturn=2·asin(1/ecc)`.

![Arrival hyperbola](img/HyperbolicTrajectory.bmp)

* To calculate: `[bimp_km;a_km;ecc;rp_km;dturn_°]` from `vinf`, `dmiss`, `gam`:
```rpl
vinf=2438.2_m/s  dmiss=18500_km  gam=150.451_°
@ Expecting [ bimp=9 123.60278 285 km a=-7 204.31890 205 km ecc=1.61362 56404 3 rp=4 420.75480 016 km dturn=76.59173 5077 ° ]
'ROOT(ⒺArrival Hyperbola;[bimp;a;ecc;rp;dturn];[1_km;1_km;1_1;1_km;1_°])'
```

---

#### Gravity Assist Swing By

Planetary flyby: the spacecraft's velocity relative to the planet keeps its magnitude
`vinf` but rotates by the hyperbolic turn angle `dturn=−2·asin(1/ecc)`. Decompose incoming
velocities into X,Y about the planet's velocity, rotate, recompose. `thi`/`fpaSf` need
`arg(→Polar(ℝ→ℂ(x;y)))` for the correct quadrant.

* To calculate: `[…19 unknowns…]` from `Vpln`, `fpaP`, `VSi`, `fpaSi`, `dmiss`:
```rpl
Vpln=12740_m/s  fpaP=2.40_°  VSi=9470_m/s  fpaSi=39.2_°  dmiss=-2500000_km
@ Expecting [ VPx=12 728.82485 55 m/s VPy=533.49582 851 m/s VSix=7 338.72430 803 m/s VSiy=5 985.31749 624 m/s Vrix=-5 390.10054 743 m/s Vriy=5 451.82166 773 m/s vinf=7 666.52094 552 m/s thi=134.67382 8918 ° bimp=-1 777 801.72599 km a=-2 155 429.39553 km ecc=1.29626 29999 3 dturn=-100.96826 292 ° thf=33.70556 59978 ° Vrfx=6 377.78044 473 m/s Vrfy=4 254.34601 401 m/s VSfx=19 106.60530 02 m/s VSfy=4 787.84184 252 m/s VSf=19 697.35504 09 m/s fpaSf=14.06782 26183 ° ]
'ROOT(ⒺGravity Assist Swing By;[VPx;VPy;VSix;VSiy;Vrix;Vriy;vinf;thi;bimp;a;ecc;dturn;thf;Vrfx;Vrfy;VSfx;VSfy;VSf;fpaSf];[1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_°;1_km;1_km;1_1;1_°;1_°;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_°])'
```

---

#### Patched Conic Mission Capstone

Full interplanetary Δv budget: heliocentric Hohmann → `vinfD`/`vinfA` → departure hyperbola
(`TMI` from a parking orbit) + arrival capture (`MOI` into `rm`). `dVtot=TMI+MOI`.

* To calculate: `[atx_au;VcsA_m/s;VtxA_m/s;vinfD_m/s;VcsB_m/s;VtxB_m/s;vinfA_m/s;r0_km;Vo_m/s;TMI_m/s;Varr_m/s;MOI_m/s;dVtot_m/s;TOF_s]` from `rA`, `rB`, `Hp`, `rm`:
```rpl
rA='Ⓒa♁'  rB='Ⓒa♂'  Hp=200_km  'ⒸReq♂+500_km' →NUM 'rm' STO
@ Expecting [ atx=1.26183 97204 9 au VcsA=29 784.69182 97 m/s VtxA=32 729.38296 23 m/s vinfD=2 944.69113 264 m/s VcsB=24 129.38801 33 m/s VtxB=21 480.49129 1 m/s vinfA=2 648.89672 221 m/s r0=6 578.1 km Vo=11 395.67184 31 m/s TMI=3 611.38861 055 m/s Varr=5 385.28953 237 m/s MOI=2 069.81901 504 m/s dVtot=5 681.20762 56 m/s TOF=22 366 007.4343 s ]
'ROOT(ⒺPatched Conic Mission Capstone;[atx;VcsA;VtxA;vinfD;VcsB;VtxB;vinfA;r0;Vo;TMI;Varr;MOI;dVtot;TOF];[1_au;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_km;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_s])'
```

#### Synodic Period & Launch Window

Time between launch windows to a planet: `Tsyn=1/|1/P1−1/P2|`, with periods from mean
distances. Earth-Mars ≈ 780 d.

* To calculate: `[P1_d;P2_d;Tsyn_d]` from `rA`, `rB`:
```rpl
rA='Ⓒa♁'  rB='Ⓒa♂'
@ Expecting [ P1=365.25689 8384 d P2=686.97168 7142 d Tsyn=779.94906 1999 d ]
'ROOT(ⒺSynodic Period & Launch Window;[P1;P2;Tsyn];[1_d;1_d;1_d])'
```

#### Bi Elliptic vs Hohmann

Compare a Hohmann (`dvH`) to a bi-elliptic transfer via a far turning point `rstar` (`dvBE`).
Bi-elliptic wins (`dgain>0`) for radius ratios above ≈11.94, at the cost of much longer time.

![Bi-elliptic](img/BiEllipticTransfer.bmp)

* To calculate: `[atx_au;dvH_m/s;abe1_au;abe2_au;dv1_m/s;dv2_m/s;dv3_m/s;dvBE_m/s;dgain_m/s]` from `rA`, `rB`, `rstar`:
```rpl
rA='Ⓒa♁'  rB='Ⓒa♆'  rstar=50_au
@ Expecting [ atx=15.52381 00949 au dvH=15 707.85453 85 m/s abe1=25.5 au abe2=40.02381 00949 au dv1=11 922.21894 83 m/s dv2=2 815.53461 655 m/s dv3=639.54282 2258 m/s dvBE=15 377.29638 71 m/s dgain=330.55815 1368 m/s ]
'ROOT(ⒺBi Elliptic vs Hohmann;[atx;dvH;abe1;abe2;dv1;dv2;dv3;dvBE;dgain];[1_au;1_m/s;1_au;1_au;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s])'
```

#### Solar System Escape

Δv to leave the solar system from a planet's orbit: `vinf=Vsun−Vplanet` (with
`Vsun=√(2ⒸGM☉/rA)`), then `dVesc` from a parking orbit and `C3=vinf²`. The Oberth effect
makes `dVesc≪vinf`.

* To calculate: `[Vsun_m/s;Vplanet_m/s;vinf_m/s;r0_km;Vo_m/s;dVesc_m/s;C3_km²/s²]` from `rA`, `Hp`:
```rpl
rA='Ⓒa♁'  Hp=200_km
@ Expecting [ Vsun=42 121.91513 66 m/s Vplanet=29 784.69182 97 m/s vinf=12 337.22330 7 m/s r0=6 578.1 km Vo=16 534.72738 86 m/s dVesc=8 750.44415 603 m/s C3=152.20707 8926 km↑2/s↑2 ]
'ROOT(ⒺSolar System Escape;[Vsun;Vplanet;vinf;r0;Vo;dVesc;C3];[1_m/s;1_m/s;1_m/s;1_km;1_m/s;1_m/s;1_km²/s²])'
```

---

#### Interception Of Incoming Object

Object on orbit `(aobj,eobj)` crossing Earth's orbit `rX`: speed by vis-viva, tangential
part `vt=√(ⒸGM☉·aobj·(1−eobj²))/rX`, `fpa=atan(vr/vt)`, and `dVint` (law of cosines) = the
relative speed to Earth an interceptor must supply.

* To calculate: `[vobj_m/s;vEarth_m/s;vt_m/s;vr_m/s;fpa_°;dVint_m/s]` from `aobj`, `eobj`, `rX`:
```rpl
aobj=2_au  eobj=0.6  rX='Ⓒa♁'
@ Expecting [ vobj=36 478.64856 44 m/s vEarth=29 784.69182 97 m/s vt=33 697.53210 93 m/s vr=13 970.25879 59 m/s fpa=22.51782 53582 ° dVint=14 507.87544 33 m/s ]
'ROOT(ⒺInterception Of Incoming Object;[vobj;vEarth;vt;vr;fpa;dVint];[1_m/s;1_m/s;1_m/s;1_m/s;1_°;1_m/s])'
```

#### Asteroid Belt Injection Orbit

Hohmann transfer Earth→asteroid belt (`rB`≈2.77 au): departure/arrival v∞, injection `dVdep`
from a parking orbit, `TOF`.

* To calculate: `[atx_au;vinfD_m/s;vinfA_m/s;r0_km;Vo_m/s;dVdep_m/s;TOF_s]` from `rA`, `rB`, `Hp`:
```rpl
rA='Ⓒa♁'  rB=2.766_au  Hp=200_km
@ Expecting [ atx=1.883 au vinfD=6 314.21403 121 m/s vinfA=4 857.88002 653 m/s r0=6 578.1 km Vo=12 690.91918 34 m/s dVdep=4 906.63595 091 m/s TOF=40 771 590.5155 s ]
'ROOT(ⒺAsteroid Belt Injection Orbit;[atx;vinfD;vinfA;r0;Vo;dVdep;TOF];[1_au;1_m/s;1_m/s;1_km;1_m/s;1_m/s;1_s])'
```

#### To Mercury Through Venus

Why route via Venus: a direct Earth→Mercury transfer arrives at `vinfMe`≈9.6 km/s (costly to
capture), whereas Earth→Venus arrives at only `vinfV`≈2.7 km/s, and a close Venus flyby (`rpV`)
can turn the relative velocity up to `turnV` to shed energy toward Mercury.

* To calculate: `[aEM_au;vinfMe_m/s;aEV_au;vinfV_m/s;eccV;turnV_°]` from `rEar`, `rV`, `rMe`, `rpV`:
```rpl
rEar='Ⓒa♁'  rV='Ⓒa♀'  rMe='Ⓒa☿'  'ⒸReq♀+300_km' →NUM 'rpV' STO
@ Expecting [ aEM=0.69354 90449 46 au vinfMe=9 611.49352 042 m/s aEV=0.86166 29016 63 au vinfV=2 706.64286 924 m/s eccV=1.14324 00188 6 turnV=122.02062 6488 ° ]
'ROOT(ⒺTo Mercury Through Venus;[aEM;vinfMe;aEV;vinfV;eccV;turnV];[1_au;1_m/s;1_au;1_m/s;1_1;1_°])'
```

---

#### Saturn Injection Orbit

Earth→Saturn arrival (`vinfSa`), then capture at periapsis `rp` into an ellipse whose
apoapsis reaches a moon (`rapo`): `MOIsat=Vhyp−Vcap`. Very elliptic capture ⇒ modest braking.

* To calculate: `[aES_au;vinfSa_m/s;Vhyp_m/s;acap_km;Vcap_m/s;MOIsat_m/s]` from `rEar`, `rSa`, `rp`, `rapo`:
```rpl
rEar='Ⓒa♁'  rSa='Ⓒa♄'  'ⒸReq♄+2000_km' →NUM 'rp' STO  rapo=1221870_km
@ Expecting [ aES=5.29127 80886 9 au vinfSa=5 438.86510 887 m/s Vhyp=35 325.66008 74 m/s acap=642 069 km Vcap=34 047.67951 76 m/s MOIsat=1 277.98056 975 m/s ]
'ROOT(ⒺSaturn Injection Orbit;[aES;vinfSa;Vhyp;acap;Vcap;MOIsat];[1_au;1_m/s;1_m/s;1_km;1_m/s;1_m/s])'
```

#### Path to Jupiter Satellites

In-system Hohmann from a low Jupiter orbit `rp` to a Galilean moon `rmoon`: `dVtot=dv1+dv2`.
Huge Δv (Jupiter is massive). Io/Ganymede/Callisto: swap `rmoon`.

* To calculate: `[atxJ_km;Vpark_m/s;dv1_m/s;Vmoon_m/s;dv2_m/s;dVtot_m/s;TOF_s]` from `rp`, `rmoon`:
```rpl
'ⒸReq♃+400_km' →NUM 'rp' STO  rmoon=670900_km
@ Expecting [ atxJ=371 396 km Vpark=41 978.30942 45 m/s dv1=14 441.96956 84 m/s Vmoon=13 741.56926 59 m/s dv2=7 695.71042 355 m/s dVtot=22 137.67999 2 m/s TOF=63 174.30581 96 s ]
'ROOT(ⒺPath to Jupiter Satellites;[atxJ;Vpark;dv1;Vmoon;dv2;dVtot;TOF];[1_km;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_s])'
```

#### Path to Saturn Satellites

In-system Hohmann to a Saturnian moon `rmoon` (Titan by default). Enceladus/Rhea: swap `rmoon`.

* To calculate: `[atxS_km;Vpark_m/s;dv1_m/s;Vmoon_m/s;dv2_m/s;dVtot_m/s;TOF_s]` from `rp`, `rmoon`:
```rpl
'ⒸReq♄+2000_km' →NUM 'rp' STO  rmoon=1221870_km
@ Expecting [ atxS=642 069 km Vpark=24 681.17710 87 m/s dv1=9 366.50240 899 m/s Vmoon=5 571.67564 305 m/s dv2=3 836.56396 325 m/s dVtot=13 203.06637 22 m/s TOF=262 436.41650 4 s ]
'ROOT(ⒺPath to Saturn Satellites;[atxS;Vpark;dv1;Vmoon;dv2;dVtot;TOF];[1_km;1_m/s;1_m/s;1_m/s;1_m/s;1_m/s;1_s])'
```

---

#### From Mars to Earth

Return transfer Mars→Earth (heliocentric Hohmann) + trans-Earth injection `TEI` from a Mars
parking orbit `rp`. Symmetric to the outbound leg.

* To calculate: `[atx_au;vinfMars_m/s;vinfEar_m/s;Vo_m/s;TEI_m/s;TOF_s]` from `rMars`, `rEar`, `rp`:
```rpl
rMars='Ⓒa♂'  rEar='Ⓒa♁'  'ⒸReq♂+500_km' →NUM 'rp' STO
@ Expecting [ atx=1.26183 97204 9 au vinfMars=2 648.89672 221 m/s vinfEar=2 944.69113 264 m/s Vo=5 385.28953 237 m/s TEI=2 069.81901 504 m/s TOF=22 366 007.4343 s ]
'ROOT(ⒺFrom Mars to Earth;[atx;vinfMars;vinfEar;Vo;TEI;TOF];[1_au;1_m/s;1_m/s;1_m/s;1_m/s;1_s])'
```

#### Mars Landing

Martian EDL: gravity `gmars=ⒸGM♂/rmars²`, peak entry deceleration (Allen-Eggers)
`amax=Ventry²·sin(fpa)/(2e·Hs)` (independent of ballistic coefficient), terminal descent
`vterm=√(2·msat·gmars/(ρa·Cd·Ad))` (`ρa` from `ρ♂DayAtm`). This entry-descent-
landing sequence is the one a **Mars 2020 (Perseverance)**-class spacecraft flies on
arrival — hypersonic entry, peak-g, then terminal descent — as at Jezero crater.

* To calculate: `[gmars_m/s^2;amax_m/s^2;amaxg;vterm_m/s]` from `Ventry`, `fpa`, `Hs`, `ρa`, `Cd`, `Ad`, `msat`, `rmars`:
```rpl
Ventry=6000_m/s  fpa=12_°  Hs=11.1_km  ρa=0.015_kg/m³  Cd=1.5  Ad=10_m↑2  msat=1000_kg  rmars='(ⒸReq♂^2*ⒸRp♂)^(1/3)'
@ Expecting [ gmars=3.72782 16716 7 m/s↑2 amax=124.03205 9402 m/s↑2 amaxg=12.64775 01901 vterm=182.03349 3174 m/s ]
'ROOT(ⒺMars Landing;[gmars;amax;amaxg;vterm];[1_m/s^2;1_m/s^2;1_1;1_m/s])'
```

#### Launch Window from a Site

Wait until Earth's rotation brings the site into the target orbital plane: local sidereal
time `LST=θs(JD0;lonE)`, wait `twait=(OmegaT−LST)/360.98565°·d`. Inverse of **Orbit Orientation**:
with `OmegaT` = that sim's RAAN Ω (and its site), `twait`=0.125 d recovers its burnout instant
(JD 2451838.125). The same wait-time logic sets the daily launch instant from a pad — e.g. timing a departure from Cape
Canaveral into the **Mars 2020 (Perseverance)** window.

* To calculate: `[LST_°;dOmega_°;twait_d]` from `JD0`, `lonE`, `OmegaT`:
```rpl
JD0=2451838.0  lonE=-142.483_°  OmegaT=111.89550263874_°
@ Expecting [ LST=66.77229 67179 ° dOmega=45.12320 59208 ° twait=0.12499 99990 88 d ]
'ROOT(ⒺLaunch Window from a Site;[LST;dOmega;twait];[1_°;1_°;1_d])'
```

#### Comet Interceptor

Waiting at Sun-Earth L2 (`dSunL2`,`VL2`), then intercepting a newly-found object crossing at
`rX`: encounter (flyby) speed `vfly=|v_obj−v_L2|`. Couples the L2 geometry and the incoming object.

* To calculate: `[dSunL2_km;PL2_s;VL2_m/s;vobj_m/s;vt_m/s;vr_m/s;fpa_°;vfly_m/s]` from `rL2`, `aobj`, `eobj`, `rX`:
```rpl
rL2=1507683.31143_km  aobj=2_au  eobj=0.6  rX='Ⓒa♁'
@ Expecting [ dSunL2=151 105 554.011 km PL2=31 558 148.0452 s VL2=30 084.91485 11 m/s vobj=36 478.64856 44 m/s vt=33 697.53210 93 m/s vr=13 970.25879 59 m/s fpa=22.51782 53582 ° vfly=14 429.80021 62 m/s ]
'ROOT(ⒺComet Interceptor;[dSunL2;PL2;VL2;vobj;vt;vr;fpa;vfly];[1_km;1_s;1_m/s;1_m/s;1_m/s;1_m/s;1_°;1_m/s])'
```

---

## Math

Mathematical simulations that do not belong to a physical domain.

### Probability

The 30 variables in the Probability section are:

* `λ`: Rate of the exponential law, scale of the Weibull, mean of the Poisson
* `μ`: Mean of the distribution — a parameter for `Norml` and `Logis`, computed elsewhere
* `μl`: Mean of the underlying normal (`LgNrm`)
* `σl`: Standard deviation of the underlying normal (`LgNrm`)
* `a`: Shape of the gamma law, first shape of the beta
* `ap`: Shape α of the Pareto law
* `b`: Second shape of the beta law
* `CDF`: Distribution function, the probability of not exceeding `X`
* `CDFc`: Complement of `CDF`, the upper tail
* `df`: Degrees of freedom of the chi-square and Student laws
* `dfd`: Degrees of freedom of Fisher's denominator
* `dfn`: Degrees of freedom of Fisher's numerator
* `Ks`: Number of successes in the population (`Hyper`)
* `nd`: Number of items drawn without replacement (`Hyper`)
* `Np`: Size of the population (`Hyper`)
* `nt`: Number of trials (`Binom`)
* `p`: Probability of success in one trial
* `PDF`: Density, or probability mass where the law is discrete
* `rs`: Number of successes sought (`NegBinom`)
* `s`: Scale of the Rayleigh and logistic laws
* `sc`: Scale of the Cauchy, GEV, gamma, truncated normal and Lévy laws
* `sh`: Shape of the Weibull law
* `sx`: Standard deviation of the distribution — a parameter for `Norml`, computed elsewhere
* `X`: The point at which the law is evaluated
* `x0`: Location of the Cauchy, GEV, truncated normal and Lévy laws
* `xi`: Shape of the GEV, deciding which extreme-value family it is
* `Xmax`: Upper bound of the support
* `Xmin`: Lower bound of the support
* `xm`: Scale of the Pareto law, and the smallest value it can take
* `xp`: Mode of the asymmetric triangular law

One more name appears inside the formulas but never in the solver menu:
`Jx`, the index of summation used by the discrete laws.

Probability distributions, written as equation systems solved by Root. Each
entry exposes the same three quantities — `PDF` the density, `CDF` the
distribution function, `CDFc` its complement `1-CDF`, which is the upper tail —
together with the parameters of the law and, where they exist, its mean `μ` and
standard deviation `sx`.

**The inverse needs no separate entry.** Give `CDF` and ask for `X`, and the
solver returns the quantile. This is why no `CDF⁻¹` appears here: such an entry
would place a Root inside a Root, which the solver cannot do.

It can, however, return No solution? for some starting guesses while succeeding
from others on the same law with the same parameters, because a distribution
function is flat at both ends and the search can be trapped there; move the
guess and try again. Where the quantile has to be reliable, use the Probability
section of the Function Library instead, whose entries bisect rather than search
and so cannot be trapped.

**Naming.** `sx` rather than σ, `ap` rather than α, `sh` rather than k,
`sc` rather than γ: those four names resolve to built-in constants — σ is
the Stefan-Boltzmann constant — and would silently return the constant instead
of the value entered.

**The mean and the standard deviation** are computed, not entered, except where
they are also parameters of the law (`Norml`, `Logis`). The Cauchy distribution
returns Ⓒ? for both, since it has neither: its moments do not converge.

**Turn on `AllVars` first.** These are systems of several equations, and by
default the solver menu shows only the variables of the first one — for `Norml`
that is `PDF`, `sx`, `μ` and `X`, with `CDF` and `CDFc` missing and no way to
reach them. The `AllVars` setting, in the `UserInterfaceModes` menu, makes the
menu show every variable of the system. The AllEquationVariables command does
the same from the command line. Without it, NextEq steps from one equation of
the system to the next, which reaches the same variables one screen at a time.

**Beware of values left over from a previous computation.** The solver takes the
first equation in which every variable but the unknown is already defined, so a
stale `PDF` will be used in preference to the `CDF` you have just entered. Asking
for `X` with `PDF=0.3989` still in memory returns zero — which is correct, since
zero is where the normal density reaches its maximum, but it is not the question
you meant to ask. `CDF` is placed first in each system so that it wins when both
are defined; when in doubt, purge the quantity you are not using.

#### Norml

Normal distribution of mean `μ` and standard deviation `sx`. In closed form
through the error function: `CDF=0.5·(1+erf((X-μ)/(sx·√2)))`.

![Normal Distribution](img/Norml_Distribution.bmp)

* **Example 1**. To calculate: `[PDF;CDF;CDFc]` from `μ`, `sx`, `X`:
```rpl
μ=0  sx=1  X=1.645
@ Expecting [ PDF=0.10311 08110 92 CDF=0.95001 50944 61 CDFc=0.04998 49055 39 ]
'ROOT(ⒺNorml;[PDF;CDF;CDFc];[1;0.5;0.5])'
```

* **Example 2**. To obtain the quantile, give `CDF` and ask for `X`:
```rpl
μ=0  sx=1  CDF=0.95
@ Expecting [ X=1.64485 36269 5 ]
'ROOT(ⒺNorml;[X];[1])'
```

#### LgNrm

Log-normal distribution: `LN(X)` is normal of mean `μl` and standard deviation
`σl`. Its own mean and standard deviation differ from its parameters, which is
why both are given: `μ=EXP(μl+σl²/2)`.

![Lognormal Distribution](img/LgNrm_Distribution.bmp)

* To calculate: `[PDF;CDF;CDFc;μ;sx]` from `μl`, `σl`, `X`:
```rpl
μl=0  σl=1  X=2
@ Expecting [ PDF=0.15687 40192 79 CDF=0.75589 14042 14 CDFc=0.24410 85957 86 μ=1.64872 12707 sx=2.16119 74159 ]
'ROOT(ⒺLgNrm;[PDF;CDF;CDFc;μ;sx];[1;0.5;0.5;1;1])'
```

#### Expon

Exponential distribution of rate `λ`, on `X≥0`. Mean and standard deviation are
both `1/λ`. The quantile also has a closed form, `X=-LN(1-CDF)/λ`, faster than
solving.

![Exponential Distribution](img/Expon_Distribution.bmp)

* To calculate: `[PDF;CDF;CDFc;μ;sx]` from `λ`, `X`:
```rpl
λ=2  X=0.5
@ Expecting [ PDF=0.73575 88823 43 CDF=0.63212 05588 29 CDFc=0.36787 94411 71 μ=0.5 sx=0.5 ]
'ROOT(ⒺExpon;[PDF;CDF;CDFc;μ;sx];[1;0.5;0.5;1;1])'
```

#### Weibl

Weibull distribution of shape `sh` and scale `λ`, on `X≥0`. Reduces to the
exponential when `sh=1` and to Rayleigh when `sh=2`. Its moments use the gamma
function: `μ=λ·Γ(1+1/sh)`.

![Weibull Distribution](img/Weibl_Distribution.bmp)

* To calculate: `[PDF;CDF;CDFc;μ;sx]` from `sh`, `λ`, `X`:
```rpl
sh=2  λ=3  X=3
@ Expecting [ PDF=0.24525 29607 81 CDF=0.63212 05588 29 CDFc=0.36787 94411 71 μ=2.65868 07763 6 sx=1.38975 41255 3 ]
'ROOT(ⒺWeibl;[PDF;CDF;CDFc;μ;sx];[1;0.5;0.5;1;1])'
```

#### Rayleigh

Rayleigh distribution of scale `s`, on `X≥0`. The law of the magnitude of a
two-dimensional vector whose components are independent centred normals of the
same variance — hence its use for wind speeds and for the modulus of a complex
noise.

![Rayleigh Distribution](img/Rayleigh_Distribution.bmp)

* To calculate: `[PDF;CDF;CDFc;μ;sx]` from `s`, `X`:
```rpl
s=2  X=2
@ Expecting [ PDF=0.30326 53298 56 CDF=0.39346 93402 87 CDFc=0.60653 06597 13 μ=2.50662 82746 3 sx=1.31027 27551 2 ]
'ROOT(ⒺRayleigh;[PDF;CDF;CDFc;μ;sx];[1;0.5;0.5;1;1])'
```

#### Logis

Logistic distribution of location `μ` and scale `s`. Symmetric like the normal
but with heavier tails, and its distribution function is elementary:
`CDF=1/(1+EXP(-(X-μ)/s))`. Here `μ` is both a parameter and the mean; the
standard deviation is `sx=s·π/√3`.

![Logistic Distribution](img/Logis_Distribution.bmp)

* To calculate: `[PDF;CDF;CDFc;sx]` from `μ`, `s`, `X`:
```rpl
μ=0  s=1  X=2
@ Expecting [ PDF=0.10499 35854 04 CDF=0.88079 70779 78 CDFc=0.11920 29220 22 sx=1.81379 93642 3 ]
'ROOT(ⒺLogis;[PDF;CDF;CDFc;sx];[1;0.5;0.5;1])'
```

#### Pareto

Pareto distribution of minimum `xm` and index `ap`, on `X≥xm`. This is the power
law: the density falls as `X^-(ap+1)`, so the tail is heavy and the moments exist
only above certain values of `ap`. The section says which rather than returning a
number that means nothing:

* `ap>2` — both moments exist, and are the values below.
* `1<ap≤2` — the mean exists; the variance integral diverges, so `sx` is infinite.
* `ap≤1` — the mean is itself infinite, so there is nothing to take a deviation
  from and `sx` is undefined. That is not the same as infinite: a Monte-Carlo
  sample of an infinite mean grows without ever settling, whereas an undefined
  deviation has no value to converge to at all.

![Pareto Distribution](img/Pareto_Distribution.bmp)

* To calculate: `[PDF;CDF;CDFc;μ;sx]` from `xm`, `ap`, `X`:
```rpl
xm=1  ap=3  X=2
@ Expecting [ PDF=0.1875 CDF=0.875 CDFc=0.125 μ=1.5 sx=0.86602 54037 84 ]
'ROOT(ⒺPareto;[PDF;CDF;CDFc;μ;sx];[1;0.5;0.5;1;1])'
```

#### Cauch

Cauchy distribution of location `x0` and scale `sc`. It has neither mean nor
variance — both integrals diverge — so `μ` and `sx` return Ⓒ?, undefined. It
cannot take part in an uncertainty propagation based on a standard deviation.

The distribution function uses `UVAL(UBASE(ATAN(...)))` so that it does not
depend on the current angle mode: ATAN returns an angle, which UBASE
expresses in turns.

![Cauchy Distribution](img/Cauch_Distribution.bmp)

* To calculate: `[PDF;CDF;CDFc]` from `x0`, `sc`, `X`:
```rpl
x0=0  sc=1  X=1
@ Expecting [ PDF=0.15915 49430 92 CDF=0.75 CDFc=0.25 ]
'ROOT(ⒺCauch;[PDF;CDF;CDFc];[1;0.5;0.5])'
```

#### UnifCont

Continuous uniform distribution on `[Xmin;Xmax]`. Density `1/(Xmax-Xmin)` inside
the interval and zero outside.

![Continuous Uniform Distribution](img/UnifCont_Distribution.bmp)

* To calculate: `[PDF;CDF;CDFc;μ;sx]` from `Xmin`, `Xmax`, `X`:
```rpl
Xmin=2  Xmax=6  X=3
@ Expecting [ PDF=0.25 CDF=0.25 CDFc=0.75 μ=4 sx=1.15470 05383 8 ]
'ROOT(ⒺUnifCont;[PDF;CDF;CDFc;μ;sx];[1;0.5;0.5;1;1])'
```

#### TriSym

Symmetric triangular distribution on `[Xmin;Xmax]`, peaking at the midpoint. The
density vanishes at both ends, so the half-width `(Xmax-Xmin)/2` appears in it,
not the midpoint. Its distribution function is given in closed form rather than
as an integral: integrating a density that is identically zero over part of the
range loses precision.

![Symmetric Triangular Distribution](img/TriSym_Distribution.bmp)

* To calculate: `[PDF;CDF;CDFc;μ;sx]` from `Xmin`, `Xmax`, `X`:
```rpl
Xmin=1  Xmax=3  X=2.5
@ Expecting [ PDF=0.5 CDF=0.875 CDFc=0.125 μ=2 sx=0.40824 82904 64 ]
'ROOT(ⒺTriSym;[PDF;CDF;CDFc;μ;sx];[1;0.5;0.5;1;1])'
```

#### Chi2

Chi-square distribution with `df` degrees of freedom, on `X≥0`. Its distribution
function has no elementary form and is obtained by integrating the density, so
it costs more than the others: about 90 ms for a `CDF` and 700 ms for a
quantile, which is the order of what the Planck fraction in `Fluids` already
costs.

![Chi-Square Distribution](img/Chi2_Distribution.bmp)

* **Example 1**. To calculate: `[PDF;CDF;CDFc;μ;sx]` from `df`, `X`:
```rpl
df=4  X=4
@ Expecting [ PDF=0.13533 52832 37 CDF=0.59399 41502 9 CDFc=0.40600 58497 1 μ=4 sx=2.82842 71247 5 ]
'ROOT(ⒺChi2;[PDF;CDF;CDFc;μ;sx];[1;0.5;0.5;1;1])'
```

* **Example 2**. The quantile, by giving `CDF` and asking for `X`. This is the slowest entry of
  the section, about 700 ms, since each step of the search integrates the
  density afresh:
```rpl
df=4  CDF=0.95
@ Expecting [ X=9.48772 90367 8 ]
'ROOT(ⒺChi2;[X];[8])'
```

#### Beta

Beta distribution of shapes `a` and `b`, on `[0;1]`. Like the chi-square, its
distribution function is an integral. It is fast when `a` and `b` are integers,
the integrand then being polynomial, and much slower otherwise — an unusual
behaviour worth knowing about.

![Beta Distribution](img/Beta_Distribution.bmp)

* To calculate: `[PDF;CDF;CDFc;μ;sx]` from `a`, `b`, `X`:
```rpl
a=2  b=3  X=0.5
@ Expecting [ PDF=1.5 CDF=0.6875 CDFc=0.3125 μ=0.4 sx=0.2 ]
'ROOT(ⒺBeta;[PDF;CDF;CDFc;μ;sx];[1;0.5;0.5;1;1])'
```

---

#### Phit

Standard normal distribution — mean zero, standard deviation one. The special
case of Norml that statistical tables are built on, kept separate because it
takes no parameter at all.

![Standard Normal Distribution](img/Phit_Distribution.bmp)

* To calculate: `[CDF;PDF;CDFc]` from `X`:
```rpl
X=1.645
@ Expecting [ CDF=0.95001 50944 61 PDF=0.10311 08110 92 CDFc=0.04998 49055 39 ]
'ROOT(ⒺPhit;[CDF;PDF;CDFc];[0.5;1;0.5])'
```

#### TriRight

Right triangular distribution on `[Xmin;Xmax]` — density rising linearly from
zero at `Xmin` to its maximum at `Xmax`. Useful when a quantity is more likely
to sit near its upper bound.

![Right Triangular Distribution](img/TriRight_Distribution.bmp)

* To calculate: `[CDF;PDF;CDFc;μ;sx]` from `Xmin`, `Xmax`, `X`:
```rpl
Xmin=0  Xmax=3  X=2
@ Expecting [ CDF=0.44444 44444 44 PDF=0.44444 44444 44 CDFc=0.55555 55555 56 μ=2 sx=0.70710 67811 87 ]
'ROOT(ⒺTriRight;[CDF;PDF;CDFc;μ;sx];[0.5;1;0.5;1;1])'
```

#### TriLeft

Left triangular distribution on `[Xmin;Xmax]` — the mirror of TriRight, its
density falling from a maximum at `Xmin` to zero at `Xmax`.

![Left Triangular Distribution](img/TriLeft_Distribution.bmp)

* To calculate: `[CDF;PDF;CDFc;μ;sx]` from `Xmin`, `Xmax`, `X`:
```rpl
Xmin=0  Xmax=3  X=1
@ Expecting [ CDF=0.55555 55555 56 PDF=0.44444 44444 44 CDFc=0.44444 44444 44 μ=1 sx=0.70710 67811 87 ]
'ROOT(ⒺTriLeft;[CDF;PDF;CDFc;μ;sx];[0.5;1;0.5;1;1])'
```

#### TriAsym

Asymmetric triangular distribution on `[Xmin;Xmax]` with its peak at `xp`. The
three-point estimate of project planning: a minimum, a maximum, and a most
likely value. TriSym, TriRight and TriLeft are its special cases.

![Asymmetric Triangular Distribution](img/TriAsym_Distribution.bmp)

* To calculate: `[CDF;PDF;CDFc;μ;sx]` from `Xmin`, `Xmax`, `xp`, `X`:
```rpl
Xmin=0  Xmax=3  xp=1  X=1
@ Expecting [ CDF=0.33333 33333 33 PDF=0.66666 66666 67 CDFc=0.66666 66666 67 μ=1.33333 33333 3 sx=0.62360 95644 62 ]
'ROOT(ⒺTriAsym;[CDF;PDF;CDFc;μ;sx];[0.5;1;0.5;1;1])'
```

#### UShape

Arcsine distribution on `[Xmin;Xmax]` — U-shaped, with the density diverging at
both ends and a minimum in the middle. It describes a quantity that spends most
of its time near its extremes, such as the position of a harmonic oscillator
sampled at random times.

Its distribution function uses UVAL(UBASE(ASIN(...))) so that the result does
not depend on the current angle mode, exactly as Cauch does with the arc
tangent.

![U-Shaped Distribution](img/UShape_Distribution.bmp)

* To calculate: `[CDF;PDF;CDFc;μ;sx]` from `Xmin`, `Xmax`, `X`:
```rpl
Xmin=0  Xmax=1  X=0.25
@ Expecting [ CDF=0.33333 33333 33 PDF=0.73510 51938 96 CDFc=0.66666 66666 67 μ=0.5 sx=0.35355 33905 93 ]
'ROOT(ⒺUShape;[CDF;PDF;CDFc;μ;sx];[0.5;1;0.5;1;1])'
```

#### GEV

Generalised extreme value distribution of location `x0`, scale `sc` and shape
`xi` — the limiting law of a maximum, and the tool of choice for floods, wind
loads and record temperatures. The shape decides the family: `xi` positive gives
Fréchet, negative gives Weibull, and zero gives Gumbel, which the system handles
as a separate branch since the general formula divides by `xi`.

The mean exists only for `xi` below 1 and the standard deviation only for `xi`
below one half; at `xi=0.5` the variance already diverges, and the two last
equations then return nothing rather than an error.

![Generalized Extreme Value Distribution](img/GEV_Distribution.bmp)

* **Example 1**. To calculate: `[CDF;PDF;CDFc;μ;sx]` from `x0`, `sc`, `xi`, `X`:
```rpl
x0=0  sc=1  xi=0.2  X=1
@ Expecting [ CDF=0.66906 26526 68 PDF=0.22406 77286 51 CDFc=0.33093 73473 32 μ=0.82114 85686 27 sx=1.82867 04356 7 ]
'ROOT(ⒺGEV;[CDF;PDF;CDFc;μ;sx];[0.5;1;0.5;1;1])'
```

* **Example 2**. The Gumbel case, `xi=0`, where the mean is Euler's constant and the standard
  deviation is `sc·π/√6`:
```rpl
x0=0  sc=1  xi=0  X=1
@ Expecting [ CDF=0.69220 06275 55 PDF=0.25464 63800 44 CDFc=0.30779 93724 45 μ=0.57721 56649 02 sx=1.28254 98301 6 ]
'ROOT(ⒺGEV;[CDF;PDF;CDFc;μ;sx];[0.5;1;0.5;1;1])'
```

#### Gamma

Waiting time until the `a`-th event of a Poisson process of mean spacing `sc` —
the sum of `a` exponential waits. Shape `a` and scale `sc` are both positive and
`a` need not be an integer. Chi2 is the special case `a=df/2`, `sc=2`, and Expon
the case `a=1`.

Like Chi2 it has no closed form: the distribution function is obtained by
integration, at about the same cost — a tenth of a second for a value, a second
for a quantile.

![Gamma Distribution](img/Gamma_Distribution.bmp)

* **Example 1**. To calculate: `[CDF;PDF;CDFc;μ;sx]` from `a`, `sc`, `X`:
```rpl
a=2  sc=3  X=3
@ Expecting [ CDF=0.26424 11176 57 PDF=0.12262 64803 9 CDFc=0.73575 88823 43 μ=6 sx=4.24264 06871 2 ]
'ROOT(ⒺGamma;[CDF;PDF;CDFc;μ;sx];[0.5;0.5;0.5;1;1])'
```

* **Example 2**. The inverse, here the median, obtained by giving CDF and asking for X:
```rpl
a=2  sc=3  CDF=0.5
@ Expecting [ X=5.03504 09700 5 PDF=0.10443 92303 83 CDFc=0.5 μ=6 sx=4.24264 06871 2 ]
'ROOT(ⒺGamma;[X;PDF;CDFc;μ;sx];[5;0.1;0.5;1;1])'
```

#### NormTrunc

The normal law of location `x0` and scale `sc`, restricted to the interval from
`Xmin` to `Xmax` and renormalised over it. This is the law the NIST Uncertainty
Machine uses for a quantity known to be normal but physically bounded — a
concentration that cannot be negative, a transmittance that cannot exceed one.

Beware that `x0` and `sc` are the parameters of the parent normal law, not the
mean and the standard deviation of the truncated one: truncation shifts the mean
towards the middle of the interval and shrinks the spread, and it is μ and sx
that report the real ones. In the example below the parent is centred on zero
with unit width, but cutting it at −1 and 2 moves the mean to 0.23 and brings
the standard deviation down to 0.72.

![Truncated Normal Distribution](img/NormTrunc_Distribution.bmp)

* **Example 1**. To calculate: `[CDF;PDF;CDFc;μ;sx]` from `x0`, `sc`, `Xmin`, `Xmax`, `X`:
```rpl
x0=0  sc=1  Xmin=-1  Xmax=2  X=0
@ Expecting [ CDF=0.41698 87514 29 PDF=0.48735 02384 7 CDFc=0.58301 12485 71 μ=0.22963 71790 91 sx=0.72094 55868 59 ]
'ROOT(ⒺNormTrunc;[CDF;PDF;CDFc;μ;sx];[0.5;0.5;0.5;0.5;0.5])'
```

* **Example 2**. The 95th percentile, which falls well short of the 1.645 of the parent law:
```rpl
x0=0  sc=1  Xmin=-1  Xmax=2  CDF=0.95
@ Expecting [ X=1.52459 66827 8 PDF=0.15244 22014 83 CDFc=0.05 μ=0.22963 71790 91 sx=0.72094 55868 59 ]
'ROOT(ⒺNormTrunc;[X;PDF;CDFc;μ;sx];[1;0.1;0.05;0.5;0.5])'
```

---

#### Student

Student's t distribution with `df` degrees of freedom — the law of a sample mean
when the variance is estimated from the sample itself, and the reason a small
sample needs wider intervals than a large one. As `df` grows it approaches the
normal law; at `df=1` it is the Cauchy law, with no mean at all.

The distribution function is the regularised incomplete beta, so it is closed
form and immediate. The mean exists only for `df` above 1 and the standard
deviation only above 2; below those the two entries return Ⓒ?.

![Student t Distribution](img/Student_Distribution.bmp)

* **Example 1**. To calculate: `[CDF;PDF;CDFc;μ;sx]` from `df`, `X`:
```rpl
df=4  X=1
@ Expecting [ CDF=0.81304 95168 5 PDF=0.21466 25258 4 CDFc=0.18695 04831 5 μ=0 sx=1.41421 35623 7 ]
'ROOT(ⒺStudent;[CDF;PDF;CDFc;μ;sx];[0.5;0.5;0.5;0;1])'
```

* **Example 2**. The 97.5th percentile, the critical value of the two-sided test at 5 per cent:
```rpl
df=4  CDF=0.975
@ Expecting [ X=2.77644 51052 ]
'ROOT(ⒺStudent;[X];[2])'
```

#### Fisher

Fisher's F distribution with `dfn` degrees of freedom in the numerator and `dfd`
in the denominator — the ratio of two independent estimates of the same
variance, and the law behind the analysis of variance.

Its distribution function is the regularised incomplete beta as well. The mean
exists only for `dfd` above 2 and the standard deviation only above 4.

![Fisher F Distribution](img/Fisher_Distribution.bmp)

* **Example 1**. To calculate: `[CDF;PDF;CDFc;μ;sx]` from `dfn`, `dfd`, `X`:
```rpl
dfn=4  dfd=6  X=1
@ Expecting [ CDF=0.5248 PDF=0.41472 CDFc=0.4752 μ=1.5 sx=2.12132 03435 6 ]
'ROOT(ⒺFisher;[CDF;PDF;CDFc;μ;sx];[0.5;0.5;0.5;1;1])'
```

* **Example 2**. The 95th percentile, the critical value of the test:
```rpl
dfn=4  dfd=6  CDF=0.95
@ Expecting [ X=4.53367 69502 8 ]
'ROOT(ⒺFisher;[X];[4])'
```

#### Levy

Lévy distribution of location `x0` and scale `sc`, on `X>x0`. It is the stable
law of index one half, and one of the few whose distribution function is exact
in closed form: `CDF=erfc(√(sc/(2·(X-x0))))`.

Its tail is heavy enough that **neither moment exists**: both `μ` and `sx` are
infinite, and the section says so with the infinity constant rather than
returning a number. Sampling it shows the same thing — a running mean that
climbs without ever settling.

![Levy Distribution](img/Levy_Distribution.bmp)

* **Example 1**. To calculate: `[PDF;CDF;CDFc]` from `x0`, `sc`, `X`:
```rpl
x0=0  sc=1  X=1
@ Expecting [ PDF=0.24197 07245 19 CDF=0.31731 05078 63 CDFc=0.68268 94921 37 ]
'ROOT(ⒺLevy;[PDF;CDF;CDFc];[0.5;0.5;0.5])'
```

* **Example 2**. To obtain the median, give `CDF` and ask for `X`:
```rpl
x0=0  sc=1  CDF=0.5
@ Expecting [ X=2.19810 93383 2 ]
'ROOT(ⒺLevy;[X];[2])'
```


### Discrete distributions

For these seven laws PDF is the probability **mass** at X, not a density: the
probability that the variable takes exactly that value. CDF sums the mass up to
IP(X), so a non-integer X behaves as the step function does, and CDFc is the
upper tail.

They need no numerical integration. The sums are exact and quick — a Poisson
tail of a hundred and twenty terms costs about sixteen milliseconds.

The quantile, however, is **not** available here: giving CDF and asking for X
fails on every one of these laws, and it is not a defect of any one of them. The
distribution function of a discrete law is a staircase, flat between the
integers, so its derivative is zero almost everywhere and the solver has nothing
to follow; it returns Divide by zero.

**Use the Function Library instead.** Its Probability section holds one quantile
function per law — ⓁBernoulliQ, ⓁBinomQ, ⓁPoissQ, ⓁGeomQ, ⓁHyperQ, ⓁNegBinomQ
and ⓁUnifDisQ — which sum the mass directly and return the integer, in a few
milliseconds. Parameters go on the stack first and the probability last, so the
95th percentile of twenty trials at three tenths reads `20 0.3 0.95 ⓁBinomQ`.
See Probability functions for the convention they follow and for the boundary
cases.

Poiss and NegBinom, whose support has no upper end, stop summing beyond the
mean plus forty standard deviations, where the distribution function is already
one to every digit displayed; Hyper stops at nd, beyond which every draw is a
success. Without those guards a solver sent wandering towards large X spends
minutes on factorials that overflow anyway.

#### Bernoulli

A single trial with probability p of success. The building block of Binom, and
the simplest law in the section.

![Bernoulli Distribution](img/Bernoulli_Distribution.bmp)

* To calculate: `[CDF;PDF;CDFc;μ;sx]` from `p`, `X`:
```rpl
p=0.3  X=0
@ Expecting [ CDF=0.7 PDF=0.7 CDFc=0.3 μ=0.3 sx=0.45825 75694 96 ]
'ROOT(ⒺBernoulli;[CDF;PDF;CDFc;μ;sx];[0.5;0.5;0.5;0.5;0.5])'
```

#### Binom

Number of successes in `nt` independent trials, each with probability `p`. The
mass uses COMB and the distribution function sums it, so both are exact.

![Binomial Distribution](img/Binom_Distribution.bmp)

* To calculate: `[CDF;PDF;CDFc;μ;sx]` from `nt`, `p`, `X`:
```rpl
nt=20  p=0.3  X=8
@ Expecting [ CDF=0.88666 85371 23 PDF=0.11439 67397 05 CDFc=0.11333 14628 77 μ=6. sx=2.04939 01531 9 ]
'ROOT(ⒺBinom;[CDF;PDF;CDFc;μ;sx];[0.5;0.5;0.5;1;1])'
```

#### Poiss

Number of events in a fixed interval when they occur independently at mean rate
`λ`. Mean and variance are both `λ`, which is the signature of the law.

![Poisson Distribution](img/Poiss_Distribution.bmp)

* To calculate: `[CDF;PDF;CDFc;μ;sx]` from `λ`, `X`:
```rpl
λ=10  X=10
@ Expecting [ CDF=0.58303 97501 93 PDF=0.12511 00357 21 CDFc=0.41696 02498 07 μ=10 sx=3.16227 76601 7 ]
'ROOT(ⒺPoiss;[CDF;PDF;CDFc;μ;sx];[0.5;0.5;0.5;1;1])'
```

#### Geom

Number of trials up to and including the first success, each trial succeeding
with probability `p`. Support starts at one, not zero. Its distribution function
is elementary, `1-(1-p)^X`, so no sum is needed.

![Geometric Distribution](img/Geom_Distribution.bmp)

* To calculate: `[CDF;PDF;CDFc;μ;sx]` from `p`, `X`:
```rpl
p=0.3  X=3
@ Expecting [ CDF=0.657 PDF=0.147 CDFc=0.343 μ=3.33333 33333 3 sx=2.78886 67551 1 ]
'ROOT(ⒺGeom;[CDF;PDF;CDFc;μ;sx];[0.5;0.5;0.5;1;1])'
```

#### Hyper

Number of successes when `nd` items are drawn **without replacement** from a
population of `Np` containing `Ks` successes — the difference from Binom, which
draws with replacement. Quality control and card games.

![Hypergeometric Distribution](img/Hyper_Distribution.bmp)

* To calculate: `[CDF;PDF;CDFc;μ;sx]` from `Np`, `Ks`, `nd`, `X`:
```rpl
Np=50  Ks=10  nd=5  X=1
@ Expecting [ CDF=0.74189 99792 33 PDF=0.43133 71972 29 CDFc=0.25810 00207 67 μ=1 sx=0.85714 28571 43 ]
'ROOT(ⒺHyper;[CDF;PDF;CDFc;μ;sx];[0.5;0.5;0.5;1;1])'
```

#### UnifDis

Discrete uniform law on the integers from `Xmin` to `Xmax`, each equally likely
— a fair die is `Xmin=1`, `Xmax=6`. Note that the standard deviation is not the
one of UnifCont over the same interval: counting `Xmax-Xmin+1` equally likely
values is not the same as spreading the probability continuously between them.

![Discrete Uniform Distribution](img/UnifDis_Distribution.bmp)

* To calculate: `[CDF;PDF;CDFc;μ;sx]` from `Xmin`, `Xmax`, `X`:
```rpl
Xmin=1  Xmax=6  X=3
@ Expecting [ CDF=0.5 PDF=0.16666 66666 67 CDFc=0.5 μ=3.5 sx=1.70782 51276 6 ]
'ROOT(ⒺUnifDis;[CDF;PDF;CDFc;μ;sx];[0.5;0.5;0.5;1;1])'
```

#### NegBinom

Number of failures before the `rs`-th success, each trial succeeding with
probability `p` — the mirror of Binom, which fixes the trials and counts the
successes. It is the law the NIST Uncertainty Machine offers for overdispersed
counts, where the variance exceeds the mean and Poisson will not do.

Support starts at zero and has no upper end, so the sum is capped as described
above. With `rs=1` it reduces to the geometric law counted from zero.

![Negative Binomial Distribution](img/NegBinom_Distribution.bmp)

* To calculate: `[CDF;PDF;CDFc;μ;sx]` from `rs`, `p`, `X`:
```rpl
rs=3  p=0.5  X=2
@ Expecting [ CDF=0.5 PDF=0.1875 CDFc=0.5 μ=3. sx=2.44948 97427 8 ]
'ROOT(ⒺNegBinom;[CDF;PDF;CDFc;μ;sx];[0.5;0.5;0.5;1;1])'
```

---


## Navigation

The `Navigation` section computes routes, positions and distances on the
surface of the earth. It serves air, marine and land navigation alike: a great
circle is the shortest route for an aircraft, a ship or a traveller.

The equations use a spherical earth. They are exact on the sphere, and within
about 0.5% of the ellipsoidal (WGS-84) answer.

**Conventions.** Latitudes are positive North. **Longitudes are positive East**,
as in GPS coordinates: West longitudes are negative. True courses are measured
clockwise from true North, from 0° to 360°. Angles can be entered in any
angular unit, for instance `'33_°+57_arcmin'` for 33°57′.

**Earth radius.** The radius `Rs` of the sphere is a variable. With
`Rs='(10800_nmi)/Ⓒπ'`, one arc-minute of a great circle is exactly one
nautical mile, the convention of the navigation references below. The WGS-84
mean radius, `(2a+b)/3`, is 6 371 008.8 m.

**Results and steps.** Each entry computes a few main results, listed first
below. The other variables are intermediate steps: they keep each equation
short enough to be shown on the screen of the solver, and they let you follow
the calculation. A course, for instance, is the direction of a vector whose
North component is `x` and East component is `y`; `180°+(-y)∠(-x)` gives
that direction between 0° and 360°. Solving for all the variables of an
entry, steps included, is the simplest way to use it.

The 41 variables in the Navigation section are:

*Positions, courses and distances*

* `φ1`, `λ1`: Latitude and longitude of the departure point
* `φ2`, `λ2`: Latitude and longitude of the destination
* `φP`, `λP`: Latitude and longitude of the present position
* `φv`, `λv`: Latitude and longitude of the northern vertex, the point of highest latitude of the great circle
* `D`: Great-circle distance from departure to destination (dim.: length, in SI: m)
* `Dv`: Great-circle distance from the departure point to the vertex (dim.: length, in SI: m)
* `TC1`: Initial true course, at departure
* `TC2`: Final true course, on arrival
* `XTD`: Cross-track distance: how far the present position is from the route, positive when right of it (dim.: length, in SI: m)
* `ATD`: Along-track distance: how far along the route the present position is (dim.: length, in SI: m)
* `Rs`: Radius of the spherical earth (dim.: length, in SI: m)
* `TC`: True course, or track: the direction actually followed over the ground (for a ship: course made good)
* `TH`: True heading: the direction the aircraft or ship points to
* `V`: Own speed through the air or the water: true airspeed of an aircraft, speed of a ship (dim.: speed)
* `GS`: Ground speed (for a ship: speed made good) (dim.: speed)
* `WD`: Direction the wind comes **from**. A current setting towards `set` acts as a wind from `set+180°`
* `WS`: Wind speed, or drift of the current (dim.: speed)
* `WCA`: Wind correction angle, `TH-TC`: negative when heading left of the track

*Intermediate steps*

* `θ`: Central angle between departure and destination; `D` is the arc `Rs·θ`
* `θ1P`: Central angle between the departure point and the present position
* `θv`: Central angle between the departure point and the vertex
* `θXT`, `θAT`: Central angles across and along the track
* `Δφ`, `Δλ`: Latitude and longitude differences
* `Δλv`: Longitude difference from the departure point to the vertex
* `hav`: Haversine of the central angle, `SIN(θ/2)²`
* `x1`: North component of the initial course
* `x2`: North component of the final course
* `xP`: North component of the course towards the present position
* `TC1P`: True course from the departure point towards the present position
* `gN`, `gE`: North and East components of the ground speed vector
* `wN`, `wE`: North and East components of the wind, pointing where it comes from
* `aN`, `aE`: North and East components of the own speed vector

* References:
  [1] Ed Williams, *Aviation Formulary V1.47*, https://edwilliams.org/avform147.htm ;
  [2] N. Bowditch, *The American Practical Navigator*, NGA Pub. 9 (2017), chapter 12, *The Sailings* ;
  [3] FAA, *Pilot's Handbook of Aeronautical Knowledge*, FAA-H-8083-25C, chapter 16, *Navigation* ;
  [4] N. Bowditch, *The American Practical Navigator*, NGA Pub. 9 (2024), chapter 10, *Dead Reckoning*, §1008.

#### Great Circle

The great circle is the shortest route between two points of a sphere.

![Great circle route](img/GreatCircleRoute.bmp)

* Main results: the distance `D` between departure `(φ1;λ1)` and destination
  `(φ2;λ2)`, the initial true course `TC1` to steer at departure, and the final
  true course `TC2` on arrival. On a great circle the course changes all along
  the route, so `TC1` and `TC2` differ, except along a meridian or the equator.
* Steps: the central angle `θ` comes from the haversine `hav`, which stays
  accurate for short distances; each course comes from its North component,
  `x1` or `x2`.

* **Example 1**. To calculate: `[D;TC1;TC2]` (Distance; Initial and final true courses) from Los Angeles (LAX, 33°57′N, 118°24′W) to New York (JFK, 40°38′N, 73°47′W) [1]:
```rpl
φ1='33_°+57_arcmin' λ1='-(118_°+24_arcmin)' φ2='40_°+38_arcmin' λ2='-(73_°+47_arcmin)' Rs='(10800_nmi)/Ⓒπ'
@ Expecting [ Δφ=6.68333 33333 3 ° Δλ=44.61666 66667 ° hav=0.09410 47864 82 θ=35.72876 83542 ° D=2 143.72610 125 nmi x1=0.23851 69937 16 TC1=65.89216 65527 ° x2=3.92920 42824 5⁳⁻² TC2=93.85816 38167 ° ]
'ROOT(ⒺGreat Circle;[Δφ;Δλ;hav;θ;D;x1;TC1;x2;TC2];[1_°;1_°;0;1_°;1_nmi;0;1_°;0;1_°])'
```

* **Example 2**. To calculate: `[D;TC1;TC2]` from 22°S, 116°E to 20°S, 31°E [2, §1208, examples 1 and 3]. Note: the final course printed in [2], 287.4°, comes from an arithmetic slip in the book; the formula given there yields 289.35°.
```rpl
φ1=-22_° λ1=116_° φ2=-20_° λ2=31_° Rs='(10800_nmi)/Ⓒπ'
@ Expecting [ Δφ=2 ° Δλ=-85 ° hav=0.39797 05023 5 θ=78.22558 092 ° D=4 693.53485 52 nmi x1=-0.28643 54215 54 TC1=252.98680 2724 ° x2=-0.32437 66098 13 TC2=289.35065 3611 ° ]
'ROOT(ⒺGreat Circle;[Δφ;Δλ;hav;θ;D;x1;TC1;x2;TC2];[1_°;1_°;0;1_°;1_nmi;0;1_°;0;1_°])'
```

#### Great Circle Vertex

The vertex is the point of highest latitude of a great circle. It tells how far
toward the pole a great-circle route goes, which matters in high latitudes, in
ice or in bad weather.

* Main results: the latitude `φv` and longitude `λv` of the vertex, and the
  distance `Dv` from the departure point to it, for a great circle leaving
  `(φ1;λ1)` on the initial true course `TC1`.
* Steps: `φv` follows from Clairaut's relation, `COS(φ)·SIN(TC)` being constant
  along a great circle; `Δλv` is the longitude difference to the vertex.
* The equations give the northern vertex; the southern one lies at `-φv`,
  180° of longitude away.

* To calculate: `[φv;λv;Dv]` (Vertex latitude and longitude; Distance to the vertex) from 28°N, 125°W, initial course 291° [2, §1210, example 1]:
```rpl
φ1=28_° λ1=-125_° TC1=291_° Rs='(10800_nmi)/Ⓒπ'
@ Expecting [ φv=34.48215 17436 ° Δλv=-39.27119 44547 ° λv=-164.27119 4455 ° θv=33.97965 83431 ° Dv=2 038.77950 059 nmi ]
'ROOT(ⒺGreat Circle Vertex;[φv;Δλv;λv;θv;Dv];[1_°;1_°;1_°;1_°;1_nmi])'
```

#### Great Circle Destination

The *direct* problem: where does one arrive after a given distance along a
great circle?

* Main results: the latitude `φ2` and longitude `λ2` reached after a distance
  `D` from `(φ1;λ1)`, on the initial true course `TC1`.
* Steps: `θ` is the distance as an angle, and `Δλ` the change of longitude.

* To calculate: `[φ2;λ2]` (Destination latitude and longitude) 100 nmi from LAX on the initial course from LAX to JFK, 1.150035 radians [1]:
```rpl
φ1='33_°+57_arcmin' λ1='-(118_°+24_arcmin)' TC1=1.150035_r D=100_nmi Rs='(10800_nmi)/Ⓒπ'
@ Expecting [ θ=1.66666 66666 7 ° φ2=34.61697 31196 ° Δλ=1.84860 92394 8 ° λ2=-116.55139 0761 ° ]
'ROOT(ⒺGreat Circle Destination;[θ;φ2;Δλ;λ2];[1_°;1_°;1_°;1_°])'
```

#### Cross Track Error

How far is the present position from the planned route?

![Cross-track distance](img/CrossTrackDistance.bmp)

* Main results: the cross-track distance `XTD` between the present position
  `(φP;λP)` and the great circle leaving `(φ1;λ1)` on the initial course
  `TC1`, positive when right of the route; and the along-track distance `ATD`
  already covered along the route. `TC1` can come from the `Great Circle`
  equations.
* Steps: the distance `θ1P` and course `TC1P` from the departure point to the
  present position, computed as in `Great Circle`; then the angles `θXT` and
  `θAT` across and along the route.

* To calculate: `[XTD;ATD]` (Cross-track and along-track distances) on the route from LAX to JFK (initial course 1.150035 radians), from the present position 34°30′N, 116°30′W [1]:
```rpl
φ1='33_°+57_arcmin' λ1='-(118_°+24_arcmin)' TC1=1.150035_r φP=34.5_° λP=-116.5_° Rs='(10800_nmi)/Ⓒπ'
@ Expecting [ Δφ=0.55 ° Δλ=1.9 ° hav=2.10961 90949 2⁳⁻⁴ θ1P=1.66444 68173 2 ° xP=9.85220 10852 5⁳⁻³ TC1P=70.17227 64696 ° θXT=0.12420 49673 24 ° θAT=1.65980 74133 7 ° XTD=7.45229 80394 5 nmi ATD=99.58844 48023 nmi ]
'ROOT(ⒺCross Track Error;[Δφ;Δλ;hav;θ1P;xP;TC1P;θXT;θAT;XTD;ATD];[1_°;1_°;0;1_°;0;1_°;1_°;1_°;1_nmi;1_nmi])'
```

#### Wind Correction

The wind triangle: what heading to fly, or to steer, to follow a given track?
The aircraft moves through the air, and the air moves over the ground; the
ground speed vector is the sum of the own speed vector and of the wind. The
same triangle serves a ship in a current.

![Wind triangle](img/WindTriangle.bmp)

* Main results: the true heading `TH` and the ground speed `GS` needed to
  follow the true course `TC` at the own speed `V`, with a wind of speed `WS`
  coming from `WD`.
* Steps: the wind correction angle `WCA` between heading and track.
* For a current, give its drift as `WS`, and as `WD` the direction opposite to
  its set: a current setting towards 170° acts as a wind from 350°.

* **Example 1**. To calculate: `[WCA;TH;GS]` (Wind correction angle; True heading; Ground speed) for a true course of 090° at 120 kt, with a wind from 045° at 40 kt. The book finds 14° left, 076° and 88 kt with the flight computer [3, figures 16-21 to 16-23]:
```rpl
TC=90_° V=120_knot WD=45_° WS=40_knot
@ Expecting [ WCA=-13.63302 22254 ° TH=76.36697 77746 ° GS=88.33476 66494 knot ]
'ROOT(ⒺWind Correction;[WCA;TH;GS];[1_°;1_°;1_knot])'
```

* **Example 2**. To calculate: `[WCA;TH;GS]` for the flight from Chickasha to Guthrie, true course 031° at 115 kt, wind from 360° at 10 kt. The book gives 3° left, 028° and 106 kt [3, pages 16-19 and 16-20]:
```rpl
TC=31_° V=115_knot WD=360_° WS=10_knot
@ Expecting [ WCA=-2.56690 27668 6 ° TH=28.43309 72331 ° GS=106.31293 6833 knot ]
'ROOT(ⒺWind Correction;[WCA;TH;GS];[1_°;1_°;1_knot])'
```

* To calculate: `[WCA;TH;GS]` (Course to steer; Speed made good) for a ship at 12 kt which must make good 095°, in a current setting towards 170° at 2.5 kt, that is a wind from 350°. The book gives 083.5° and 12.4 kt [4, example 2]:
```rpl
TC=95_° V=12_knot WD=350_° WS=2.5_knot
@ Expecting [ WCA=-11.60916 12726 ° TH=83.39083 87274 ° GS=12.40156 4643 knot ]
'ROOT(ⒺWind Correction;[WCA;TH;GS];[1_°;1_°;1_knot])'
```

#### Ground Track

Where does a heading lead? The ground track and speed that result from a
heading and a speed through a moving air or water.

* Main results: the true course `TC` actually followed over the ground, and
  the ground speed `GS`, when heading `TH` at the own speed `V` with a wind of
  speed `WS` coming from `WD`.
* Steps: the North and East components `gN` and `gE` of the ground speed, and
  the wind correction angle `WCA`, here the drift to be expected.

* To calculate: `[TC;GS]` (Course and speed made good) for a ship steering 080° at 10 kt in a current setting towards 140° at 2 kt, that is a wind from 320°. The book reads 089° and 11.2 kt on its plot [4, example 1]:
```rpl
TH=80_° V=10_knot WD=320_° WS=2_knot
@ Expecting [ gN=0.20439 28904 31 knot gE=11.13365 27495 knot GS=11.13552 87257 knot TC=88.94827 55646 ° WCA=-8.94827 55646 3 ° ]
'ROOT(ⒺGround Track;[gN;gE;GS;TC;WCA];[1_knot;1_knot;1_knot;1_°;1_°])'
```

#### Wind Finding

What is the wind? A pilot who knows the heading and airspeed, and measures the
track and ground speed (with a GPS, for instance), can deduce the wind. The
same calculation gives the set and drift of a current, the direction of which
is then `WD-180°`.

* Main results: the direction `WD` the wind comes from, and its speed `WS`.
* Steps: the North and East components `wN` and `wE` of the wind.

* To calculate: `[WD;WS]` (Wind direction and speed) from the heading 076.37° and airspeed 120 kt, with a track of 090° and a ground speed of 88.33 kt; this is the first `Wind Correction` example in reverse, and gives back the wind from 045° at 40 kt:
```rpl
TH=76.37_° V=120_knot TC=90_° GS=88.33_knot
@ Expecting [ wN=28.27811 98124 knot wE=28.29052 96673 knot WS=40.00007 66122 knot WD=45.01256 93702 ° ]
'ROOT(ⒺWind Finding;[wN;wE;WS;WD];[1_knot;1_knot;1_knot;1_°])'
```

#### Required Heading & Speed

What heading and own speed are needed to make good both a given track and a
given ground speed, for instance to reach a waypoint at a set time?

* Main results: the true heading `TH` and the own speed `V` that make good the
  true course `TC` at the ground speed `GS`, with a wind of speed `WS` coming
  from `WD`.
* Steps: the North and East components `aN` and `aE` of the own speed vector,
  and the wind correction angle `WCA`.

* To calculate: `[TH;V]` (Course and speed to steer) for a ship which must make good 265° at 15 kt, in a current setting towards 185° at 3 kt, that is a wind from 005°. The book reads 276° and 14.8 kt on its plot [4, example 3]:
```rpl
TC=265_° GS=15_knot WD=5_° WS=3_knot
@ Expecting [ aN=1.68124 79530 6 knot aE=-14.68145 32431 knot V=14.77740 38319 knot TH=276.53277 4288 ° WCA=11.53277 42876 ° ]
'ROOT(ⒺRequired Heading & Speed;[aN;aE;V;TH;WCA];[1_knot;1_knot;1_knot;1_°;1_°])'
```


## Celestial Navigation

The `Celestial Navigation` section finds a position from the altitudes of celestial
bodies. A sextant altitude is first corrected to an observed altitude, then compared
with the altitude computed from an assumed position. The difference, the intercept,
places a line of position.

**Conventions.** Latitudes are positive North, longitudes positive East. Azimuths are
measured clockwise from true North. Angles can be entered in any angular unit.

The Function Library has matching functions, and gives the position of the Sun.

The 23 variables in the Celestial Navigation section are:

* `φA`, `λA`: Latitude and longitude of the assumed position
* `GHA`: Greenwich hour angle of the body
* `δb`: Declination of the body
* `LHA`: Local hour angle of the body
* `Hc`: Computed altitude
* `Zn`: True azimuth of the body
* `xZ`: North component of the azimuth, an intermediate step
* `Ho`: Observed altitude
* `aHo`: Intercept, `Ho-Hc`: the distance of the line of position from the assumed position, positive toward the body (dim.: length, in SI: m)
* `Hs`: Sextant altitude
* `IC`: Index correction of the sextant
* `HE`: Height of eye (dim.: length, in SI: m)
* `Dip`: Dip of the horizon
* `Ha`: Apparent altitude
* `Rfr`: Refraction, for standard air
* `SD`: Semidiameter of the body: positive for the lower limb, negative for the upper limb, zero for a star
* `HP`: Horizontal parallax of the body
* `PA`: Parallax in altitude
* `ZD`: Zenith distance
* `Sdir`: `1` when the body bears South, `-1` when it bears North
* `φM`: Latitude from the meridian altitude
* `Amp`: Amplitude: the angle from East or West of a body on the celestial horizon

**References.**
  [1] N. Bowditch, *The American Practical Navigator*, NGA Pub. 9 (2024), vol. 2, appendix B, and chapter 4, §403;
  [2] US Naval Observatory, *Celestial Navigation Data*, https://aa.usno.navy.mil/data/celnav ;
  [3] G. G. Bennett, *The Calculation of Astronomical Refraction in Marine Navigation*, Journal of Navigation 35 (1982).

#### Sight Reduction

![Position triangle](img/PositionTriangle.bmp)

![Line of position](img/LineOfPosition.bmp)

* Main results: the computed altitude `Hc` and the true azimuth `Zn` of a body from the assumed position `(φA;λA)`, and the intercept `aHo` when an observed altitude `Ho` is known.
* Step: the local hour angle `LHA`, and `xZ`, the North component of the azimuth.

* To calculate: `[Hc;Zn;aHo]` for the Sun on 2 November 2026 at 12:00 UT from Montréal, with an observed altitude of 3.2°. [2] gives 3.138076° and 114.941856°:
```rpl
φA=45.5_° λA=-73.6_° GHA=4.110467_° δb=-14.837829_° Ho=3.2_°
@ Expecting [ LHA=-69.48953 3 ° Hc=3.13807 56645 4 ° xZ=-0.42106 60014 47 Zn=114.94185 6868 ° aHo=3.71546 01273 6 nmi ]
'ROOT(ⒺSight Reduction;[LHA;Hc;xZ;Zn;aHo];[1_°;1_°;0;1_°;1_nmi])'
```

#### Altitude Corrections

![Sextant altitude](img/SextantAltitude.bmp)

* Main result: the observed altitude `Ho` from the sextant altitude `Hs`.
* Steps: the dip `Dip`, 1.76′√h with h in metres [1]; the apparent altitude `Ha`; the refraction `Rfr` [3], not reliable below about 5°; the parallax in altitude `PA`.

* To calculate: `Ho` for the lower limb of the Sun at 45°30′, with an index correction of +2′, from 10 m. These values are computed, not from a published example:
```rpl
HE=10_m Hs=45.5_° IC=2_arcmin HP=0.15_arcmin SD=16_arcmin
@ Expecting [ Dip=5.56560 86819 arcmin Ha=45.44057 31886 ° Rfr=0.97970 86884 83 arcmin PA=0.10524 72998 86 arcmin Ho=45.69266 54988 ° ]
'ROOT(ⒺAltitude Corrections;[Dip;Ha;Rfr;PA;Ho];[1_arcmin;1_°;1_arcmin;1_arcmin;1_°])'
```

#### Meridian Altitude

* Main result: the latitude `φM` when the body is on the meridian.
* Step: the zenith distance `ZD`.

* To calculate: `φM` for a body bearing South at 64.6°, with a declination of 10°N. These values are computed, not from a published example:
```rpl
Ho=64.6_° δb=10_° Sdir=1
@ Expecting [ ZD=25.4 ° φM=35.4 ° ]
'ROOT(ⒺMeridian Altitude;[ZD;φM];[1_°;1_°])'
```

#### Amplitude

* Main result: the amplitude `Amp`, the angle between East or West and a body on the celestial horizon. It compares a compass with the rising or setting Sun. It is the formula of [1, chapter 4] with an altitude of zero.

* To calculate: `Amp` for a declination of 20°, at 45° of latitude. These values are computed, not from a published example:
```rpl
δb=20_° φA=45_°
@ Expecting [ Amp=28.92664 92998 ° ]
'ROOT(ⒺAmplitude;[Amp];[1_°])'
```


## Aeronautics

The `Aeronautics` section gathers the calculations of aircraft operation. Its
first part, [Flight Management](#flight management), holds the pilot's
calculations from the flight manual and the weather: wind components on a
runway, time, speed and distance, fuel, weight and balance, altitudes,
airspeeds, climb and descent, and the decision points of a flight. Its second
part, [Performance](#performance), gives the performance of the aircraft from
its drag polar: lift and drag, stall, turns, glide, climb, range and
endurance, takeoff and landing. Its third part, [Design](#design), gives
the geometry of the wing, its lift slope and its induced drag, the stability
in pitch, the propeller and the first sizing of the airplane.

**Units.** The examples use the units of the FAA handbooks (knot, nmi, gal,
lb, ft, inHg); every equation also accepts SI units.

**Temperatures.** `°C` and `°F` are units with an offset: `20_°C` is
293.15 K. A temperature **difference**, such as the deviation `ΔISA` from
the standard temperature, must therefore be entered in `K` (or in `°R` for
Fahrenheit degrees): 36 °F above standard is `20_K`, while `36_°F` is
275.37 K.

**Standard atmosphere.** The altitude entries use the troposphere of the
standard atmosphere, valid up to 36 089 ft. Wind directions are where the wind
comes **from**, as in [Navigation](#navigation), and the same names are used
for the same quantities: `WD`, `WS`, `GS`, `D`.

The 84 variables in the Flight Management section are:

* `WS`: Wind speed (dim.: speed)
* `WD`: Direction the wind comes **from**
* `RWY`: Runway heading: runway 17 is 170°. Tower and ATIS winds are magnetic,
  like runway headings; METAR and TAF winds are true
* `HW`: Headwind component; negative for a tailwind (dim.: speed)
* `XW`: Crosswind component; positive for a wind from the right (dim.: speed)
* `D`: Distance (dim.: length)
* `GS`: Ground speed (dim.: speed)
* `ETE`: Estimated time en route (dim.: time)
* `FFR`: Fuel flow (dim.: volume/time)
* `Trip`: Fuel for the trip (dim.: volume)
* `TRes`: Reserve time: under VFR in the United States, 30 min by day and
  45 min by night [3] (dim.: time)
* `Rsv`: Reserve fuel (dim.: volume)
* `Taxi`: Fuel for start-up and taxi (dim.: volume)
* `FReq`: Fuel required for the flight (dim.: volume)
* `FOB`: Fuel on board (dim.: volume)
* `Extra`: Fuel on board beyond what is required (dim.: volume)
* `Endur`: Endurance, the flight time with the fuel on board (dim.: time)
* `SpR`: Specific range, the distance flown per unit of fuel
  (dim.: length/volume)
* `Rng`: Range with the fuel on board (dim.: length)
* `ρfuel`: Fuel density: 6 lb/gal for AVGAS, 6.8 lb/gal for Jet A and Jet A-1,
  6.5 lb/gal for Jet B [1, chapter 10] (dim.: mass/volume)
* `Wfuel`: Weight of the fuel on board (dim.: mass)
* `Wt`: Weight of the aircraft (dim.: mass)
* `CG`: Center of gravity, as an arm from the datum, positive aft (dim.: length)
* `Wsh`: Weight shifted (dim.: mass)
* `Dsh`: Distance it is shifted, negative forward (dim.: length)
* `ΔCG`: Change of the center of gravity (dim.: length)
* `CGn`: New center of gravity (dim.: length)
* `Wch`: Weight added, negative when removed (dim.: mass)
* `Arm`: Arm of the weight added or removed (dim.: length)
* `Wn`: New weight of the aircraft (dim.: mass)
* `MAC`: Mean aerodynamic chord (dim.: length)
* `LEMAC`: Arm of the leading edge of the mean aerodynamic chord (dim.: length)
* `PMAC`: Center of gravity in percent of the mean aerodynamic chord
* `QNH`: Altimeter setting (dim.: pressure)
* `Hind`: Indicated altitude, read on the altimeter set to `QNH`; on the ground, the elevation of the field (dim.: length)
* `ΔHp`: Correction from the indicated altitude to the pressure altitude (dim.: length)
* `Hp`: Pressure altitude, the altitude in the standard atmosphere where the pressure is the same (dim.: length)
* `OAT`: Outside air temperature (dim.: temperature)
* `Tstd`: Standard temperature at the pressure altitude (dim.: temperature)
* `ΔISA`: Deviation from the standard temperature, a temperature difference: enter it in K, never in °C or °F (dim.: temperature)
* `θr`: Temperature ratio `Tstd/OAT`
* `Hd`: Density altitude, the altitude in the standard atmosphere where the air density is the same (dim.: length)
* `RH`: Relative humidity, as a fraction: 0.8 for 80 %
* `Tc`: Outside air temperature in °C, as a plain number
* `fe`, `fHp`: Vapor pressure and altitude factors of the humidity correction
* `ΔHd`: Increase of the density altitude due to humidity (dim.: length)
* `Hstn`: Elevation of the altimeter setting station (dim.: length)
* `ΔTA`: Correction from the indicated to the true altitude, negative in cold air (dim.: length)
* `TA`: True altitude, above mean sea level (dim.: length)
* `Tdp`: Dew point (dim.: temperature)
* `Tdc`: Dew point in °C, as a plain number
* `Hcb`: Height of the base of cumulus clouds above the ground (dim.: length)
* `CAS`: Calibrated airspeed (dim.: speed)
* `TAS`: True airspeed (dim.: speed)
* `DRat`: Density ratio, the air density over its sea level standard value
* `qc`: Impact pressure, total minus static pressure (dim.: pressure)
* `Ps`: Static pressure (dim.: pressure)
* `Mach`: Mach number
* `IAT`: Indicated air temperature, read in flight (dim.: temperature)
* `Kr`: Recovery factor of the temperature probe, 0.7 to 1
* `Ti`: Indicated air temperature in K, as a plain number
* `FPA`: Flight path angle, positive in climb, negative in descent
* `Grd`: Gradient, the tangent of the flight path angle
* `GPct`: Gradient in percent
* `Gft`: Gradient in feet per nautical mile
* `VS`: Vertical speed, with the sign of `FPA` (dim.: speed)
* `Hcr`: Cruise altitude (dim.: length)
* `Htgt`: Target altitude, at the end of the descent (dim.: length)
* `ΔH`: Height to lose (dim.: length)
* `DTOD`: Distance of the top of descent from the target (dim.: length)
* `TTOD`: Time from the top of descent to the target (dim.: time)
* `GSO`: Ground speed going on to the destination (dim.: speed)
* `GSH`: Ground speed returning home (dim.: speed)
* `DETP`, `TETP`: Distance and time from departure to the equal time point (dim.: length; time)
* `TPNR`, `DPNR`: Time and distance from departure to the point of no return (dim.: time; length)
* `Tbc`: Time for the bearing of a station to change by `ΔBrg` (dim.: time)
* `ΔBrg`: Change of the bearing of the station
* `TSta`, `DSta`: Time and distance to the station (dim.: time; length)
* `Ptire`: Tire pressure of the main wheels (dim.: pressure)
* `Vhp`: Speed above which dynamic hydroplaning can start (dim.: speed)

* References:
  [1] FAA, *Pilot's Handbook of Aeronautical Knowledge*, FAA-H-8083-25C,
  chapters 10, *Weight and Balance*, 11, *Aircraft Performance*, and 16,
  *Navigation* ;
  [2] Ed Williams, *Aviation Formulary V1.47*, https://edwilliams.org/avform147.htm ;
  [3] 14 CFR 91.151, *Fuel requirements for flight in VFR conditions* ;
  [4] FAA, *Aircraft Weight and Balance Handbook*, FAA-H-8083-1B ;
  [5] FAA, *Pilot's Handbook of Aeronautical Knowledge*, FAA-H-8083-25C,
  chapters 8, *Flight Instruments*, and 12, *Weather Theory* ;
  [6] J. G. Leishman, *Introduction to Aerospace Flight Vehicles*,
  Embry-Riddle Aeronautical University, *Determination of Altitude* and
  *Airspeed* ;
  [7] FAA, *Terminal Procedures Publication*, legend, tables *Rate of Climb*
  and *Rate of Descent* ;
  [8] E. Davenport, *Equal Time Points*, code7700.com.

### Flight Management

The pilot's calculations from the flight manual and the weather, in
seven submenus:
[Runway](#runway),
[Time & Distance](#time & distance),
[Fuel & Endurance](#fuel & endurance),
[Weight & Balance](#weight & balance),
[Altitudes](#altitudes),
[Airspeeds](#airspeeds) and
[Climb & Descent](#climb & descent).

#### Runway

The wind on the runway, and the risk of hydroplaning on a wet one.

Entries: [Headwind & Crosswind](#headwind & crosswind) and [Hydroplaning Speed](#hydroplaning speed).

#### Headwind & Crosswind

The components of the wind along and across a runway, which decide whether a
takeoff or a landing stays within the crosswind the aircraft can handle.

![Runway wind](img/RunwayWind.bmp)

* Main results: the headwind `HW`, negative for a tailwind, and the crosswind
  `XW`, positive for a wind from the right, for a wind of speed `WS` coming
  from `WD` on a runway of heading `RWY`.
* Solved the other way, the entry gives the strongest wind acceptable from a
  given direction for a given crosswind limit.

* **Example 1**. To calculate: `[HW;XW]` (Headwind; Crosswind) for a wind from 060° at 20 kt on runway 03 [2]:
```rpl
WS=20_knot WD=60_° RWY=30_°
@ Expecting [ HW=17.32050 80757 knot XW=10. knot ]
'ROOT(ⒺHeadwind & Crosswind;[HW;XW];[1_knot;1_knot])'
```

* **Example 2**. To calculate: `[HW;XW]` for a wind from 140° at 25 kt on runway 17. The book reads 22 kt and 13 kt on its crosswind chart; the crosswind comes from the left [1, chapter 11, sample problem 10]:
```rpl
WS=25_knot WD=140_° RWY=170_°
@ Expecting [ HW=21.65063 50946 knot XW=-12.5 knot ]
'ROOT(ⒺHeadwind & Crosswind;[HW;XW];[1_knot;1_knot])'
```

* **Example 3**. To calculate: `[WS;HW]` (Strongest wind; its headwind) for a demonstrated crosswind of 15 kt, with the wind 30° off the runway:
```rpl
XW=15_knot WD=30_° RWY=0_°
@ Expecting [ WS=30. knot HW=25.98076 21135 knot ]
'ROOT(ⒺHeadwind & Crosswind;[WS;HW];[10_knot;1_knot])'
```

#### Hydroplaning Speed

On a wet runway, above a speed that depends on the tire pressure, the tires
can ride on a film of water and lose all braking.

* Main result: the speed `Vhp` above which dynamic hydroplaning can start, for
  the tire pressure `Ptire` of the main wheels.

* To calculate: `Vhp` (Hydroplaning speed) for tires inflated to 36 psi. The book gives 54 kt [1, chapter 11]:
```rpl
Ptire=36_psi
@ Expecting Vhp=54. knot
'ROOT(ⒺHydroplaning Speed;Vhp;1_knot)'
```

#### Time & Distance

Time, speed and distance, and the time to a radio station.

Entries: [Time Speed & Distance](#time speed & distance) and [Time & Distance to Station](#time & distance to station).

#### Time Speed & Distance

The distance `D` flown at the ground speed `GS` during the time en route
`ETE`. Solve it for whichever of the three is unknown.

* To calculate: `ETE` (Time en route) for 210 nmi at a ground speed of 140 kt [1, chapter 16]:
```rpl
D=210_nmi GS=140_knot
@ Expecting ETE=1.5 h
'ROOT(ⒺTime Speed & Distance;ETE;1_h)'
```

#### Time & Distance to Station

Flying across a radial, the time for the bearing of a station to change gives
the time to fly to it: the "1 in 60" rule.

* Main results: the time `TSta` and distance `DSta` to the station, when its
  bearing changes by `ΔBrg` in the time `Tbc`, at the ground speed `GS`.

* To calculate: `[TSta;DSta]` (Time; Distance to the station) when the bearing changes by 10° in 2 min, at 120 kt. The book gives 12 min [1, chapter 16]:
```rpl
Tbc=120_s ΔBrg=10_° GS=120_knot
@ Expecting [ TSta=12. min DSta=24. nmi ]
'ROOT(ⒺTime & Distance to Station;[TSta;DSta];[1_min;1_nmi])'
```

#### Fuel & Endurance

The fuel for a flight, how long and how far it lasts, and the points
that decide whether to go on or turn back.

Entries: [Fuel Required](#fuel required), [Endurance & Range](#endurance & range), [Equal Time Point](#equal time point) and [Point of No Return](#point of no return).

#### Fuel Required

The fuel needed for a flight: the trip at the fuel flow `FFR` during `ETE`,
a reserve for the time `TRes`, and the fuel for start-up and taxi.

* Main results: the trip fuel `Trip`, the reserve `Rsv`, the fuel required
  `FReq`, and `Extra`, the fuel on board `FOB` beyond what is required.

* **Example 1**. To calculate: `Trip` (Trip fuel) for 400 nmi at 100 kt, that is 4 h, at 5 gal/h [1, chapter 16]:
```rpl
FFR=5_gal/h ETE=4_h
@ Expecting Trip=20 gal
'ROOT(ⒺFuel Required;Trip;1_gal)'
```

* **Example 2**. To calculate: `[Trip;Rsv;FReq;Extra]` (Trip fuel; Reserve; Fuel required; Extra fuel) for a 30 min flight at 8 gal/h, with the 30 min VFR day reserve, 1 gal for taxi and 38 gal on board [1, chapter 16; 3]:
```rpl
FFR=8_gal/h ETE=0.5_h TRes=0.5_h Taxi=1_gal FOB=38_gal
@ Expecting [ Trip=4. gal Rsv=4. gal FReq=9. gal Extra=29. gal ]
'ROOT(ⒺFuel Required;[Trip;Rsv;FReq;Extra];[1_gal;1_gal;1_gal;1_gal])'
```

#### Endurance & Range

How long, and how far, the fuel on board lasts.

* Main results: the endurance `Endur` at the fuel flow `FFR`, the specific
  range `SpR` at the ground speed `GS`, the range `Rng`, and the weight
  `Wfuel` of the fuel on board for a fuel density `ρfuel`.

* To calculate: `[Endur;SpR;Rng;Wfuel]` (Endurance; Specific range; Range; Fuel weight) with 38 gal of AVGAS at 6.9 gal/h and 116 mph. The book's table gives 5.5 h and 635 mi; the exact values are 5.51 h and 555.1 nmi, that is 638.8 mi [1, chapter 11, sample problem 6]:
```rpl
FOB=38_gal FFR=6.9_gal/h GS=116_mph ρfuel=6_lb/gal
@ Expecting [ Endur=5.50724 63768 1 h SpR=14.60887 59508 nmi/gal Rng=555.13728 613 nmi Wfuel=228 lb ]
'ROOT(ⒺEndurance & Range;[Endur;SpR;Rng;Wfuel];[1_h;1_nmi/gal;1_nmi;1_lb])'
```

#### Equal Time Point

The equal time point is the point of a route from which it takes as long to
go on to the destination as to return: the point that decides whether to
continue or turn back after an engine failure or a medical emergency.

![Equal time point and point of no return](img/EqualTimePoint.bmp)

* Main results: the distance `DETP` and time `TETP` from departure to the
  equal time point, on a route of length `D`, with the ground speeds `GSO`
  going on and `GSH` returning.

* To calculate: `[DETP;TETP]` (Distance; Time to the equal time point) for a crossing of 1 722 nmi, at 502 kt going on and 384 kt returning. The source gives 746 nmi [8]:
```rpl
D=1722_nmi GSO=502_knot GSH=384_knot
@ Expecting [ DETP=746.32957 1106 nmi TETP=1.48671 22930 4 h ]
'ROOT(ⒺEqual Time Point;[DETP;TETP];[1_nmi;1_h])'
```

#### Point of No Return

The point of no return is the farthest point from which the aircraft can
still return to its departure with the fuel on board.

![Equal time point and point of no return](img/EqualTimePoint.bmp)

* Main results: the time `TPNR` and distance `DPNR` from departure to the
  point of no return, for an endurance `Endur`, the usable fuel without the
  reserve, and the ground speeds `GSO` going out and `GSH` returning.

* To calculate: `[TPNR;DPNR]` (Time; Distance to the point of no return) with 5 h of usable fuel, at 120 kt going out and 180 kt returning. Check: 3 h out, then 360 nmi back at 180 kt in 2 h:
```rpl
Endur=5_h GSO=120_knot GSH=180_knot
@ Expecting [ TPNR=3 h DPNR=360. nmi ]
'ROOT(ⒺPoint of No Return;[TPNR;DPNR];[1_h;1_nmi])'
```

#### Weight & Balance

The center of gravity when weights move, are added or removed, and its
position on the mean aerodynamic chord.

Entries: [Weight Shift](#weight shift), [Weight Change](#weight change) and [CG in % MAC](#cg in % mac).

#### Weight Shift

Moving a weight inside the aircraft moves its center of gravity, the weight
of the aircraft staying the same. Arms are measured from the datum, positive
aft.

* Main results: the change `ΔCG` and the new center of gravity `CGn` when a
  weight `Wsh` moves by `Dsh`, negative forward, in an aircraft of weight `Wt`
  whose center of gravity is at `CG`.
* Solved for `Wsh`, the entry gives the weight to move to bring the center of
  gravity back within a limit.

* **Example 1**. To calculate: `[ΔCG;CGn]` (Change of CG; New CG) when 100 lb move from station 30 to station 150, in an aircraft of 8 000 lb with its CG at 77 in [1, chapter 10]:
```rpl
Wsh=100_lb Dsh=120_in Wt=8000_lb CG=77_in
@ Expecting [ ΔCG=1.5 in CGn=78.5 in ]
'ROOT(ⒺWeight Shift;[ΔCG;CGn];[1_in;1_in])'
```

* **Example 2**. To calculate: `[ΔCG;Wsh]` (Change of CG; Weight to move) to bring the CG of a 7 800 lb aircraft from 81.5 in back to its aft limit of 80.5 in, by moving cargo 120 in forward [1, chapter 10]:
```rpl
Dsh=-120_in Wt=7800_lb CG=81.5_in CGn=80.5_in
@ Expecting [ ΔCG=-1. in Wsh=65. lb ]
'ROOT(ⒺWeight Shift;[ΔCG;Wsh];[1_in;1_lb])'
```

#### Weight Change

Adding or removing a weight changes both the weight of the aircraft and its
center of gravity.

* Main results: the new weight `Wn` and the new center of gravity `CGn` when
  a weight `Wch`, negative when removed, is added at the arm `Arm` to an
  aircraft of weight `Wt` whose center of gravity is at `CG`.

* **Example 1**. To calculate: `[Wn;CGn]` (New weight; New CG) when 140 lb are added at station 150 to an aircraft of 6 860 lb with its CG at 80 in [1, chapter 10]:
```rpl
Wt=6860_lb CG=80_in Wch=140_lb Arm=150_in
@ Expecting [ Wn=7 000 lb CGn=81.4 in ]
'ROOT(ⒺWeight Change;[Wn;CGn];[1_lb;1_in])'
```

* **Example 2**. To calculate: `[Wn;CGn]` when 100 lb are removed from station 150 in an aircraft of 6 100 lb with its CG at 80 in. The book rounds the change of CG to 1.2 in, and finds 78.8 in [1, chapter 10]:
```rpl
Wt=6100_lb CG=80_in Wch=-100_lb Arm=150_in
@ Expecting [ Wn=6 000 lb CGn=78.83333 33333 in ]
'ROOT(ⒺWeight Change;[Wn;CGn];[1_lb;1_in])'
```

#### CG in % MAC

Large aircraft give the position of their center of gravity as a percentage
of the mean aerodynamic chord `MAC`, counted from its leading edge `LEMAC`.

![Mean aerodynamic chord](img/MeanAerodynamicChord.bmp)

* Main result: `PMAC`, the center of gravity `CG` in percent of `MAC`.

* **Example 1**. To calculate: `PMAC` (CG in % MAC) for a CG at 161 in, with the leading edge of the MAC at 144 in and a MAC of 62 in. The book gives 27.4 % [4, chapter 3]:
```rpl
CG=161_in LEMAC=144_in MAC=62_in
@ Expecting PMAC=27.41935 48387
'ROOT(ⒺCG in % MAC;PMAC;1)'
```

* **Example 2**. To calculate: `CG` for a CG at 27.4 % of the same MAC. The book writes 160.9 in, cutting off the digits instead of rounding them [4, chapter 3]:
```rpl
PMAC=27.4 LEMAC=144_in MAC=62_in
@ Expecting CG=160.988 in
'ROOT(ⒺCG in % MAC;CG;150_in)'
```

#### Altitudes

Pressure and density altitude, the standard temperature, the cold
temperature correction, and the base of cumulus clouds.

Entries: [Pressure Altitude](#pressure altitude), [ISA Deviation](#isa deviation), [Density Altitude](#density altitude), [Humidity Correction](#humidity correction), [True Altitude](#true altitude) and [Cloud Base](#cloud base).

#### Pressure Altitude

The pressure altitude `Hp` is what the altimeter reads when set to the
standard pressure, 29.92 inHg or 1 013.25 hPa. It is the starting point of
the performance charts, and the flight level above the transition altitude.

* Main results: the correction `ΔHp` and the pressure altitude `Hp` for an
  indicated altitude `Hind` read with the altimeter set to `QNH`. On the
  ground, `Hind` is the elevation of the field.
* The rule of thumb, 1 000 ft per inHg or about 27 ft per hPa, is close to
  this exact formula near sea level.

* **Example 1**. To calculate: `[ΔHp;Hp]` (Correction; Pressure altitude) for a field at 5 883 ft with an altimeter setting of 30.10 inHg. The book finds 5 718 ft [1, chapter 11, sample problem 1]:
```rpl
Hind=5883_ft QNH=30.10_inHg
@ Expecting [ ΔHp=-164.90698 7072 ft Hp=5 718.09301 293 ft ]
'ROOT(ⒺPressure Altitude;[ΔHp;Hp];[1_ft;1_ft])'
```

* **Example 2**. To calculate: `[ΔHp;Hp]` at sea level with an altimeter setting of 28.0 inHg. The table of the book gives +1 824 ft [1, chapter 11, figure 11-3]:
```rpl
Hind=0_ft QNH=28.0_inHg
@ Expecting [ ΔHp=1 824.91706 57 ft Hp=1 824.91706 57 ft ]
'ROOT(ⒺPressure Altitude;[ΔHp;Hp];[1_ft;1_ft])'
```

#### ISA Deviation

The standard temperature `Tstd` at a pressure altitude, and the deviation
`ΔISA` of the outside air temperature `OAT` from it. Performance charts are
often entered with `ΔISA`.

* `ΔISA` is a temperature difference: enter it in `K`, never in `°C` or
  `°F`.

* **Example 1**. To calculate: `[Tstd;OAT]` (Standard temperature; Outside air temperature) at 6 000 ft, 36 °F above standard, that is 20 K. The result, 296.26 K, is 23.11 °C [1, chapter 11, sample problem 7]:
```rpl
Hp=6000_ft ΔISA=20_K
@ Expecting [ Tstd=276.2628 K OAT=296.2628 K ]
'ROOT(ⒺISA Deviation;[Tstd;OAT];[1_K;1_K])'
```

* **Example 2**. To calculate: `[Tstd;ΔISA]` (Standard temperature; Deviation) at sea level with 22 °C [1, chapter 11, sample problem 5]:
```rpl
Hp=0_ft OAT=22_°C
@ Expecting [ Tstd=288.15 K ΔISA=7. K ]
'ROOT(ⒺISA Deviation;[Tstd;ΔISA];[1_K;1_K])'
```

#### Density Altitude

The density altitude `Hd` is the altitude in the standard atmosphere where
the air has the same density. It governs engine power, lift and propeller
thrust: on a hot day at a high field, the aircraft performs as if it were
much higher.

* Main results: the density altitude `Hd` for a pressure altitude `Hp` and an
  outside air temperature `OAT`, with the standard temperature `Tstd` and the
  temperature ratio `θr` as steps. The formula is exact in the troposphere.
* The rule of thumb, `Hd ≈ Hp + 118.6 ft/K·ΔISA` (the FAA rounds it to
  120 ft per °C), is close to it for moderate deviations.

* **Example 1**. To calculate: `[Tstd;θr;Hd]` (Standard temperature; Temperature ratio; Density altitude) at a pressure altitude of 8 000 ft and 18 °C. The source gives 10 145 ft, and 10 236 ft by the rule of thumb [2]:
```rpl
Hp=8000_ft OAT=18_°C
@ Expecting [ Tstd=272.3004 K θr=0.93525 81143 74 Hd=10 144.65994 68 ft ]
'ROOT(ⒺDensity Altitude;[Tstd;θr;Hd];[1_K;1;1_ft])'
```

* **Example 2**. To calculate: `[Tstd;θr;Hd]` at a pressure altitude of 6 300 m and 32 °C. The result, 26 693.5 ft, is 8 136 m, as in the source [6]:
```rpl
Hp=6300_m OAT=32_°C
@ Expecting [ Tstd=247.2 K θr=0.81009 33966 9 Hd=26 693.49310 57 ft ]
'ROOT(ⒺDensity Altitude;[Tstd;θr;Hd];[1_K;1;1_ft])'
```

#### Humidity Correction

Humid air is lighter than dry air: it raises the density altitude. This
empirical correction by Ed Williams gives the increase `ΔHd` to add to the
density altitude computed for dry air.

* Main result: `ΔHd` for a relative humidity `RH`, given as a fraction (0.8
  for 80 %), an outside air temperature `OAT` and a pressure altitude `Hp`.
* Steps: `Tc`, the temperature in °C as a plain number, and the factors `fe`
  and `fHp` of the formula.

* **Example 1**. To calculate: `[Tc;fe;fHp;ΔHd]` (Temperature; Factors; Humidity correction) at sea level, 30 °C and 100 % humidity. The source gives 565 ft [2]:
```rpl
Hp=0_ft OAT=30_°C RH=1
@ Expecting [ Tc=30. fe=6.98538 58062 5 fHp=1. ΔHd=565.12469 7111 ft ]
'ROOT(ⒺHumidity Correction;[Tc;fe;fHp;ΔHd];[1;1;1;1_ft])'
```

* **Example 2**. To calculate: `[Tc;fe;fHp;ΔHd]` at 5 000 ft, 40 °C and 80 % humidity. The source gives 977 ft [2]:
```rpl
Hp=5000_ft OAT=40_°C RH=0.8
@ Expecting [ Tc=40. fe=12.16052 37341 fHp=1.20217 14995 ΔHd=977.38190 267 ft ]
'ROOT(ⒺHumidity Correction;[Tc;fe;fHp;ΔHd];[1;1;1;1_ft])'
```

#### True Altitude

In cold air, the atmosphere is compressed, and the aircraft is lower than its
altimeter shows: a hazard over terrain, which approach procedures correct.
This is the form given by Ed Williams.

* Main results: the correction `ΔTA`, negative in cold air, and the true
  altitude `TA` for an indicated altitude `Hind`, with the altimeter set at a
  station of elevation `Hstn`, a deviation `ΔISA` from the standard
  temperature and an outside air temperature `OAT`, both at the aircraft.

* To calculate: `[ΔTA;TA]` (Correction; True altitude) 1 000 ft above a sea level station where it is −10 °C, that is −11.98 °C and 25 K below standard at the aircraft. The ICAO cold temperature table, rounded up to tens, gives 100 ft [2; 5, chapter 8]:
```rpl
Hind=1000_ft Hstn=0_ft ΔISA=-25_K OAT=-11.98_°C
@ Expecting [ ΔTA=-95.72309 22388 ft TA=904.27690 7761 ft ]
'ROOT(ⒺTrue Altitude;[ΔTA;TA];[1_ft;1_ft])'
```

#### Cloud Base

The base of cumulus clouds, where rising air cools down to its dew point:
the temperature and the dew point converge by about 4.4 °F per 1 000 ft.

* Main result: the height `Hcb` of the cloud base above the ground, for an
  outside air temperature `OAT` and a dew point `Tdp` measured at the ground.
* Steps: `Tc` and `Tdc`, both temperatures in °C as plain numbers.

* To calculate: `[Tc;Tdc;Hcb]` (Temperature; Dew point; Cloud base) for 85 °F and a dew point of 71 °F. The book gives 3 180 ft, cutting off the digits of 14/4.4 [5, chapter 12]:
```rpl
OAT=85_°F Tdp=71_°F
@ Expecting [ Tc=29.44444 44444 Tdc=21.66666 66667 Hcb=3 181.81811 111 ft ]
'ROOT(ⒺCloud Base;[Tc;Tdc;Hcb];[1;1;1_ft])'
```

#### Airspeeds

From the calibrated airspeed to the true airspeed, at low speed and with
the compressibility of the air.

Entries: [True Airspeed](#true airspeed) and [Mach & True Airspeed](#mach & true airspeed).

#### True Airspeed

The true airspeed `TAS` from the calibrated airspeed `CAS`, at low speed
(Mach below 0.3, where the calibrated and equivalent airspeeds are the same).
The airspeed indicator measures the dynamic pressure, which depends on the
air density: the thinner the air, the faster the aircraft for the same
reading.

* Main result: `TAS` for a pressure altitude `Hp` and an outside air
  temperature `OAT`, with the density ratio `DRat` as a step.
* The rule of thumb adds 2 % per 1 000 ft. The correction from indicated to
  calibrated airspeed comes from the table of the flight manual.

* To calculate: `[DRat;TAS]` (Density ratio; True airspeed) at 4 200 ft and 68.4 °F, for a calibrated airspeed of 134.9 kt. The source rounds the density ratio to 0.841, and finds 147.1 kt [6]:
```rpl
Hp=4200_ft OAT=68.4_°F CAS=134.9_knot
@ Expecting [ DRat=0.84200 27064 51 TAS=147.01281 9202 knot ]
'ROOT(ⒺTrue Airspeed;[DRat;TAS];[1;1_knot])'
```

#### Mach & True Airspeed

The Mach number and the true airspeed from the calibrated airspeed, with the
compressibility of the air, as an air data computer does. Above about 200 kt
the low speed formula of True Airspeed is no longer accurate.

* Main results: the Mach number `Mach`, the outside air temperature `OAT` and
  the true airspeed `TAS`, for a calibrated airspeed `CAS`, a pressure
  altitude `Hp` and the indicated air temperature `IAT` read by a probe of
  recovery factor `Kr`.
* Steps: the impact pressure `qc`, the static pressure `Ps`, and `Ti`, the
  indicated temperature in K as a plain number.
* The `Mach Number` equation of the Waves section computes the same Mach
  number from the speed of sound.

* To calculate: `[qc;Ps;Mach;Ti;OAT;TAS]` (Impact pressure; Static pressure; Mach; Temperatures; True airspeed) at 250 kt, 10 000 ft, with an indicated temperature of 2 °C and a recovery factor of 0.8. The source gives Mach 0.4523, −6.72 °C and 287.7 kt [2]:
```rpl
CAS=250_knot Hp=10000_ft IAT=2_°C Kr=0.8
@ Expecting [ qc=104.98222 864 hPa Ps=696.81641 3877 hPa Mach=0.45227 51142 87 Ti=275.15 OAT=266.43015 5408 K TAS=287.67416 9311 knot ]
'ROOT(ⒺMach & True Airspeed;[qc;Ps;Mach;Ti;OAT;TAS];[1_hPa;1_hPa;0.5;1;1_K;1_knot])'
```

#### Climb & Descent

The gradient of a climb or a descent, the vertical speed, and where to
start a descent.

Entries: [Climb & Descent Gradient](#climb & descent gradient) and [Top of Descent](#top of descent).

#### Climb & Descent Gradient

The gradient of a flight path, in its three usual forms, and the vertical
speed that follows it at a given ground speed.

* Main results: the gradient `Grd`, in percent `GPct` and in feet per
  nautical mile `Gft`, and the vertical speed `VS`, for a flight path angle
  `FPA` at a ground speed `GS`.
* `FPA` and `VS` are positive in climb and negative in descent: one entry
  serves both.
* The rules of thumb: a 3° glide path is about 318 ft per nautical mile, and
  its vertical speed about 5 times the ground speed.

* **Example 1**. To calculate: `[Grd;GPct;Gft;VS]` (Gradient; Percent; ft/nmi; Vertical speed) for a 3° climb at 120 kt. The FAA table gives 318 ft/nmi and 637 ft/min [7]:
```rpl
FPA=3_° GS=120_knot
@ Expecting [ Grd=0.05240 77792 83 GPct=5.24077 79283 Gft=318.43571 9498 VS=636.87143 8531 ft/min ]
'ROOT(ⒺClimb & Descent Gradient;[Grd;GPct;Gft;VS];[0.1;1;1;1_ft/min])'
```

* **Example 2**. To calculate: `[Grd;FPA;GPct;VS]` for a departure procedure requiring 200 ft/nmi, at 120 kt. The FAA table gives 3.29 % and 400 ft/min [7]:
```rpl
Gft=200 GS=120_knot
@ Expecting [ Grd=0.03291 57667 15 FPA=1.88525 38508 1 ° GPct=3.29157 66714 6 VS=399.99999 9708 ft/min ]
'ROOT(ⒺClimb & Descent Gradient;[Grd;FPA;GPct;VS];[0.1;1_°;1;1_ft/min])'
```

* **Example 3**. To calculate: `[Grd;GPct;Gft;VS]` for a 3° descent at 90 kt. The FAA table gives 478 ft/min [7]:
```rpl
FPA=-3_° GS=90_knot
@ Expecting [ Grd=-0.05240 77792 83 GPct=-5.24077 79283 Gft=-318.43571 9498 VS=-477.65357 8899 ft/min ]
'ROOT(ⒺClimb & Descent Gradient;[Grd;GPct;Gft;VS];[0.1;1;1;1_ft/min])'
```

#### Top of Descent

Where to start the descent, to reach a target altitude along a given flight
path angle, or at a given vertical speed.

![Top of descent](img/TopOfDescent.bmp)

* Main results: the distance `DTOD` of the top of descent before the target,
  the vertical speed `VS` and the time `TTOD`, for a descent from `Hcr` to
  `Htgt` at a ground speed `GS` along the flight path angle `FPA`, negative
  in descent. Give `VS` instead of `FPA` to descend at a set vertical speed.
* The rule of thumb, 3 nmi per 1 000 ft, corresponds to a 3° path.

* **Example 1**. To calculate: `[Grd;ΔH;DTOD;VS;TTOD]` (Gradient; Height to lose; Distance; Vertical speed; Time) for a descent from 9 500 to 2 000 ft on a 3° path at 120 kt. The rule of thumb gives 22.5 nmi:
```rpl
Hcr=9500_ft Htgt=2000_ft FPA=-3_° GS=120_knot
@ Expecting [ Grd=-0.05240 77792 83 ΔH=7 500 ft DTOD=23.55263 41621 nmi VS=-636.87143 8531 ft/min TTOD=11.77631 7081 min ]
'ROOT(ⒺTop of Descent;[Grd;ΔH;DTOD;VS;TTOD];[0.1;1_ft;1_nmi;1_ft/min;1_min])'
```

* **Example 2**. To calculate: `[Grd;FPA;ΔH;DTOD;TTOD]` for the same descent at 500 ft/min and 150 kt:
```rpl
Hcr=9500_ft Htgt=2000_ft VS=-500_ft/min GS=150_knot
@ Expecting [ Grd=-0.03291 57667 39 FPA=-1.88525 38521 8 ° ΔH=7 500 ft DTOD=37.5 nmi TTOD=15. min ]
'ROOT(ⒺTop of Descent;[Grd;FPA;ΔH;DTOD;TTOD];[0.1;1_°;1_ft;1_nmi;1_min])'
```

### Performance

The aircraft as it is, from its drag polar: lift and drag, stall and load
factor, turns, glide, climb, range and endurance, takeoff and landing, in
seven submenus:
[Lift & Drag](#lift & drag),
[Stall & Load Factor](#stall & load factor),
[Turns](#turns),
[Glide](#glide),
[Climb & Power](#climb & power),
[Range & Endurance](#range & endurance) and
[Takeoff & Landing](#takeoff & landing).

**Mass and weight.** As in [Flight Management](#flight management), `Wt` is
the **mass** of the aircraft, in lb or kg; its weight is the force
`(Wt_lb)·Ⓒg`. Lift, drag and thrust are forces, in lbf or N.

**Air density.** The entries that need the air density `ρa` compute it from
the density ratio `DRat` of [True Airspeed](#true airspeed): `ρa` is
1.225 kg/m³ times `DRat`. Give `DRat=1` for the sea level standard air, the
density at which the flight manual gives its stall speeds; they are then
calibrated airspeeds. Or give `ρa` directly: the `ρ♁StdAtm` function of the
library gives it in the standard atmosphere, for a geometric altitude.

**Coefficients.** The lift and drag coefficients `CL` and `CD` are plain
numbers. The drag polar is parabolic: `CD` is `CD0+Kind·CL²`, the drag at
zero lift plus the drag induced by the lift.

**Sources.** The FAA handbook often rounds its figures, and a few of them are
wrong; the examples give the book value next to the computed one.

The 78 variables in the Performance section are:

* `ρa`: Air density (dim.: mass/volume)
* `qd`: Dynamic pressure, `ρa·TAS²/2` (dim.: pressure)
* `Lift`: Lift (dim.: force)
* `nLF`: Load factor, lift over weight: 1 in level flight
* `Sw`: Wing area (dim.: area)
* `CL`: Lift coefficient
* `bw`: Wingspan (dim.: length)
* `AR`: Aspect ratio of the wing, span squared over area
* `eO`: Oswald efficiency factor, 0.7 to 0.85 for most airplanes
* `Kind`: Induced drag factor of the drag polar
* `CD0`: Drag coefficient at zero lift
* `CD`: Drag coefficient
* `LD`: Lift to drag ratio, also called the glide ratio or finesse
* `Drag`: Drag (dim.: force)
* `LDmax`: Maximum lift to drag ratio
* `CLmd`: Lift coefficient of minimum drag, at `LDmax`
* `Vmd`: Speed of minimum drag (dim.: speed)
* `Vmp`: Speed of minimum power (dim.: speed)
* `Vbrj`: Speed of best range of a jet at constant altitude (dim.: speed)
* `CLmax`: Maximum lift coefficient, for the configuration of flaps and gear
* `Vst`: Stall speed (dim.: speed)
* `φb`: Bank angle
* `Vstn`: Stall speed at the load factor `nLF` (dim.: speed)
* `nlim`: Limit load factor
* `VA`: Maneuvering speed (dim.: speed)
* `Vref`: Reference speed, given for the weight `Wt0` or planned for the
  takeoff or the landing (dim.: speed)
* `Wt0`: Reference weight of the aircraft (dim.: mass)
* `Vadj`: Speed adjusted to the weight `Wt` (dim.: speed)
* `nPU`: Load factor at the bottom of a pull up
* `Rpu`: Radius of the pull up (dim.: length)
* `TRad`: Radius of turn (dim.: length)
* `TRate`: Rate of turn (dim.: angular speed)
* `Ttrn`: Time for a full turn (dim.: time)
* `Hpv`: Pivotal altitude, above the ground (dim.: length)
* `Dgl`: Distance of the glide over the ground (dim.: length)
* `Tgl`: Time of the glide (dim.: time)
* `CLms`: Lift coefficient of minimum sink
* `LDms`: Lift to drag ratio at minimum sink
* `Vms`: Speed of minimum sink (dim.: speed)
* `VSms`: Minimum sink rate, negative (dim.: speed)
* `Preq`: Power required, drag times speed (dim.: power)
* `ηp`: Propeller efficiency, 0.8 to 0.85 in cruise
* `Psh`: Shaft power of the engine (dim.: power)
* `Pav`: Shaft power available (dim.: power)
* `Thr`: Thrust (dim.: force)
* `ROC0`: Rate of climb at sea level (dim.: speed)
* `Habs`: Absolute ceiling, where the rate of climb falls to zero
  (dim.: length)
* `Hsc`: Service ceiling, where the rate of climb falls to 100 ft/min
  (dim.: length)
* `Hini`, `Hfin`: Initial and final altitudes (dim.: length)
* `Tclb`: Time to climb (dim.: time)
* `BSFC`: Brake specific fuel consumption of a piston engine, the mass of
  fuel per unit of energy (dim.: mass/energy)
* `TSFC`: Thrust specific fuel consumption of a jet engine, in `1/h`: the
  value the handbooks give in lb/(lbf·h) (dim.: 1/time)
* `FFm`: Fuel flow, as a mass (dim.: mass/time)
* `Wini`, `Wfin`: Initial and final weights of the aircraft (dim.: mass)
* `Vini`, `Vfin`: Initial and final speeds (dim.: speed)
* `Ebat`: Usable energy of the battery (dim.: energy)
* `ηe`: Efficiency from the battery to the propeller thrust
* `fLO`: Liftoff speed over stall speed, about 1.2
* `fTD`: Touchdown speed over stall speed, about 1.3
* `fav`: Fraction of the liftoff or touchdown speed where the forces are
  averaged, about 0.7
* `μr`: Rolling friction coefficient: 0.02 on a dry paved runway, 0.04 to
  0.06 on short grass, 0.08 to 0.12 on long or wet grass; 0.4 when braking
  on a dry runway
* `VLO`: Liftoff speed (dim.: speed)
* `VTD`: Touchdown speed (dim.: speed)
* `qLO`, `qTD`: Dynamic pressure at `fav·VLO` or `fav·VTD` (dim.: pressure)
* `Rav`: Average resistance, drag plus rolling friction (dim.: force)
* `sLO`: Takeoff ground roll (dim.: length)
* `sLD`: Landing ground roll (dim.: length)
* `s0`: Distance in the reference conditions (dim.: length)
* `sWnd`: Distance corrected for the wind (dim.: length)
* `xW`: Exponent of the weight: 2 for a takeoff, 1 for a landing
* `fW`: Weight factor
* `Vact`: Actual speed, compared to the reference speed `Vref`
  (dim.: speed)
* `fV`: Speed factor
* `sCor`: Distance corrected for weight and speed (dim.: length)

The entries also use `Wt`, `TAS`, `GS`, `DRat`, `FPA`, `VS`, `ΔH`, `HW`,
`Endur`, `Rng` and `Wfuel`, with the same meaning as in Flight Management.

* References:
  [1] FAA, *Pilot's Handbook of Aeronautical Knowledge*, FAA-H-8083-25C,
  chapters 5, *Aerodynamics of Flight*, and 11, *Aircraft Performance* ;
  [2] J. G. Leishman, *Introduction to Aerospace Flight Vehicles*,
  Embry-Riddle Aeronautical University, chapters *Flight Range & Endurance*,
  *Climbing, Ceiling & Gliding*, *Takeoff & Landing Performance*, *Maximum
  Lift, Stalling & Spinning*, *Finite Wing Characteristics*, *Maneuvers &
  Gusts* and *Worked Examples: Airplane Performance* ;
  [3] Ed Williams, *Aviation Formulary V1.47*, https://edwilliams.org/avform147.htm ;
  [4] 14 CFR 23.337, *Limit maneuvering load factors*, before amendment 23-64
  of 2017.

#### Lift & Drag

The lift and the drag of the aircraft from its drag polar, and the speeds that
follow from it.

Entries: [Lift](#lift), [Drag Polar](#drag polar) and [Characteristic Speeds](#characteristic speeds).

#### Lift

The lift equals the weight times the load factor; it is the dynamic pressure
times the wing area times the lift coefficient.

* Main results: the lift coefficient `CL` needed to fly the mass `Wt` at the
  true airspeed `TAS`, with the wing area `Sw`, at the load factor `nLF`, 1 in
  level flight; or the speed for a given `CL`.
* Steps: the air density `ρa` and the dynamic pressure `qd`.
* At the same lift coefficient, twice the speed gives four times the lift.
* The handbook says that at 18 000 ft the air has half the density of sea
  level [1, chapter 5]: it is the pressure that is halved there. The density
  ratio of the standard atmosphere is 0.57.

* **Example 1**. To calculate: `[DRat;qd;Lift;CL]` (Density ratio; Dynamic pressure; Lift; Lift coefficient) for a Cessna 172 of 2 100 lb at 120 kt, in air of 0.00216 slug/ft³, with a wing of 174 ft². The source gives 0.272 [2]:
```rpl
Wt=2100_lb TAS=120_knot ρa=0.00216_slug/ft^3 Sw=174_ft^2 nLF=1
@ Expecting [ DRat=0.90874 95899 83 qd=2 121.23984 487 Pa Lift=2 100. lbf CL=0.27241 86027 28 ]
'ROOT(ⒺLift;[DRat;qd;Lift;CL];[1;1_Pa;1_lbf;0.5])'
```

* **Example 2**. To calculate: `[DRat;qd;Lift;CL]` for an airliner of 16 000 kg at 253 kt, in air of 0.9048 kg/m³, with a wing of 60 m². The source gives 0.341 [2]:
```rpl
Wt=16000_kg TAS=253_knot ρa=0.9048_kg/m^3 Sw=60_m^2 nLF=1
@ Expecting [ DRat=0.73861 22448 98 qd=7 663.73716 447 Pa Lift=35 273.96194 96 lbf CL=0.34123 12570 94 ]
'ROOT(ⒺLift;[DRat;qd;Lift;CL];[1;1_Pa;1_lbf;0.5])'
```

* **Example 3**. To calculate: `[ρa;Lift;qd;TAS]` (Density; Lift; Dynamic pressure; True airspeed) to fly the same Cessna at a lift coefficient of 0.5, at a density ratio of 0.7385:
```rpl
Wt=2100_lb DRat=0.7385 Sw=174_ft^2 nLF=1 CL=0.5
@ Expecting [ ρa=0.90466 25 kg/m↑3 Lift=2 100. lbf qd=1 155.73038 918 Pa TAS=98.25654 49074 knot ]
'ROOT(ⒺLift;[ρa;Lift;qd;TAS];[1_kg/m^3;1_lbf;1_Pa;100_knot])'
```

#### Drag Polar

The parabolic drag polar: the drag coefficient is the drag at zero lift plus
the drag induced by the lift, which decreases with the aspect ratio of the
wing.

![Drag polar](img/DragPolar.bmp)

* Main results: the aspect ratio `AR`, the induced drag factor `Kind`, the
  drag coefficient `CD`, the lift to drag ratio `LD` and the drag `Drag`, for
  a wingspan `bw`, a wing area `Sw`, an Oswald factor `eO`, a drag
  coefficient at zero lift `CD0`, and the lift coefficient `CL` and lift
  `Lift` of the Lift entry.
* Solved the other way, a measured drag gives `CD0`.
* The Drag Force equation of the Forces and Energy section gives the drag
  of any body from its drag coefficient.

* **Example 1**. To calculate: `[AR;Kind;CD;LD;Drag]` (Aspect ratio; Induced drag factor; Drag coefficient; Lift to drag ratio; Drag) for the Cessna 172 of the Lift entry: 36 ft of span, `CD0` 0.02 and an Oswald factor of 0.81. The source gives 7.45, 0.0239 and 11.38, from rounded coefficients [2]:
```rpl
bw=36_ft Sw=174_ft^2 CD0=0.02 eO=0.81 CL=0.272419 Lift=2100_lbf
@ Expecting [ AR=7.44827 58620 7 Kind=0.05276 05549 8 CD=2.39154 72192 2⁳⁻² LD=11.39091 03617 Drag=184.35752 1332 lbf ]
'ROOT(ⒺDrag Polar;[AR;Kind;CD;LD;Drag];[1;0.1;0.1;10;1_lbf])'
```

* **Example 2**. To calculate: `[AR;Kind;LD;CD;CD0]` for an airplane of 2 105 lb that needs 245 lbf of thrust in level flight at a lift coefficient of 0.315, with a wing of 30 ft by 5.25 ft and an Oswald factor of 0.75. The source gives `CD0` 0.0293 [2]:
```rpl
Lift=2105_lbf Drag=245_lbf CL=0.315 bw=30_ft Sw=157.5_ft^2 eO=0.75
@ Expecting [ AR=5.71428 57142 9 Kind=0.07427 23067 76 LD=8.59183 67346 9 CD=0.03666 27078 38 CD0=0.02929 30381 99 ]
'ROOT(ⒺDrag Polar;[AR;Kind;LD;CD;CD0];[1;0.1;10;0.1;0.01])'
```

#### Characteristic Speeds

The speeds that follow from the drag polar.

* Main results: the maximum lift to drag ratio `LDmax`, reached at the lift
  coefficient `CLmd` and the speed of minimum drag `Vmd`; the speed of
  minimum power `Vmp`; the speed of best range of a jet at constant altitude
  `Vbrj`.
* `Vmd` gives the longest glide, the best range of a propeller airplane and
  the longest endurance of a jet. `Vmp` gives the longest endurance of a
  propeller airplane and the minimum sink rate; it is about 76 % of `Vmd`.
* These speeds are true airspeeds; with `DRat=1`, calibrated airspeeds.

* **Example 1**. To calculate: `[ρa;LDmax;CLmd;Vmd;Vmp;Vbrj]` (Density; Maximum lift to drag ratio; Its lift coefficient; Speeds of minimum drag, of minimum power, of best jet range) for an airplane of 2 550 lb with a wing of 174 ft², `CD0` 0.0319 and `Kind` 0.0610515, at sea level. The source gives `Vmp` 58.8 kt, with a density of 0.002378 slug/ft³ [2]:
```rpl
Wt=2550_lb Sw=174_ft^2 CD0=0.0319 Kind=0.0610515 DRat=1
@ Expecting [ ρa=1.225 kg/m↑3 LDmax=11.32991 08712 CLmd=0.72284 83135 81 Vmd=77.38532 25844 knot Vmp=58.80012 96453 knot Vbrj=101.84481 2037 knot ]
'ROOT(ⒺCharacteristic Speeds;[ρa;LDmax;CLmd;Vmd;Vmp;Vbrj];[1_kg/m^3;10;1;100_knot;100_knot;100_knot])'
```

* **Example 2**. To calculate: `[DRat;LDmax;CLmd;Vmd;Vmp;Vbrj]` for a jet of 5 000 lb with a wing of 180 ft², `CD0` 0.018 and `Kind` 0.095, in air of 0.001066 slug/ft³. The source gives 270 kt for the best range [2]:
```rpl
Wt=5000_lb Sw=180_ft^2 CD0=0.018 Kind=0.095 ρa=0.001066_slug/ft^3
@ Expecting [ DRat=0.44848 47513 53 LDmax=12.09127 08352 CLmd=0.43528 57500 66 Vmd=205.00969 5811 knot Vmp=155.77368 2781 knot Vbrj=269.80793 306 knot ]
'ROOT(ⒺCharacteristic Speeds;[DRat;LDmax;CLmd;Vmd;Vmp;Vbrj];[1;10;1;100_knot;100_knot;100_knot])'
```

#### Stall & Load Factor

The stall speed, how it grows with the load factor and changes with the
weight, the maneuvering speed, and the limit load factor.

Entries: [Stall Speed](#stall speed), [Load Factor & Accelerated Stall](#load factor & accelerated stall), [Maneuvering Speed & Weight](#maneuvering speed & weight), [Pull Up](#pull up) and [Limit Load Factor](#limit load factor).

#### Stall Speed

The speed at which the wing reaches its maximum lift coefficient in level
flight.

* Main result: the stall speed `Vst` for the mass `Wt`, the wing area `Sw` and
  the maximum lift coefficient `CLmax` of the configuration of flaps and gear.
* With `DRat=1`, the stall speed is a calibrated airspeed, the one of the
  flight manual; with the density of the day, a true airspeed.

* **Example 1**. To calculate: `[ρa;Vst]` (Density; Stall speed) for an airplane of 20 000 lb with a wing of 340 ft² and a `CLmax` of 1.7, at a density ratio of 0.7385. The source gives 117.6 kt [2]:
```rpl
Wt=20000_lb Sw=340_ft^2 CLmax=1.7 DRat=0.7385
@ Expecting [ ρa=0.90466 25 kg/m↑3 Vst=117.64203 9787 knot ]
'ROOT(ⒺStall Speed;[ρa;Vst];[1_kg/m^3;100_knot])'
```

* **Example 2**. To calculate: `[ρa;Vst]` for an airplane of 5 200 lb with a wing of 160 ft² and a `CLmax` of 2.1 in landing configuration, at sea level. The source gives 67.6 kt [2]:
```rpl
Wt=5200_lb Sw=160_ft^2 CLmax=2.1 DRat=1
@ Expecting [ ρa=1.225 kg/m↑3 Vst=67.61121 65536 knot ]
'ROOT(ⒺStall Speed;[ρa;Vst];[1_kg/m^3;100_knot])'
```

#### Load Factor & Accelerated Stall

In a level turn, the lift must hold up the weight and turn the aircraft: the
load factor grows with the bank angle, and the stall speed with the square
root of the load factor.

* Main results: the load factor `nLF` for the bank angle `φb`, and the stall
  speed `Vstn` at that load factor, from the stall speed `Vst` in level
  flight.
* 60° of bank gives 2 G; a stall speed of 50 kt becomes 100 kt at 4 G.

* **Example 1**. To calculate: `[nLF;Vstn]` (Load factor; Stall speed) at 45° of bank, for a stall speed of 57 kt. The table of the handbook gives 68 kt [1, chapter 11]:
```rpl
φb=45_° Vst=57_knot
@ Expecting [ nLF=1.41421 35623 7 Vstn=67.78480 55552 knot ]
'ROOT(ⒺLoad Factor & Accelerated Stall;[nLF;Vstn];[1;100_knot])'
```

* **Example 2**. To calculate: `[φb;Vstn]` (Bank angle; Stall speed) for a load factor of 3, with a stall speed of 45 kt. The handbook says that a bank of 72° gives 3 G, and that the speed must stay above 75 kt; 72° gives 3.24 G [1, chapter 5]:
```rpl
nLF=3 Vst=45_knot
@ Expecting [ φb=70.52877 93655 ° Vstn=77.94228 63406 knot ]
'ROOT(ⒺLoad Factor & Accelerated Stall;[φb;Vstn];[45_°;100_knot])'
```

#### Maneuvering Speed & Weight

Below the maneuvering speed, the wing stalls before the load factor reaches its
limit. All the speeds flown at a given lift coefficient (stall, maneuvering,
best glide, approach) change with the square root of the weight.

* Main results: the maneuvering speed `VA` for a stall speed `Vst` and a limit
  load factor `nlim`; and the speed `Vadj` at the weight `Wt`, from the speed
  `Vref` given for the weight `Wt0`.
* A lighter aircraft has a lower maneuvering speed.

* **Example 1**. To calculate: `nlim` (Limit load factor) when the maneuvering speed is 1.7 times the stall speed. The handbook says 3 G [1, chapter 5]:
```rpl
Vst=60_knot VA=102_knot
@ Expecting nlim=2.89
'ROOT(ⒺManeuvering Speed & Weight;nlim;3)'
```

* **Example 2**. To calculate: `Vadj` (Adjusted speed) at 2 800 lb, for an approach speed of 70 kt at 2 950 lb. The table of the handbook gives 68 kt [1, chapter 11]:
```rpl
Vref=70_knot Wt=2800_lb Wt0=2950_lb
@ Expecting Vadj=68.19712 20626 knot
'ROOT(ⒺManeuvering Speed & Weight;Vadj;70_knot)'
```

#### Pull Up

At the bottom of a pull up or of a loop, the lift must hold up the weight and
curve the path.

* Main result: the load factor `nPU` for the true airspeed `TAS` and the
  radius `Rpu`.
* At the top of a loop, the weight helps curve the path: the load factor is
  `nPU-2`.

* To calculate: `nPU` (Load factor) at 120 kt, on a radius of 1 000 ft:
```rpl
TAS=120_knot Rpu=1000_ft
@ Expecting nPU=2.27498 13056 9
'ROOT(ⒺPull Up;nPU;2)'
```

#### Limit Load Factor

The limit load factor of the normal category of 14 CFR part 23, before its
rewrite of 2017: the certification of older light airplanes.

* Main result: the limit load factor `nlim` for the maximum weight `Wt`: 3.8,
  or less above 4 118 lb. The utility category requires 4.4, the acrobatic
  category 6.

* To calculate: `nlim` for a maximum weight of 6 000 lb [4]:
```rpl
Wt=6000_lb
@ Expecting nlim=3.6
'ROOT(ⒺLimit Load Factor;nlim;3)'
```

#### Turns

The radius and rate of a level turn, and the pivotal altitude.

Entries: [Level Turn](#level turn) and [Pivotal Altitude](#pivotal altitude).

#### Level Turn

A coordinated turn at constant altitude: the horizontal part of the lift turns
the aircraft.

![Level turn](img/LevelTurn.bmp)

* Main results: the load factor `nLF`, the radius `TRad`, the rate `TRate` and
  the time `Ttrn` of a full turn, for a true airspeed `TAS` and a bank angle
  `φb`. Give `TRate=3_°/s` for the bank of a standard rate turn.
* The radius grows with the square of the speed; the rate falls with it.
* The rules of thumb divide the square of the speed in knots by 11.26 times
  the tangent of the bank [1, chapter 5] or by 11.23 [3], for a radius in
  feet: the exact constant is 11.294, and the radii of the handbook are 0.3 %
  too large.

* **Example 1**. To calculate: `[nLF;TRad;TRate;Ttrn]` (Load factor; Radius; Rate; Time for 360°) at 120 kt and 30° of bank. The handbook gives 2 215 ft, 5.25 °/s and 68.6 s [1, chapter 5]:
```rpl
TAS=120_knot φb=30_°
@ Expecting [ nLF=1.15470 05383 8 TRad=2 208.33240 015 ft TRate=5.25488 18154 °/s Ttrn=68.50772 53203 s ]
'ROOT(ⒺLevel Turn;[nLF;TRad;TRate;Ttrn];[1;1_ft;1_°/s;1_s])'
```

* **Example 2**. To calculate: `[φb;nLF;TRad;Ttrn]` (Bank angle; Load factor; Radius; Time) for a standard rate turn at 100 kt. The source gives 15.4° [3]:
```rpl
TAS=100_knot TRate=3_°/s
@ Expecting [ φb=15.35884 67547 ° nLF=1.03703 68440 1 TRad=3 223.47938 108 ft Ttrn=120 s ]
'ROOT(ⒺLevel Turn;[φb;nLF;TRad;Ttrn];[10_°;1;1_ft;1_s])'
```

#### Pivotal Altitude

The height above the ground at which a point on the ground seems to stay fixed
behind the wingtip, whatever the bank: the eights on pylons are flown there.

* Main result: the pivotal altitude `Hpv` for the ground speed `GS`.

* To calculate: `Hpv` (Pivotal altitude) at a ground speed of 100 kt. The source gives 890 ft [3]:
```rpl
GS=100_knot
@ Expecting Hpv=885.40368 4504 ft
'ROOT(ⒺPivotal Altitude;Hpv;1_ft)'
```

#### Glide

The distance of a glide, and the speed of the least sink rate.

Entries: [Glide Distance](#glide distance) and [Minimum Sink](#minimum sink).

#### Glide Distance

Without engine, the aircraft glides along a path whose slope is the inverse of
its lift to drag ratio: the glide ratio is the lift to drag ratio.

![Glide](img/GlideDistance.bmp)

* Main results: the flight path angle `FPA`, negative, the distance over the
  ground `Dgl`, the vertical speed `VS` and the time `Tgl`, for a height to
  lose `ΔH`, a lift to drag ratio `LD`, a true airspeed `TAS` and a ground
  speed `GS`.
* The longest glide is at `LDmax`, flown at the speed of minimum drag `Vmd`
  of Characteristic Speeds. A headwind shortens it.
* The time is the distance over the ground speed; the time along the path,
  `ΔH` over `VS`, is 0.2 % longer at a glide ratio of 15.

* **Example 1**. To calculate: `[FPA;Dgl;VS;Tgl]` (Flight path angle; Distance; Vertical speed; Time) for Air Transat flight 236, the Airbus A330 that ran out of fuel over the Atlantic on 24 August 2001 and that captain Robert Piché glided to Lajes, in the Azores. The source models it as a glide from 30 000 ft at 195 kt, at a lift to drag ratio of 15, and finds about 74 nmi and 22.8 min [2]:
```rpl
LD=15 ΔH=30000_ft TAS=195_knot GS=195_knot
@ Expecting [ FPA=-3.81407 48342 9 ° Dgl=74.06047 5162 nmi VS=-1 313.57586 727 ft/min Tgl=22.78783 85114 min ]
'ROOT(ⒺGlide Distance;[FPA;Dgl;VS;Tgl];[-3_°;1_nmi;1_ft/min;1_min])'
```

* **Example 2**. To calculate: `[FPA;Dgl;VS;Tgl]` for a glider at a glide ratio of 30, losing 3 400 ft at 50 kt against a headwind of 10 kt:
```rpl
LD=30 ΔH=3400_ft TAS=50_knot GS=40_knot
@ Expecting [ FPA=-1.90915 2433 ° Dgl=13.42963 28294 nmi VS=-168.68729 6563 ft/min Tgl=20.14444 92441 min ]
'ROOT(ⒺGlide Distance;[FPA;Dgl;VS;Tgl];[-3_°;1_nmi;1_ft/min;1_min])'
```

#### Minimum Sink

The speed at which a glider, or an airplane without engine, loses height the
most slowly: it stays longest in the air, but does not go farthest.

* Main results: the lift coefficient `CLms`, the lift to drag ratio `LDms`,
  the speed `Vms` and the sink rate `VSms` at minimum sink, from the drag
  polar `CD0` and `Kind`, the mass `Wt` and the wing area `Sw`.
* The speed of minimum sink is the speed of minimum power of Characteristic
  Speeds.

* To calculate: `[ρa;CLms;LDms;Vms;VSms]` (Density; Lift coefficient; Lift to drag ratio; Speed; Sink rate) for the airplane of 2 550 lb of Characteristic Speeds, engine off, at sea level:
```rpl
Wt=2550_lb Sw=174_ft^2 CD0=0.0319 Kind=0.0610515 DRat=1
@ Expecting [ ρa=1.225 kg/m↑3 CLms=1.25201 00052 9 LDms=9.81199 06370 5 Vms=58.80012 96453 knot VSms=-603.74295 4129 ft/min ]
'ROOT(ⒺMinimum Sink;[ρa;CLms;LDms;Vms;VSms];[1_kg/m^3;1;10;60_knot;-500_ft/min])'
```

#### Climb & Power

The power the aircraft needs, the rate and angle of climb it gets from its
engine, and the time to climb.

Entries: [Power Required](#power required), [Rate & Angle of Climb](#rate & angle of climb) and [Time to Climb & Ceilings](#time to climb & ceilings).

#### Power Required

The power needed to fly is the drag times the speed; the engine must give more,
since the propeller does not turn all of its power into thrust.

* Main results: the power required `Preq` for the drag `Drag` at the true
  airspeed `TAS`, and the shaft power `Psh` with a propeller efficiency `ηp`.
* From 100 to 200 kt, the parasite drag grows four times and its power eight
  times; the induced drag and its power fall to a fourth and to a half
  [1, chapter 11].

* To calculate: `[Preq;Psh]` (Power required; Shaft power) for a Cessna 172 with 183.7 lbf of drag at 120 kt, and a propeller efficiency of 0.85. The source gives 79.6 hp [2]:
```rpl
Drag=183.672_lbf TAS=120_knot ηp=0.85
@ Expecting [ Preq=67.63710 80888 hp Psh=79.57306 83397 hp ]
'ROOT(ⒺPower Required;[Preq;Psh];[1_hp;1_hp])'
```

#### Rate & Angle of Climb

The excess power gives the rate of climb, the excess thrust the angle of
climb.

![Climb speeds](img/ClimbSpeeds.bmp)

* Main results: the vertical speed `VS` from the power available `Pav` of the
  engine, the propeller efficiency `ηp` and the power required `Preq`; and
  the flight path angle `FPA` from the thrust `Thr` and the drag `Drag`.
* The best rate of climb, at the speed Vy, gains the most height in a given
  time; the best angle, at the speed Vx, in a given distance. For a
  propeller airplane, Vy is about the speed of minimum power.
* A climb at 10° needs a thrust equal to the drag plus 17 % of the weight
  [1, chapter 5].

* **Example 1**. To calculate: `VS` (Vertical speed) for an airplane of 2 550 lb with 180 hp at 0.8 of propeller efficiency, needing 46.9 hp at its speed of minimum power. The source gives 1 257 ft/min [2]:
```rpl
Pav=180_hp ηp=0.8 Preq=46.8836_hp Wt=2550_lb
@ Expecting VS=1 256.80047 059 ft/min
'ROOT(ⒺRate & Angle of Climb;VS;1000_ft/min)'
```

* **Example 2**. To calculate: `FPA` (Flight path angle) for an airplane of 2 000 lb with 400 lbf of thrust and 200 lbf of drag:
```rpl
Wt=2000_lb Thr=400_lbf Drag=200_lbf
@ Expecting FPA=5.73917 04772 7 °
'ROOT(ⒺRate & Angle of Climb;FPA;5_°)'
```

#### Time to Climb & Ceilings

When the rate of climb falls linearly with altitude, from `ROC0` at sea level
to zero at the absolute ceiling `Habs`, the time to climb has a closed form.

* Main results: the service ceiling `Hsc`, where the rate of climb is
  100 ft/min, and the time `Tclb` to climb from `Hini` to `Hfin`.
* Two rates of climb read in the flight manual at two altitudes give `ROC0`
  and `Habs`.

* **Example 1**. To calculate: `[Hsc;Tclb]` (Service ceiling; Time to climb) from 1 000 to 9 000 ft, for a rate of climb of 973.5 ft/min at sea level and an absolute ceiling of 20 072 ft. The source gives 11.2 min [2]:
```rpl
ROC0=973.5_ft/min Habs=20072.2_ft Hini=1000_ft Hfin=9000_ft
@ Expecting [ Hsc=18 010.34072 93 ft Tclb=11.21227 34995 min ]
'ROOT(ⒺTime to Climb & Ceilings;[Hsc;Tclb];[1_ft;1_min])'
```

* **Example 2**. To calculate: `Hsc` (Service ceiling) for a rate of climb of 1 235 ft/min at sea level and an absolute ceiling of 14 790 ft. The source gives 13 593 ft [2]:
```rpl
ROC0=1235_ft/min Habs=14790.4_ft
@ Expecting Hsc=13 592.79676 11 ft
'ROOT(ⒺTime to Climb & Ceilings;Hsc;1_ft)'
```

#### Range & Endurance

The fuel flow of piston and jet engines, the Breguet equations for the range
and the endurance, and the range of an electric airplane.

Entries: [Fuel Flow](#fuel flow), [Breguet Range Propeller](#breguet range propeller), [Breguet Endurance Propeller](#breguet endurance propeller), [Breguet Jet](#breguet jet), [Jet Range at Constant Altitude](#jet range at constant altitude) and [Battery Range & Endurance](#battery range & endurance).

#### Fuel Flow

The fuel flow from the specific consumption of the engine, and the endurance
of the fuel on board.

* Main results: the fuel flow `FFm`, as a mass, of a piston engine from its
  specific consumption `BSFC` and its shaft power `Psh`, or of a jet engine
  from its specific consumption `TSFC` and its thrust `Thr`; and the endurance
  `Endur` of the fuel `Wfuel`.
* `TSFC` is entered in `1/h`: the 0.5 lb/(lbf·h) of the handbooks is
  `0.5_h^-1`.
* The Endurance & Range entry of Flight Management works with a volume of
  fuel; `ρfuel` converts.

* **Example 1**. To calculate: `[FFm;Endur]` (Fuel flow; Endurance) for a Cessna 172 using 79.6 hp at 0.45 lb/(hp·h), with 48 lb of fuel. The source gives 35.8 lb/h and 1.34 h [2]:
```rpl
BSFC=0.45_lb/(hp*h) Psh=79.573_hp Wfuel=48_lb
@ Expecting [ FFm=35.80785 lb/h Endur=1.34048 81890 4 h ]
'ROOT(ⒺFuel Flow;[FFm;Endur];[1_lb/h;1_h])'
```

* **Example 2**. To calculate: `FFm` for a jet with 1 374 lbf of thrust at 0.5 lb/(lbf·h). The source gives 687 lb/h [2]:
```rpl
TSFC=0.5_h^-1 Thr=1373.97_lbf
@ Expecting FFm=686.985 lb/h
'ROOT(ⒺFuel Flow;FFm;1_lb/h)'
```

#### Breguet Range Propeller

The range of a propeller airplane that flies at its best lift to drag ratio
while it burns its fuel.

* Main result: the range `Rng` from the propeller efficiency `ηp`, the lift to
  drag ratio `LD`, the specific consumption `BSFC`, and the initial and final
  weights `Wini` and `Wfin`.
* One source finds 170 nmi for a Cessna 172 where the formula gives 162, and
  160.9 nmi by the hourly consumption [2].

* To calculate: `Rng` (Range) for an airplane of the class of the Cessna 182, from 2 890 to 2 620 lb, with a lift to drag ratio of 13.6, a propeller efficiency of 0.8 and 0.45 lb/(hp·h). The source gives 889 statute miles, or 772.5 nmi [2]:
```rpl
ηp=0.8 LD=13.6 Wini=2890_lb Wfin=2620_lb BSFC=0.45_lb/(hp*h)
@ Expecting Rng=772.76186 4125 nmi
'ROOT(ⒺBreguet Range Propeller;Rng;1_nmi)'
```

#### Breguet Endurance Propeller

The endurance of a propeller airplane flown at a constant lift coefficient:
the speed falls with the square root of the weight as the fuel burns.

* Main results: the final speed `Vfin` and the endurance `Endur`, from the
  initial speed `Vini`, the lift to drag ratio `LD` at that lift coefficient,
  the propeller efficiency `ηp`, the specific consumption `BSFC`, and the
  weights `Wini` and `Wfin`.
* For the longest endurance, start at the speed of minimum power `Vmp`, with
  the lift to drag ratio `LDms` of Minimum Sink.

* To calculate: `[Vfin;Endur]` (Final speed; Endurance) for the same airplane, from 117.3 ft/s at a lift to drag ratio of 11.79. The source gives 9.9 h [2]:
```rpl
Vini=117.309_ft/s ηp=0.8 LD=11.7865 Wini=2890_lb Wfin=2620_lb BSFC=0.45_lb/(hp*h)
@ Expecting [ Vfin=66.17737 52512 knot Endur=9.87589 53051 2 h ]
'ROOT(ⒺBreguet Endurance Propeller;[Vfin;Endur];[1_knot;1_h])'
```

#### Breguet Jet

The endurance of a jet, and its range in a cruise climb: at constant speed and
lift coefficient, the jet climbs as it gets lighter.

* Main results: the endurance `Endur` from the lift to drag ratio `LD`, the
  specific consumption `TSFC` and the weights `Wini` and `Wfin`; and the range
  `Rng` at the true airspeed `TAS`.

* **Example 1**. To calculate: `Endur` (Endurance) for a business jet from 18 815 to 13 215 lb, with a lift to drag ratio of 16.85 and 0.6 lb/(lbf·h). The source gives 9.9 h [2]:
```rpl
LD=16.85 Wini=18815_lb Wfin=13215_lb TSFC=0.6_h^-1
@ Expecting Endur=9.92189 43507 h
'ROOT(ⒺBreguet Jet;Endur;1_h)'
```

* **Example 2**. To calculate: `[Endur;Rng]` (Endurance; Range) in a cruise climb for the jet of Jet Range at Constant Altitude, at 269.8 kt, from 5 000 to 4 000 lb. At constant altitude it flies 596.5 nmi:
```rpl
LD=10.4713 Wini=5000_lb Wfin=4000_lb TSFC=1_h^-1 TAS=269.808_knot
@ Expecting [ Endur=2.33660 30688 8 h Rng=630.43420 0807 nmi ]
'ROOT(ⒺBreguet Jet;[Endur;Rng];[1_h;1_nmi])'
```

#### Jet Range at Constant Altitude

The range of a jet that keeps its altitude and its lift coefficient: it must
slow down as it gets lighter.

* Main results: the final speed `Vfin` and the range `Rng`, from the initial
  speed `Vini`, the lift to drag ratio `LD`, the specific consumption `TSFC`
  and the weights `Wini` and `Wfin`.
* For the best range, start at the speed `Vbrj` of Characteristic Speeds.
* One source finds that drop tanks add 10.4 % to the range, where its own
  figures give 9.8 % [2].

* To calculate: `[Vfin;Rng]` (Final speed; Range) for a jet of 5 000 lb that burns 1 000 lb of fuel from 269.8 kt, with a lift to drag ratio of 10.47 and 1 lb/(lbf·h). The source gives 596 nmi [2]:
```rpl
Vini=269.808_knot LD=10.4713 Wini=5000_lb Wfin=4000_lb TSFC=1_h^-1
@ Expecting [ Vfin=241.32361 1549 knot Rng=596.53715 3568 nmi ]
'ROOT(ⒺJet Range at Constant Altitude;[Vfin;Rng];[1_knot;1_nmi])'
```

#### Battery Range & Endurance

An electric airplane does not get lighter as it flies: its range and its
endurance follow from the energy of its battery.

* Main results: the endurance `Endur` from the usable energy `Ebat`, the
  efficiency `ηe` from the battery to the thrust, and the power required
  `Preq`; and the range `Rng` from the lift to drag ratio `LD` and the mass
  `Wt`.
* The efficiency `ηe` is the product of the efficiencies of the battery, the
  motor and the propeller, about 0.95, 0.95 and 0.8.
* Enter the energy in `kW*h`.

* To calculate: `[Endur;Rng]` (Endurance; Range) for an electric airplane of 1 300 kg with 60 kWh, an efficiency of 0.75, a lift to drag ratio of 15, needing 40 hp at 68 kt:
```rpl
Ebat=60_(kW*h) ηe=0.75 Preq=40_hp LD=15 Wt=1300_kg
@ Expecting [ Endur=1.50864 98507 9 h Rng=102.92035 2116 nmi ]
'ROOT(ⒺBattery Range & Endurance;[Endur;Rng];[1_h;1_nmi])'
```

#### Takeoff & Landing

The ground roll at takeoff and landing, and how the wind, the weight and the
speed change the distances of the flight manual.

Entries: [Takeoff Ground Roll](#takeoff ground roll), [Landing Ground Roll](#landing ground roll), [Wind on Runway Distances](#wind on runway distances) and [Weight & Speed Corrections](#weight & speed corrections).

#### Takeoff Ground Roll

An estimate of the ground roll to liftoff, with the forces averaged at 70 % of
the liftoff speed.

![Takeoff roll](img/TakeoffRoll.bmp)

* Main results: the stall speed `Vst`, the liftoff speed `VLO`, the average
  resistance `Rav` and the ground roll `sLO`, for the mass `Wt`, the wing area
  `Sw`, the `CLmax` in takeoff configuration, the thrust `Thr`, the
  coefficients `CL` and `CD` during the roll, and the rolling friction `μr`.
* `fLO` is usually 1.2, `fav` 0.7.

* To calculate: `[ρa;Vst;VLO;qLO;Rav;sLO]` (Density; Stall speed; Liftoff speed; Dynamic pressure; Resistance; Ground roll) for an airplane of 6 600 lb with 1 200 lbf of thrust, a wing of 160 ft², a `CLmax` of 1.6, rolling at a `CL` of 0.4 and a `CD` of 0.0388 on a dry runway. The source finds 3 247 ft, with the stall speed of 6 000 lb instead of 6 600 [2]:
```rpl
Wt=6600_lb Thr=1200_lbf Sw=160_ft^2 CLmax=1.6 CD=0.0388 CL=0.4 μr=0.02 DRat=1 fLO=1.2 fav=0.7
@ Expecting [ ρa=1.225 kg/m↑3 Vst=87.26472 05797 knot VLO=104.71766 4696 knot qLO=871.00176 1176 Pa Rav=221.64648 lbf sLO=3 274.90985 284 ft ]
'ROOT(ⒺTakeoff Ground Roll;[ρa;Vst;VLO;qLO;Rav;sLO];[1_kg/m^3;1_knot;1_knot;1_Pa;1_lbf;1_ft])'
```

#### Landing Ground Roll

An estimate of the ground roll from touchdown to stop, with the brakes and
the forces averaged at 70 % of the touchdown speed.

* Main results: the stall speed `Vst`, the touchdown speed `VTD`, the average
  resistance `Rav` and the ground roll `sLD`, for the mass `Wt`, the wing area
  `Sw`, the `CLmax` in landing configuration, the coefficients `CL` and `CD`
  during the roll, and the braking friction `μr`.
* `fTD` is usually 1.3, `fav` 0.7. Spoilers bring `CL` near zero and put the
  weight on the wheels.

* To calculate: `[ρa;Vst;VTD;qTD;Rav;sLD]` (Density; Stall speed; Touchdown speed; Dynamic pressure; Resistance; Ground roll) for an airplane of 5 200 lb with a wing of 160 ft², a `CLmax` of 2.1, spoilers out, braking at 0.4. The source gives 814.6 ft [2]:
```rpl
Wt=5200_lb Sw=160_ft^2 CLmax=2.1 CD=0.05 CL=0 μr=0.4 DRat=1 fTD=1.3 fav=0.7
@ Expecting [ ρa=1.225 kg/m↑3 Vst=67.61121 65536 knot VTD=87.89458 15196 knot qTD=613.62541 9049 Pa Rav=2 182.52666 667 lbf sLD=814.85309 5344 ft ]
'ROOT(ⒺLanding Ground Roll;[ρa;Vst;VTD;qTD;Rav;sLD];[1_kg/m^3;1_knot;1_knot;1_Pa;1_lbf;1_ft])'
```

#### Wind on Runway Distances

A headwind shortens the takeoff and landing distances, a tailwind lengthens
them more.

* Main result: the distance `sWnd` for the headwind `HW` of Headwind &
  Crosswind, negative for a tailwind, from the distance `s0` without wind
  and the liftoff or touchdown speed `Vref`.
* A headwind of 10 % of the speed shortens the distance by 19 %, a tailwind of
  10 % lengthens it by 21 % [1, chapter 11].

* To calculate: `sWnd` (Distance with wind) for a distance of 1 000 ft without wind and a tailwind of 10 kt, at a touchdown speed of 100 kt. The handbook says that 10 kt of tailwind add about 21 % [1, chapter 11], which holds at 100 kt:
```rpl
s0=1000_ft HW=-10_knot Vref=100_knot
@ Expecting sWnd=1 210 ft
'ROOT(ⒺWind on Runway Distances;sWnd;1_ft)'
```

#### Weight & Speed Corrections

The takeoff distance grows with the square of the weight, the landing distance
in proportion to it, and both with the square of the speed.

* Main results: the weight factor `fW`, the speed factor `fV` and the
  distance `sCor`, from the distance `s0` of the flight manual at the weight
  `Wt0` and the speed `Vref`, for the weight `Wt` and the speed `Vact`.
* Give `xW=2` for a takeoff, `xW=1` for a landing.
* 10 % more weight at takeoff means 21 % more distance [1, chapter 11].

* To calculate: `[fW;fV;sCor]` (Weight factor; Speed factor; Distance) for a landing of 1 600 ft at 70 kt, flown at 80 kt. The handbook counts 20 % more, 1 920 ft [1, chapter 11]:
```rpl
s0=1600_ft Wt=2400_lb Wt0=2400_lb xW=1 Vact=80_knot Vref=70_knot
@ Expecting [ fW=1 fV=1.30612 24489 8 sCor=2 089.79591 837 ft ]
'ROOT(ⒺWeight & Speed Corrections;[fW;fV;sCor];[1;1;1_ft])'
```

### Design

The aircraft as it is designed: the geometry of its wing, the lift and the
induced drag that follow from it, its stability in pitch, its propeller and
its first sizing, in five submenus:
[Wing Geometry](#wing geometry),
[Airfoil & Wing](#airfoil & wing),
[Stability](#stability),
[Propeller](#propeller) and
[Sizing](#sizing).

**Lengths.** The lengths are in ft in the equations, as the wingspan `bw` and
the wing area `Sw` of [Performance](#performance); the examples of the source
in metres are entered in m, and DB48x converts.

**Lift slopes and angles.** The lift slopes `Clαs` and `CLα` are per radian:
2π in theory. The angles are in degrees; an equation that multiplies a slope by
an angle divides the angle by `(1_r)`.

**Rotation.** The rotation `nrot` is in rpm, a unit of angle per time; the
propeller equations divide it by `(1_turn)`.

**Upper and lower case.** DB48x does not tell an upper case letter from a lower
case one in a variable name: `CL` and `Cl` would be the same variable, and so
would `CLα` and `Clα`. The lift slope of the airfoil is therefore `Clαs`, for
*section*, and its lift coefficient `Cls`.

The 103 variables in the Design section are:

* `λt`: Taper ratio, tip chord over root chord
* `Croot`: Root chord; for an elliptical wing, the chord at the center line
  (dim.: length)
* `Ctip`: Tip chord (dim.: length)
* `cgeo`: Mean geometric chord, wing area over wingspan (dim.: length)
* `MAC`: Mean aerodynamic chord, as in [CG in % MAC](#cg in % mac)
  (dim.: length)
* `yMAC`: Spanwise station of the mean aerodynamic chord, from the center
  line (dim.: length)
* `xMAC`: Distance of the leading edge of the mean aerodynamic chord behind
  the leading edge at the root (dim.: length)
* `ΛLE`: Sweep angle of the leading edge
* `Λm`, `Λn`: Sweep of the chord lines at the fractions `xcm` and `xcn` of the
  chord
* `xcm`, `xcn`: Positions of these two chord lines, in fraction of the chord
  from the leading edge: 0 for the leading edge, 0.25 for the quarter chord
* `Mnrm`: Mach number normal to the wing
* `xfl`: Hinge position of the flap, in fraction of the chord
* `ηf`: Deflection of the flap
* `θf`: Hinge angle of thin airfoil theory
* `ΔCl`, `ΔCm4`: Changes of lift and moment due to the flap
* `τf`: Flap efficiency, the change of the zero lift angle per degree of flap
* `Clα0`, `ClαM`: Lift slopes of the airfoil at low speed and at the Mach number
* `Cp0`, `CpM`: Pressure coefficients at low speed and at the Mach number
* `βpg`: Compressibility factor, √(1−Mach²)
* `hwl`: Height of the winglet (dim.: length)
* `ηwl`: Winglet height over half the span
* `φwl`: Cant of the winglet from the vertical
* `Kwl`: Factor of the linear estimate of the winglets
* `ARef`, `ARlin`: Effective aspect ratio, and its linear estimate
* `ωph`: Angular frequency of the phugoid (dim.: angular speed)
* `Tphg`: Period of the phugoid (dim.: time)
* `ζph`: Damping ratio of the phugoid
* `Clαs`: Lift slope of the airfoil, per radian: 2π in thin airfoil theory,
  about 6 for real airfoils
* `Cls`: Lift coefficient of the airfoil
* `Cm4`, `CmLE`: Moment coefficients of the airfoil about the quarter chord and
  the leading edge
* `xcps`: Center of pressure of the airfoil, in fraction of the chord
* `CLα`: Lift slope of the wing, per radian
* `δsp`: Span efficiency penalty of the lift distribution: 0 for an
  elliptical distribution, 0.05 to 0.15 for most wings
* `αw`: Angle of attack of the wing
* `α0`: Angle of attack at zero lift, negative for a cambered airfoil
* `αi`: Induced angle of attack
* `CDi`: Induced drag coefficient
* `Dk2`: Growth of the profile drag of the wing with the square of the lift
  coefficient
* `SHT`, `SVT`: Areas of the horizontal and vertical tails (dim.: area)
* `lH`, `lV`: Lever arms of the horizontal and vertical tails
  (dim.: length)
* `VHT`, `VVT`: Horizontal and vertical tail volume coefficients
* `KT`: Tail factor, the share of the tail in the lift slope of the
  airplane
* `dεdα`: Downwash gradient at the tail, about 0.1 to 0.5
* `CLαw`, `CLαt`: Lift slopes of the wing and of the horizontal tail,
  per radian
* `xacw`: Aerodynamic center of the wing, about 0.25 of the MAC
* `xnp`: Neutral point, in fraction of the MAC
* `xcg`: Center of gravity, in fraction of the MAC
* `SMarg`: Static margin, in fraction of the MAC, typically 0.05 to 0.15
* `Cmα`: Pitch stiffness, slope of the pitching moment coefficient, per
  radian
* `Cm0`: Pitching moment coefficient at zero lift
* `αtr`: Trim angle of attack, from zero lift
* `Cmac`: Pitching moment coefficient of the wing about its aerodynamic
  center
* `CLw`, `CLt`: Lift coefficients of the wing and of the horizontal tail
* `ηt`: Tail efficiency, the dynamic pressure at the tail over that of the
  free stream
* `nrot`: Rotation of the propeller (dim.: angular speed)
* `Dprop`: Diameter of the propeller (dim.: length)
* `Jadv`: Advance ratio, the distance flown per turn in diameters
* `CTp`, `CPp`, `CQp`: Thrust, power and torque coefficients of the propeller
* `CSp`: Speed-power coefficient of the propeller
* `Qsh`: Torque on the shaft (dim.: force·length)
* `Vtip`: Rotational speed of the blade tip (dim.: speed)
* `Vhel`: Helical speed of the blade tip (dim.: speed)
* `Mhel`: Helical Mach number of the blade tip
* `asnd`: Speed of sound (dim.: speed)
* `Adisk`: Area of the propeller disk (dim.: area)
* `vind`: Induced velocity at the disk (dim.: speed)
* `ηi`: Ideal efficiency, the upper limit of `ηp`
* `Vwake`: Speed of the wake far behind the disk (dim.: speed)
* `WoS`: Wing loading, weight over wing area (dim.: pressure)
* `TWr`: Thrust to weight ratio of a flight case
* `TWsl`: The same ratio brought back to the takeoff weight and thrust
* `βW`, `βT`: Weight and thrust of the flight case over those at takeoff
* `PWr`: Shaft power per unit of mass (dim.: power/mass)
* `dVdt`: Acceleration along the flight path (dim.: acceleration)
* `RavW`: Average resistance on the runway over the weight
* `kneg`: Negative load factor over the limit load factor
* `nneg`: Negative limit load factor
* `kVC`, `kVD`: Factors of the design cruising and dive speeds
* `VCmin`, `VDmin`: Lowest design cruising and dive speeds (dim.: speed)
* `CLmxn`: Most negative lift coefficient
* `Vsn`: Speed where the negative stall reaches `nneg` (dim.: speed)
* `μgst`: Airplane mass ratio in a gust
* `Kgust`: Gust alleviation factor
* `Ude`: Derived gust velocity (dim.: speed)
* `EAS`: Equivalent airspeed (dim.: speed)
* `ngst`: Load factor in an upward gust

The entries also use `Sw`, `bw`, `AR`, `CL`, `eO`, `Kind`, `CD0`, `qd`, `nLF`,
`Vst`, `CLmax`, `nlim`, `fLO`, `sLO`, `fTD`, `sLD`, `Thr`, `Psh`, `ηp`, `LD` and
`ρa`, with the same meaning as in Performance, and `Wt`, `VS`, `PMAC`, `TAS` and
`Mach` as in
Flight Management.

* References:
  [1] J. G. Leishman, *Introduction to Aerospace Flight Vehicles*,
  Embry-Riddle Aeronautical University, chapters *Wing Shapes &
  Nomenclature*, *Finite Wing Characteristics*, *Lifting Line Theory* and
  *Airfoil Characteristics*, *Classic Airfoil Theory*,
  *Worked Examples: Airfoils & Wings*, *Aircraft Stability & Control*,
  *Propellers*, *Worked Examples: Propulsion*, *Principles of Aerospace Design*,
  *Maneuvers & Gusts* and *Takeoff & Landing Performance* ;
  [2] 14 CFR 23.333, 23.335, 23.337 and 23.341, before amendment 23-64 of 2017 ;
  [3] K. G. Pratt and W. G. Walker, *A revised gust-load formula and a
  re-evaluation of V-G data taken on civil transport airplanes from 1933 to 1950*,
  NACA Report 1206, 1954 ;
  [4] E. C. Polhamus, *A simple method of estimating the subsonic lift and damping
  in roll of sweptback wings*, NACA Technical Note 1862, 1949.

#### Wing Geometry

The area, aspect ratio and mean chords of a trapezoidal or an elliptical wing.

Entries: [Trapezoidal Wing](#trapezoidal wing), [Elliptical Wing](#elliptical wing) and [Sweep Conversion & Normal Mach](#sweep conversion & normal mach).

#### Trapezoidal Wing

A wing whose chord decreases linearly from the root to the tip.

![Trapezoidal wing](img/TrapezoidalWing.bmp)

* Main results: the taper ratio `λt`, the wing area `Sw`, the aspect ratio
  `AR`, the mean geometric chord `cgeo`, the mean aerodynamic chord `MAC`, its
  spanwise station `yMAC` and the position `xMAC` of its leading edge, from the
  wingspan `bw`, the chords `Croot` and `Ctip`, and the sweep `ΛLE` of the
  leading edge.
* `yMAC` is both the centroid of the area of the half wing and the station
  where the chord equals `MAC`. It is not the station where the chord equals
  `cgeo`, which lies at mid span for a taper ratio of 0.5.
* The weight and balance of the aircraft is given in percent of `MAC`, from
  the leading edge of the mean aerodynamic chord: it lies `xMAC` behind the
  leading edge at the root.

* To calculate: `[λt;Sw;AR;cgeo;MAC;yMAC;xMAC]` (Taper ratio; Area; Aspect ratio; Geometric and aerodynamic mean chords; Station and position of the MAC) for a glider wing of 15 m, with chords of 1 m and 0.5 m, its leading edge swept by 5°. The source gives 11.25 m², 20 and 0.778 m, without the sweep [1]:
```rpl
bw=15_m Croot=1_m Ctip=0.5_m ΛLE=5_°
@ Expecting [ λt=0.5 Sw=11.25 m↑2 AR=20. cgeo=0.75 m MAC=0.77777 77777 78 m yMAC=3.33333 33333 3 m xMAC=0.29162 88784 2 m ]
'ROOT(ⒺTrapezoidal Wing;[λt;Sw;AR;cgeo;MAC;yMAC;xMAC];[0.5;1_m^2;10;1_m;1_m;1_m;1_m])'
```

* To calculate: `[λt;Sw;AR;cgeo;MAC;yMAC;xMAC]` for a flying wing of 235 ft, with chords of 35 ft and 12.25 ft. The source gives 5 552 ft² and 9.95 [1]:
```rpl
bw=235_ft Croot=35_ft Ctip=12.25_ft ΛLE=0_°
@ Expecting [ λt=0.35 Sw=5 551.875 ft↑2 AR=9.94708 99470 9 cgeo=23.625 ft MAC=25.45061 7284 ft yMAC=49.32098 76543 ft xMAC=0. ft ]
'ROOT(ⒺTrapezoidal Wing;[λt;Sw;AR;cgeo;MAC;yMAC;xMAC];[0.5;1_ft^2;10;1_ft;1_ft;1_ft;1_ft])'
```

* To calculate: `[λt;bw;Sw;cgeo;MAC;yMAC;xMAC]` (Taper ratio; Wingspan; Area; Mean chords; Station and position of the MAC) the other way: the wing of aspect ratio 12 whose chord decreases from 1 m to 0.84 m. The source gives 11.04 m and 10.16 m² [1]:
```rpl
AR=12 Croot=1_m Ctip=0.84_m ΛLE=0_°
@ Expecting [ λt=0.84 bw=11.04 m Sw=10.1568 m↑2 cgeo=0.92 m MAC=0.92231 88405 8 m yMAC=2.68 m xMAC=0. m ]
'ROOT(ⒺTrapezoidal Wing;[λt;bw;Sw;cgeo;MAC;yMAC;xMAC];[0.5;10_m;10_m^2;1_m;1_m;1_m;1_m])'
```

#### Elliptical Wing

A wing whose chord follows an ellipse, the planform of the Spitfire: with an
untwisted wing, it gives the elliptical lift distribution and the lowest
induced drag.

![Elliptical wing](img/EllipticalWing.bmp)

* Main results: the wing area `Sw`, the aspect ratio `AR`, the mean
  aerodynamic chord `MAC` and the centroid `yMAC` of the half wing, from the
  wingspan `bw` and the chord `Croot` at the center line.
* Unlike a trapezoidal wing, the centroid `yMAC`, at 0.424 of the half span,
  is not the station where the chord equals `MAC`, at 0.529 of the half span.

* To calculate: `[Sw;AR;MAC;yMAC]` (Area; Aspect ratio; Mean aerodynamic chord; Centroid) for the Spitfire: a span of 445 in, a chord of 100 in at the center line. The source gives 242.71 ft² and 5.67 [1]:
```rpl
Croot=100_in bw=445_in
@ Expecting [ Sw=242.70984 9105 ft↑2 AR=5.66591 59740 7 MAC=7.07355 30263 1 ft yMAC=7.86932 77417 7 ft ]
'ROOT(ⒺElliptical Wing;[Sw;AR;MAC;yMAC];[1_ft^2;5;1_ft;1_ft])'
```

* To calculate: `[Sw;AR;MAC;yMAC]` for an elliptical wing of 30 ft with a chord of 6 ft at the center line. The source gives 141.37 ft², 6.366 and 5.093 ft [1]:
```rpl
Croot=6_ft bw=30_ft
@ Expecting [ Sw=141.37166 9412 ft↑2 AR=6.36619 77236 8 MAC=5.09295 81789 4 ft yMAC=6.36619 77236 8 ft ]
'ROOT(ⒺElliptical Wing;[Sw;AR;MAC;yMAC];[1_ft^2;5;1_ft;1_ft])'
```

#### Sweep Conversion & Normal Mach

The sweep angle of a tapered wing differs from one chord line to another, and the
flow over a swept wing sees only the component of the Mach number normal to the
wing.

![Sweep conversion](img/SweepConversion.bmp)

* Main results: the sweep `Λn` of the chord line at the fraction `xcn` of the
  chord, from the sweep `Λm` of the chord line at the fraction `xcm`, the aspect
  ratio `AR` and the taper ratio `λt`; the normal Mach number `Mnrm`.
* The fractions go from 0 at the leading edge to 1 at the trailing edge; the quarter
  chord is 0.25.
* This is the geometry of a trapezoidal wing, and the examples are computed.

* To calculate: `[Λn;Mnrm]` (Sweep; Normal Mach number) for the leading edge of an airliner wing of aspect ratio 9.5, taper ratio 0.24 and quarter chord sweep 25°, at Mach 0.78:
```rpl
AR=9.5 λt=0.24 Λm=25_° xcm=0.25 xcn=0 Mach=0.78
@ Expecting [ Λn=27.96042 58769 ° Mnrm=0.70692 00738 89 ]
'ROOT(ⒺSweep Conversion & Normal Mach;[Λn;Mnrm];[20_°;0.7])'
```

* To calculate: `[Λn;Mnrm]` for the mid chord of the same wing:
```rpl
AR=9.5 λt=0.24 Λm=25_° xcm=0.25 xcn=0.5 Mach=0.78
@ Expecting [ Λn=21.88984 3627 ° Mnrm=0.70692 00738 89 ]
'ROOT(ⒺSweep Conversion & Normal Mach;[Λn;Mnrm];[20_°;0.7])'
```

#### Airfoil & Wing

The lift and the moment of an airfoil, the lift slope of a wing of finite span,
and its induced drag.

Entries: [Thin Airfoil](#thin airfoil), [Plain Flap](#plain flap), [Prandtl Glauert Correction](#prandtl glauert correction), [Finite Wing Lift Slope](#finite wing lift slope), [Swept Wing Lift Slope](#swept wing lift slope), [Induced Drag & Span Efficiency](#induced drag & span efficiency) and [Winglets](#winglets).

#### Thin Airfoil

The results of thin airfoil theory: the lift grows linearly with the angle of
attack from the zero lift angle, and the moment about the quarter chord does
not depend on it.

* Main results: the lift coefficient `Cls` of the airfoil, from its lift slope
  `Clαs`, the angle of attack `αw` and the zero lift angle `α0`; the moment
  coefficient `Cm4` about the quarter chord, from the moment coefficient `CmLE`
  about the leading edge; the center of pressure `xcps`, in fraction of the chord.
* A symmetrical airfoil has `α0` and `Cm4` of zero, and its center of pressure
  stays at the quarter chord.
* The theory gives a slope of 2π per radian; real airfoils have about 6. It
  holds below the stall.

* To calculate: `[Cls]` (Lift coefficient) for a cambered airfoil of 6.1 per radian, at 5° with a zero lift angle of −1.2°. The source gives 0.660 [1]:
```rpl
Clαs=6.1 αw=5_° α0=-1.2_°
@ Expecting [ Cls=0.66008 35231 04 ]
'ROOT(ⒺThin Airfoil;[Cls];[0.5])'
```

* To calculate: `[Cls]` for an airfoil of 0.105 per degree, at 10° with a zero lift angle of −2°. The source gives 1.26 [1]:
```rpl
Clαs=6.01606 αw=10_° α0=-2_°
@ Expecting [ Cls=1.26000 06599 7 ]
'ROOT(ⒺThin Airfoil;[Cls];[1])'
```

* To calculate: `[α0;CmLE;xcps]` (Zero lift angle; Moment about the leading edge; Center of pressure) for a NACA 2415 at 5°, with a lift coefficient of 0.776 and a quarter chord moment of −0.0531. The source gives −0.247 for the moment [1]:
```rpl
Cls=0.776106 Cm4=-0.0531195 Clαs=6.28318530718 αw=5_°
@ Expecting [ α0=-2.07723 80696 7 ° CmLE=-0.24714 6 xcps=0.31844 36146 61 ]
'ROOT(ⒺThin Airfoil;[α0;CmLE;xcps];[-2_°;-0.2;0.3])'
```

#### Plain Flap

A deflected flap acts as added camber: thin airfoil theory gives the changes of
lift and moment.

![Plain flap](img/PlainFlap.bmp)

* Main results: the hinge angle `θf`, the change of lift `ΔCl`, the change of moment
  about the quarter chord `ΔCm4` and the flap efficiency `τf`, from the hinge
  position `xfl`, in fraction of the chord, and the deflection `ηf`.
* The theory overestimates the effect of a real flap, on which the flow separates.
* The examples are computed from the formulas of the source.

* To calculate: `[θf;ΔCl;ΔCm4;τf]` (Hinge angle; Lift change; Moment change; Efficiency) for a flap of 25 % of the chord deflected by 10°:
```rpl
xfl=0.75 ηf=10_°
@ Expecting [ θf=120. ° ΔCl=0.66784 07977 83 ΔCm4=-0.11336 24602 65 τf=0.60899 77810 44 ]
'ROOT(ⒺPlain Flap;[θf;ΔCl;ΔCm4;τf];[100_°;0.5;-0.1;0.5])'
```

* To calculate: `[θf;ΔCl;ΔCm4;τf]` for a flap of 20 % of the chord deflected by 20°:
```rpl
xfl=0.8 ηf=20_°
@ Expecting [ θf=126.86989 7646 ° ΔCl=1.20587 95483 2 ΔCm4=-0.22340 21442 55 τf=0.54981 51442 48 ]
'ROOT(ⒺPlain Flap;[θf;ΔCl;ΔCm4;τf];[100_°;0.5;-0.1;0.5])'
```

#### Prandtl Glauert Correction

Compressibility raises the lift slope of an airfoil and its pressure coefficient
as the Mach number grows.

* Main results: the lift slope `ClαM` and the pressure coefficient `CpM` at the
  Mach number `Mach`, from their values `Clα0` and `Cp0` at low speed.
* It holds up to the critical Mach number only. For a finite wing, the Swept Wing
  Lift Slope entry applies the full transformation, which also changes the aspect
  ratio and the sweep.
* The examples are computed: the correction is an exact rule of linearized theory.

* To calculate: `[ClαM;CpM]` (Lift slope; Pressure coefficient) at Mach 0.6, from 2π and −0.5:
```rpl
Clα0=6.28318530718 Cp0=-0.5 Mach=0.6
@ Expecting [ ClαM=7.85398 16339 8 CpM=-0.625 ]
'ROOT(ⒺPrandtl Glauert Correction;[ClαM;CpM];[7;-0.6])'
```

#### Finite Wing Lift Slope

A wing of finite span lifts less than its airfoil: the vortices of its tips
deflect the air downward, and lower the angle of attack that the wing really
sees by the induced angle.

![Lift slope](img/LiftSlope.bmp)

* Main results: the lift slope `CLα` of the wing, its lift coefficient `CL`
  and the induced angle `αi`, from the lift slope `Clαs` of the airfoil, the
  aspect ratio `AR`, the span efficiency penalty `δsp`, the angle of attack
  `αw` and the angle of zero lift `α0`.
* The slopes are per radian. A slope of 0.1 per degree is 5.72958 per radian.
* The lifting line theory holds for the straight wings of moderate to large
  aspect ratio.

* To calculate: `[CLα]` (Lift slope of the wing) for an airfoil of 0.10 per degree, on a wing of aspect ratio 7.2 with a penalty of 0.1. The source gives 4.48 per radian [1]:
```rpl
Clαs=5.72957795131 AR=7.2 δsp=0.1
@ Expecting [ CLα=4.48101 74683 2 ]
'ROOT(ⒺFinite Wing Lift Slope;[CLα];[1])'
```

* To calculate: `[CLα;CL;αi]` (Lift slope; Lift coefficient; Induced angle) for a wing of 10 m with an area of 8 m², an elliptical lift distribution, at 5° with a zero lift angle of −0.5°. The source gives 5.42 and 0.520 [1]:
```rpl
Clαs=6.28318530718 AR=12.5 δsp=0 αw=5_° α0=-0.5_°
@ Expecting [ CLα=5.41653 90579 1 CL=0.51995 04234 29 αi=0.75862 06896 55 ° ]
'ROOT(ⒺFinite Wing Lift Slope;[CLα;CL;αi];[1;0.5;1_°])'
```

#### Swept Wing Lift Slope

The formula of Helmbold and Polhamus for the lift slope of a swept wing of any
aspect ratio, with compressibility.

* Main results: the compressibility factor `βpg` and the lift slope `CLα` of the
  wing, from the lift slope `Clαs` of the airfoil, the aspect ratio `AR`, the sweep
  `Λm` of the quarter chord and the Mach number `Mach`.
* The sweep and the compressibility work in opposite directions: sweep lowers the
  slope, and the Mach number raises it.
* It holds below the critical Mach number, and gives the same value for a forward
  sweep, a limit that the source points out.
* NACA Technical Note 1862 announces a ratio of 0.698 between the two slopes of the
  first two examples, whose formula gives 0.6935: the 0.6 % gap is unexplained.

* To calculate: `[βpg;CLα]` (Compressibility factor; Lift slope) for a straight wing of aspect ratio 3, at low speed:
```rpl
Clαs=6.28318530718 AR=3 Λm=0_° Mach=0
@ Expecting [ βpg=1 CLα=3.36265 87279 7 ]
'ROOT(ⒺSwept Wing Lift Slope;[βpg;CLα];[1;3])'
```

* To calculate: `[βpg;CLα]` for the same wing swept by 60° [4]:
```rpl
Clαs=6.28318530718 AR=3 Λm=60_° Mach=0
@ Expecting [ βpg=1 CLα=2.33206 85039 2 ]
'ROOT(ⒺSwept Wing Lift Slope;[βpg;CLα];[1;3])'
```

* To calculate: `[βpg;CLα]` for an airliner wing of aspect ratio 9.5, swept by 25°, at Mach 0.7:
```rpl
Clαs=6.28318530718 AR=9.5 Λm=25_° Mach=0.7
@ Expecting [ βpg=0.71414 28428 54 CLα=5.80993 96000 2 ]
'ROOT(ⒺSwept Wing Lift Slope;[βpg;CLα];[1;5])'
```

#### Induced Drag & Span Efficiency

The drag induced by the lift, and the Oswald factor that goes into the drag
polar of the Performance section.

![Induced drag](img/InducedAngle.bmp)

* Main results: the induced drag coefficient `CDi` of the wing, from its
  lift coefficient `CL`, its aspect ratio `AR` and the penalty `δsp`; the
  Oswald factor `eO` and the induced drag factor `Kind` of the drag polar.
* With `Dk2=0`, the Oswald factor is `1/(1+δsp)`: the induced drag of the wing
  alone. The growth `Dk2` of the profile drag with the square of the lift
  coefficient lowers it further.
* The Oswald factor of a whole airplane, 0.7 to 0.85, is lower than that of
  its wing.

* To calculate: `[CDi]` (Induced drag coefficient) for the wing of the second example of the Finite Wing Lift Slope entry. The source gives 0.00689 [1]:
```rpl
CL=0.51995 AR=12.5 δsp=0
@ Expecting [ CDi=6.88435 53524 6⁳⁻³ ]
'ROOT(ⒺInduced Drag & Span Efficiency;[CDi];[0.01])'
```

* To calculate: `[eO;Dk2]` (Oswald factor; Growth of the profile drag) for the flying wing of the Trapezoidal Wing entry, whose drag polar has an induced drag factor of 0.040. The source gives 0.80 [1]:
```rpl
Kind=0.040 AR=9.94709 δsp=0
@ Expecting [ eO=0.80000 75554 35 Dk2=7.99969 77825 9⁳⁻³ ]
'ROOT(ⒺInduced Drag & Span Efficiency;[eO;Dk2];[0.8;0.01])'
```

* To calculate: `[eO;Kind]` (Oswald factor; Induced drag factor) for a wing of aspect ratio 7.2, with a penalty of 0.1 and a growth of the profile drag of 0.004:
```rpl
AR=7.2 δsp=0.1 Dk2=0.004
@ Expecting [ eO=0.83999 88160 42 Kind=0.05263 06770 56 ]
'ROOT(ⒺInduced Drag & Span Efficiency;[eO;Kind];[0.8;0.05])'
```

#### Winglets

A winglet acts on the induced drag as a larger aspect ratio.

![Winglet](img/Winglet.bmp)

* Main results: the winglet height ratio `ηwl`, the effective aspect ratio `ARef`,
  and the simple linear estimate `ARlin`, from the winglet height `hwl`, the span
  `bw`, the aspect ratio `AR`, the cant `φwl` from the vertical, and the factor
  `Kwl`, which is the sine of the cant in that estimate, or about 1 for the winglets
  of Whitcomb.
* In the Drag Polar entry, `ARef` replaces `AR`; the induced drag is multiplied by
  `AR/ARef`.

* To calculate: `[ηwl;ARef;ARlin]` (Height ratio; Effective aspect ratio; Linear estimate) for a wing of 60 ft and aspect ratio 9.5, with winglets of 2 ft canted by 25°. The source gives ratios of 1.032 and 1.028, and 9.80 [1]:
```rpl
bw=60_ft hwl=2_ft φwl=25_° AR=9.5 Kwl=0.422618
@ Expecting [ ηwl=0.06666 66666 67 ARef=9.80138 89562 1 ARlin=9.76765 80666 7 ]
'ROOT(ⒺWinglets;[ηwl;ARef;ARlin];[0.1;10;10])'
```

#### Stability

The static longitudinal stability of the airplane: the size of its tails, its
neutral point and static margin, and its trim.

Entries: [Tail Volume Coefficients](#tail volume coefficients), [Neutral Point & Static Margin](#neutral point & static margin), [Pitch Stiffness & Trim](#pitch stiffness & trim) and [Phugoid](#phugoid).

#### Tail Volume Coefficients

The tail volume coefficients compare the area of a tail times its lever arm
with the area of the wing times its mean aerodynamic chord, or its wingspan
for the vertical tail. They size the tails of a new design from those of
similar airplanes.

* Main results: the horizontal and vertical tail volume coefficients `VHT`
  and `VVT`, from the tail areas `SHT` and `SVT`, their lever arms `lH` and
  `lV`, and the area `Sw`, mean aerodynamic chord `MAC` and wingspan `bw` of
  the wing; or the tail areas for given coefficients.
* Typical values: `VHT` 0.4 to 1.1, `VVT` 0.03 to 0.09.
* For sizing, the lever arms are measured between the aerodynamic centers of
  the wing and of the tail; in a balance of moments, from the center of
  gravity.

* To calculate: `[SHT;SVT]` (Horizontal and vertical tail areas) for a turboprop of 46 ft, with a wing of 300 ft², 70 ft of span and a mean aerodynamic chord of 5.2 ft, tail lever arms of 53 % of its length, and coefficients of 0.80 and 0.03. The source gives 51.2 ft² and 25.8 ft² [1]:
```rpl
Sw=300_ft^2 MAC=5.2_ft bw=70_ft lH=24.38_ft lV=24.38_ft VHT=0.80 VVT=0.03
@ Expecting [ SHT=51.18949 95898 ft↑2 SVT=25.84085 31583 ft↑2 ]
'ROOT(ⒺTail Volume Coefficients;[SHT;SVT];[50_ft^2;25_ft^2])'
```

#### Neutral Point & Static Margin

The neutral point is the center of gravity at which the airplane would be
neutrally stable in pitch. The airplane is stable when its center of gravity
is ahead of it; the distance between them, in fractions of the mean
aerodynamic chord, is the static margin.

![Static margin](img/StaticMargin.bmp)

* Main results: the tail efficiency factor `KT`, the neutral point `xnp`,
  the center of gravity `xcg` and the static margin `SMarg`, from the lift
  slopes `CLαw` and `CLαt` of the wing and of the tail, the downwash gradient
  `dεdα`, the areas `Sw` and `SHT`, the lever arm `lH`, the mean aerodynamic
  chord `MAC`, the aerodynamic center `xacw` of the wing and the CG in % MAC
  `PMAC` of the weight and balance.
* Positions are fractions of `MAC` from its leading edge: `xcg` is
  `PMAC/100`.
* Solved the other way, a minimum static margin gives the aft limit of the
  center of gravity.

* To calculate: `[KT;xnp;xcg;SMarg]` (Tail factor; Neutral point; Center of gravity; Static margin) for a wing of 0.08 per degree and a tail of 0.06 per degree, a downwash gradient of 0.1, a tail of 20 % of the wing area and a lever arm of 2.5 mean chords, the wing aerodynamic center at 25 % and the CG at 36 % of the MAC. The source gives 0.547 and 0.19 [1]:
```rpl
CLαw=4.58366236105 CLαt=3.43774677078 dεdα=0.1 Sw=100_ft^2 SHT=20_ft^2 MAC=4_ft lH=10_ft xacw=0.25 PMAC=36
@ Expecting [ KT=0.135 xnp=0.54735 68281 93 xcg=0.36 SMarg=0.18735 68281 93 ]
'ROOT(ⒺNeutral Point & Static Margin;[KT;xnp;xcg;SMarg];[0.1;0.5;0.3;0.2])'
```

* To calculate: `[KT;xnp;xcg;PMAC]` (Tail factor; Neutral point; Center of gravity; CG in % MAC) for the aft limit of the center of gravity of the same airplane, with a static margin of 5 %:
```rpl
CLαw=4.58366236105 CLαt=3.43774677078 dεdα=0.1 Sw=100_ft^2 SHT=20_ft^2 MAC=4_ft lH=10_ft xacw=0.25 SMarg=0.05
@ Expecting [ KT=0.135 xnp=0.54735 68281 93 xcg=0.49735 68281 93 PMAC=49.73568 28193 ]
'ROOT(ⒺNeutral Point & Static Margin;[KT;xnp;xcg;PMAC];[0.1;0.5;0.3;30])'
```

#### Pitch Stiffness & Trim

The pitching moment of a stable airplane decreases as its angle of attack
increases, and it flies trimmed at the angle where the moment is zero.

* Main results: the pitch stiffness `Cmα` and the trim angle `αtr`,
  counted from zero lift; the lift coefficient `CLt` the horizontal tail
  must give to balance the moment of the wing.
* `Cmα` is per radian, as `CLαw`; it is negative for a stable airplane.
* In the balance of moments, `VHT` is computed with the lever arm from the
  center of gravity.
* The examples are computed, not taken from the source.

* To calculate: `[Cmα;αtr;CLt]` (Pitch stiffness; Trim angle; Tail lift coefficient) for the airplane of the Neutral Point & Static Margin entry, with a moment coefficient of 0.05 at zero lift, a wing moment of −0.05 about its aerodynamic center, a wing lift coefficient of 0.5, a tail volume coefficient of 0.5 and a tail efficiency of 0.9:
```rpl
CLαw=4.58366236105 KT=0.135 SMarg=0.187357 Cm0=0.05 Cmac=-0.05 CLw=0.5 xcg=0.36 xacw=0.25 VHT=0.5 ηt=0.9
@ Expecting [ Cmα=-0.97471 66948 91 αtr=2.93909 91153 3 ° CLt=1.11111 11111 1⁳⁻² ]
'ROOT(ⒺPitch Stiffness & Trim;[Cmα;αtr;CLt];[-1;3_°;0.01])'
```

#### Phugoid

The slow oscillation of speed and height of an airplane, at nearly constant angle
of attack: Lanchester's approximation.

* Main results: the angular frequency `ωph`, the period `Tphg` and the damping ratio
  `ζph`, from the true airspeed `TAS` and the lift to drag ratio `LD`.
* The period depends on the speed only: about 0.233 s per knot. The damping is small
  for an efficient airplane.
* The example is computed.

* To calculate: `[ωph;Tphg;ζph]` (Angular frequency; Period; Damping ratio) at 120 kt with a lift to drag ratio of 11.39:
```rpl
TAS=120_knot LD=11.39
@ Expecting [ ωph=0.22465 49259 95 r/s Tphg=27.96816 17456 s ζph=6.20813 67970 7⁳⁻² ]
'ROOT(ⒺPhugoid;[ωph;Tphg;ζph];[0.2_r/s;30_s;0.06])'
```

#### Propeller

The coefficients of a propeller, the speed of its blade tips, and the momentum
theory of the actuator disk.

Entries: [Propeller Coefficients](#propeller coefficients), [Helical Tip Mach](#helical tip mach) and [Actuator Disk](#actuator disk).

#### Propeller Coefficients

The dimensionless coefficients that describe a propeller in the charts of its
maker: the advance ratio is the distance flown per turn, in propeller
diameters.

* Main results: the advance ratio `Jadv`, the thrust `Thr`, the shaft power
  `Psh`, the torque `Qsh`, the propeller efficiency `ηp` and the speed-power
  coefficient `CSp`, from the true airspeed `TAS`, the rotation `nrot`, the
  diameter `Dprop`, the air density `ρa` and the thrust and power coefficients
  `CTp` and `CPp`; `CQp` is the torque coefficient, `CPp/(2π)`.
* `CSp` does not depend on the diameter: it is the coefficient to use to choose
  a propeller, when the diameter is not known yet.
* Coefficients read from charts are not exact: `Jadv·CTp/CPp` can differ from
  the efficiency read on the chart.

* To calculate: `[TAS;Thr;Psh;CQp;Qsh;ηp;CSp]` (True airspeed; Thrust; Shaft power; Torque coefficient; Torque; Efficiency; Speed-power coefficient) for a propeller of 7 ft at 2 000 rpm, at 8 000 ft, with an advance ratio of 1.25 and coefficients read on a chart at a pitch of 30°. The source gives 234.4 lbf and 137.5 hp. It prints 292.7 ft/s, but 1.25·233.33 is 291.67 ft/s, or 172.8 kt, and it reads an efficiency of 0.87 on its chart [1]:
```rpl
Dprop=7_ft nrot=2000_rpm ρa=0.001869_slug/ft^3 Jadv=1.25 CTp=0.047 CPp=0.065
@ Expecting [ TAS=172.80777 5378 knot Thr=234.34560 3333 lbf Psh=137.49484 1414 hp CQp=1.03450 71301⁳⁻² Qsh=361.06923 0401 lbf·ft ηp=0.90384 61538 46 CSp=2.15937 13833 9 ]
'ROOT(ⒺPropeller Coefficients;[TAS;Thr;Psh;CQp;Qsh;ηp;CSp];[100_knot;100_lbf;100_hp;0.01;100_lbf*ft;0.8;1])'
```

* To calculate: `[Dprop;CPp;CSp]` (Diameter; Power coefficient; Speed-power coefficient) for a drone at 45 mph, with 800 W at 7 000 rpm and an advance ratio of 0.60. The source gives 0.287 m and 0.821, from a speed rounded to 20.12 m/s [1]:
```rpl
TAS=45_mph nrot=7000_rpm ρa=1.225_kg/m^3 Psh=800_W Jadv=0.6
@ Expecting [ Dprop=0.28738 28571 43 m CPp=0.20980 18137 72 CSp=0.81995 38373 66 ]
'ROOT(ⒺPropeller Coefficients;[Dprop;CPp;CSp];[0.3_m;0.05;0.8])'
```

#### Helical Tip Mach

The tip of a blade moves along a helix, at a speed that combines the rotation
and the flight speed. Noise and losses grow quickly when its Mach number nears
one, which limits the rotation of a propeller.

![Helical tip speed](img/HelicalTip.bmp)

* Main results: the rotational tip speed `Vtip`, the helical tip speed `Vhel`
  and the helical tip Mach number `Mhel`, from the rotation `nrot`, the
  diameter `Dprop`, the true airspeed `TAS` and the speed of sound `asnd`.
* Solved the other way, a maximum `Mhel` gives the maximum rotation.

* To calculate: `[Vtip;Vhel;Mhel]` (Rotational tip speed; Helical tip speed; Mach number) for the propeller of the Propeller Coefficients entry, at 291.67 ft/s. The source gives 788.9 ft/s and 0.73 [1]:
```rpl
nrot=2000_rpm Dprop=7_ft asnd=1085.3_ft/s TAS=291.667_ft/s
@ Expecting [ Vtip=733.03828 5838 ft/s Vhel=788.93267 6084 ft/s Mhel=0.72692 58970 64 ]
'ROOT(ⒺHelical Tip Mach;[Vtip;Vhel;Mhel];[700_ft/s;800_ft/s;0.7])'
```

* To calculate: `[Vhel;Vtip;nrot]` (Helical tip speed; Rotational tip speed; Rotation) for the maximum rotation of a propeller of 6.5 ft at 220 ft/s, with a limit of Mach 0.85. The source gives 918 ft/s, 891.3 ft/s and 2 618 rpm [1]:
```rpl
TAS=220_ft/s asnd=1080_ft/s Dprop=6.5_ft Mhel=0.85
@ Expecting [ Vhel=918. ft/s Vtip=891.24856 2411 ft/s nrot=2 618.70672 427 rpm ]
'ROOT(ⒺHelical Tip Mach;[Vhel;Vtip;nrot];[900_ft/s;800_ft/s;2000_rpm])'
```

#### Actuator Disk

The momentum theory replaces the propeller by a disk that accelerates the air
through it. Half of the gain of speed is reached at the disk, and the other half
in the wake.

![Actuator disk](img/ActuatorDisk.bmp)

* Main results: the area of the disk `Adisk`, the induced velocity `vind`, the
  ideal efficiency `ηi` and the speed of the wake `Vwake`, from the thrust
  `Thr`, the true airspeed `TAS`, the air density `ρa` and the diameter `Dprop`.
* `ηi` is an upper limit: a real propeller also loses energy to the drag and
  the rotation of its blades, and its efficiency `ηp` is lower.
* The larger the disk, the smaller `vind` and the higher `ηi`, for the same
  thrust.
* The examples are computed, not taken from the source.

* To calculate: `[Adisk;vind;ηi;Vwake]` (Disk area; Induced velocity; Ideal efficiency; Wake speed) for the propeller of the Propeller Coefficients entry, with a thrust of 234.4 lbf at 291.67 ft/s:
```rpl
Thr=234.4_lbf TAS=291.667_ft/s ρa=0.001869_slug/ft^3 Dprop=7_ft
@ Expecting [ Adisk=38.48451 00065 ft↑2 vind=5.48347 56482 8 ft/s ηi=0.98154 64685 48 Vwake=302.63395 1297 ft/s ]
'ROOT(ⒺActuator Disk;[Adisk;vind;ηi;Vwake];[30_ft^2;5_ft/s;0.9;300_ft/s])'
```

* To calculate: `[Adisk;vind;ηi;Vwake]` for the same thrust at rest, where the ideal efficiency is zero:
```rpl
Thr=234.4_lbf TAS=0_knot ρa=0.001869_slug/ft^3 Dprop=7_ft
@ Expecting [ Adisk=38.48451 00065 ft↑2 vind=40.36604 26236 ft/s ηi=0. Vwake=80.73208 52472 ft/s ]
'ROOT(ⒺActuator Disk;[Adisk;vind;ηi;Vwake];[30_ft^2;30_ft/s;0.5;60_ft/s])'
```

#### Sizing

The first sizing of an airplane: its wing loading and its thrust or power
loading, the constraints that each flight case puts on them, and the load
factors in maneuver and in gusts.

![Constraint diagram](img/ConstraintDiagram.bmp)

Entries: [Wing Loading](#wing loading), [Stall Constraint](#stall constraint), [Thrust & Power Loading](#thrust & power loading), [Takeoff Constraint](#takeoff constraint), [Landing Constraint](#landing constraint), [Maneuver Envelope](#maneuver envelope) and [Gust Load Factor](#gust load factor).

#### Wing Loading

The wing loading is the weight carried by each unit of wing area.

* Main result: the wing loading `WoS`, from the mass `Wt` and the wing area `Sw`.
* Typical values: light airplanes 10 to 20 lbf/ft², airliners 80 to 150, gliders
  4 to 8.

* To calculate: `[WoS]` (Wing loading) for a Cessna 172 of 2 076 lb with a wing of 174 ft²:
```rpl
Wt=2076_lb Sw=174_ft^2
@ Expecting [ WoS=11.93103 44828 lbf/ft↑2 ]
'ROOT(ⒺWing Loading;[WoS];[10_lbf/ft^2])'
```

#### Stall Constraint

A given stall speed limits the wing loading.

* Main results: the stall speed `Vst` for a wing loading `WoS`, or the highest
  wing loading for a stall speed, from the air density `ρa` and the maximum lift
  coefficient `CLmax`.

* To calculate: `[Vst]` (Stall speed) for a wing loading of 76.84 lbf/ft², with a maximum lift coefficient of 3.2, at 5 000 ft. The source gives 90.7 kt [1]:
```rpl
WoS=76.84_lbf/ft^2 ρa=0.002048_slug/ft^3 CLmax=3.2
@ Expecting [ Vst=90.72880 51951 knot ]
'ROOT(ⒺStall Constraint;[Vst];[90_knot])'
```

* To calculate: `[WoS]` (Wing loading) the other way, for the rounded speed of 90.7 kt:
```rpl
Vst=90.7_knot ρa=0.002048_slug/ft^3 CLmax=3.2
@ Expecting [ WoS=76.79121 63789 lbf/ft↑2 ]
'ROOT(ⒺStall Constraint;[WoS];[70_lbf/ft^2])'
```

#### Thrust & Power Loading

The thrust that a flight case demands for each unit of weight, as a function of
the wing loading: the master equation of sizing, one curve per flight case.

* Main results: the dynamic pressure `qd`, the thrust to weight ratio `TWr`, the
  shaft power per unit of mass `PWr` and the thrust to weight ratio at takeoff
  `TWsl`, from the wing loading `WoS`, the true airspeed `TAS`, the air density
  `ρa`, the drag polar `CD0` and `Kind`, the load factor `nLF`, the rate of climb
  `VS`, the acceleration `dVdt` and the propeller efficiency `ηp`.
* In cruise, `nLF=1`, `VS` and `dVdt` are zero, and `TWr` is one over the lift
  to drag ratio. For a level turn, `nLF` is one over the cosine of the bank angle.
* The airplane must satisfy all of its flight cases at the same wing loading.
* `βW` is the weight of the flight case over the takeoff weight, and `βT` its
  thrust over the takeoff thrust.

* To calculate: `[qd;TWr;PWr]` (Dynamic pressure; Thrust to weight ratio; Power per mass) for the Cessna 172 of the Wing Loading entry in cruise at 120 kt, in air of 0.00216 slug/ft³. The source gives 183.7 lbf and 79.6 hp, or 0.0885 and 0.0383 hp/lb for its 2 076 lb [1]:
```rpl
WoS=11.93103_lbf/ft^2 TAS=120_knot ρa=0.00216_slug/ft^3 CD0=0.02 Kind=0.05276055498 nLF=1 VS=0_ft/min dVdt=0_ft/s^2 ηp=0.85
@ Expecting [ qd=2 121.23984 487 Pa TWr=8.84738 86979 8⁳⁻² PWr=0.03832 99504 28 hp/lb ]
'ROOT(ⒺThrust & Power Loading;[qd;TWr;PWr];[1000_Pa;0.1;0.05_hp/lb])'
```

* To calculate: `[qd;TWr;PWr]` for the same airplane in a level turn at 60° of bank, with a load factor of 2:
```rpl
WoS=11.93103_lbf/ft^2 TAS=120_knot ρa=0.00216_slug/ft^3 CD0=0.02 Kind=0.05276055498 nLF=2 VS=0_ft/min dVdt=0_ft/s^2 ηp=0.85
@ Expecting [ qd=2 121.23984 487 Pa TWr=0.13109 99538 79 PWr=0.05679 70381 41 hp/lb ]
'ROOT(ⒺThrust & Power Loading;[qd;TWr;PWr];[1000_Pa;0.1;0.05_hp/lb])'
```

* To calculate: `[qd;TWr;PWr;TWsl]` for the same airplane climbing at 500 ft/min, at 95 % of its takeoff weight and 80 % of its takeoff thrust:
```rpl
WoS=11.93103_lbf/ft^2 TAS=120_knot ρa=0.00216_slug/ft^3 CD0=0.02 Kind=0.05276055498 nLF=1 VS=500_ft/min dVdt=0_ft/s^2 ηp=0.85 βW=0.95 βT=0.8
@ Expecting [ qd=2 121.23984 487 Pa TWr=0.12961 85954 03 PWr=5.61552 62370 5⁳⁻² hp/lb TWsl=0.15392 20820 41 ]
'ROOT(ⒺThrust & Power Loading;[qd;TWr;PWr;TWsl];[1000_Pa;0.1;0.05_hp/lb;0.2])'
```

#### Takeoff Constraint

The thrust to weight ratio for a takeoff ground roll: the Takeoff Ground Roll
equation of the Performance section, the other way.

* Main result: the thrust to weight ratio `TWr`, from the wing loading `WoS`, the
  air density `ρa`, the maximum lift coefficient `CLmax`, the ground roll `sLO`,
  the liftoff speed factor `fLO` and the average resistance over the weight
  `RavW`.

* To calculate: `[TWr]` (Thrust to weight ratio) for an airplane of 6 600 lb with a wing of 160 ft², a roll of 3 273 ft and a resistance of 221.6 lbf. Its thrust is 1 200 lbf, or 0.1818 [1]:
```rpl
WoS=41.25_lbf/ft^2 ρa=0.002378_slug/ft^3 CLmax=1.6 fLO=1.2 sLO=3273.38_ft RavW=0.03358273
@ Expecting [ TWr=0.18181 83159 97 ]
'ROOT(ⒺTakeoff Constraint;[TWr];[0.2])'
```

#### Landing Constraint

The highest wing loading for a landing ground roll: the Landing Ground Roll
equation of the Performance section, the other way.

* Main result: the wing loading `WoS`, from the ground roll `sLD`, the air density
  `ρa`, the maximum lift coefficient `CLmax`, the touchdown speed factor `fTD` and
  the average resistance over the weight `RavW`.

* To calculate: `[WoS]` (Wing loading) for an airplane of 5 200 lb with a wing of 160 ft², a roll of 814 ft and a resistance of 2 183 lbf. Its wing loading is 32.5 lbf/ft² [1]:
```rpl
sLD=814.474_ft ρa=0.002378_slug/ft^3 CLmax=2.1 fTD=1.3 RavW=0.41971731
@ Expecting [ WoS=32.50006 72184 lbf/ft↑2 ]
'ROOT(ⒺLanding Constraint;[WoS];[30_lbf/ft^2])'
```

#### Maneuver Envelope

The V-n diagram of 14 CFR Part 23 before amendment 23-64 of 2017: the load factors
that the airframe must withstand, as a function of the speed.

![Maneuver envelope](img/ManeuverEnvelope.bmp)

* Main results: the wing loading `WoS`, the negative limit load factor `nneg`, the
  lowest design cruising and dive speeds `VCmin` and `VDmin`, and the speed `Vsn`
  where the negative stall reaches `nneg`, from the mass `Wt`, the wing area `Sw`,
  the air density `ρa`, the limit load factor `nlim`, the factors `kneg`, `kVC` and
  `kVD`, and the most negative lift coefficient `CLmxn`.
* `kneg` is 0.4 in the normal, utility and commuter categories, 0.5 in the
  aerobatic one.
* `kVC` is 33, in knots for a wing loading in lbf/ft², and 36 in the aerobatic
  category. Above 20 lbf/ft², it decreases linearly to 28.6 at 100 lbf/ft².
* `kVD` is 1.40 in the normal category, 1.50 in the utility one, 1.55 in the
  aerobatic one.
* The speeds are equivalent airspeeds: give the sea level density. The Limit Load
  Factor and the Maneuvering Speed & Weight entries of the Performance section give
  `nlim` and the maneuvering speed.
* The example is computed from the rules.

* To calculate: `[WoS;nneg;VCmin;VDmin;Vsn]` (Wing loading; Negative load factor; Cruising and dive speeds; Negative stall speed at that factor) for a light airplane of 2 450 lb in the normal category, with a wing of 174 ft² and a most negative lift coefficient of −1.2:
```rpl
Wt=2450_lb Sw=174_ft^2 ρa=1.225_kg/m^3 nlim=3.8 kneg=0.4 kVC=33 kVD=1.4 CLmxn=-1.2
@ Expecting [ WoS=14.08045 97701 lbf/ft↑2 nneg=-1.52 VCmin=123.82899 7774 knot VDmin=173.36059 6883 knot Vsn=72.58156 13389 knot ]
'ROOT(ⒺManeuver Envelope;[WoS;nneg;VCmin;VDmin;Vsn];[10_lbf/ft^2;-1;100_knot;150_knot;70_knot])'
```

#### Gust Load Factor

The load factor in a vertical gust, by the formula of Pratt and Walker: a gust
changes the angle of attack, and the alleviation factor accounts for the time that
the airplane takes to enter it.

* Main results: the mass ratio `μgst`, the gust alleviation factor `Kgust` and the
  load factor `ngst` in an upward gust, from the wing loading `WoS`, the air density
  `ρa`, the mean geometric chord `cgeo`, the lift slope `CLα` of the wing, per
  radian, the derived gust velocity `Ude` and the equivalent airspeed `EAS`.
* In a downward gust, the load factor is `2-ngst`.
* Up to 20 000 ft, the rules take `Ude` of 50 ft/s at the cruising speed and 25 ft/s
  at the dive speed, decreasing linearly to 25 and 12.5 ft/s at 50 000 ft.
* 14 CFR 23.341, before amendment 23-64 of 2017, rounds the constant of the formula
  to 498 in its units, for 498.54: its result is slightly higher. The examples are
  computed.

* To calculate: `[μgst;Kgust;ngst]` (Mass ratio; Alleviation factor; Load factor) for the airplane of the Maneuver Envelope entry, with a mean chord of 4.83 ft and a lift slope of 4.48 per radian, in a gust of 50 ft/s at its cruising speed. The rounded constant gives 3.654:
```rpl
WoS=14.08046_lbf/ft^2 ρa=1.225_kg/m^3 cgeo=4.83333_ft CLα=4.48 Ude=50_ft/s EAS=123.829_knot
@ Expecting [ μgst=17.00619 44568 Kgust=0.67091 00985 81 ngst=3.65106 82977 3 ]
'ROOT(ⒺGust Load Factor;[μgst;Kgust;ngst];[10;0.5;3])'
```

* To calculate: `[μgst;Kgust;ngst]` in a gust of 25 ft/s at its dive speed. The rounded constant gives 2.858:
```rpl
WoS=14.08046_lbf/ft^2 ρa=1.225_kg/m^3 cgeo=4.83333_ft CLα=4.48 Ude=25_ft/s EAS=173.361_knot
@ Expecting [ μgst=17.00619 44568 Kgust=0.67091 00985 81 ngst=2.85575 20902 3 ]
'ROOT(ⒺGust Load Factor;[μgst;Kgust;ngst];[10;0.5;3])'
```

## Meteorology

The `Meteorology` section gathers the calculations of the weather observer:
the humidity of the air, the indices of comfort in the cold and in the heat,
the pressure and the stability of the atmosphere, the wind, the sun and the
rain, in five submenus:
[Humidity](#humidity),
[Comfort Indices](#comfort indices),
[Pressure & Stability](#pressure & stability),
[Wind](#wind) and
[Sun & Rain](#sun & rain).

**Units.** The pressures are in hPa, the unit of the weather reports, which
is also the millibar; every equation also accepts `inHg`, `mmHg` or `kPa`.

**Temperatures.** `°C` and `°F` are units with an offset: `20_°C` is
293.15 K. The empirical formulas of meteorology are written for a temperature
in °C: one step of each entry gives it as a plain number, like `Tc`. To get
a temperature in °C from the solver, give it a guess in °C, like `1_°C`.

**Humidity.** The relative humidity `RH` is a fraction: 0.5 for 50 %, as in
[Aeronautics](#aeronautics), and the same names are used for the same
quantities: `RH`, `Tc`, `Tdp`, `Tdc`, `WS`, `QNH`, `Hstn`, `ρa`.

**Angles.** The latitude, the declination and the hour angle are angles:
`45.5_°`, or `45_°+30_arcmin`.

The 84 variables in the Meteorology section are:

* `Tair`: Air temperature; the outside air temperature `OAT` of Aeronautics
  (dim.: temperature)
* `Tc`: Air temperature in °C, as a plain number
* `TK`: Air temperature in K, as a plain number
* `es`: Saturation vapor pressure over water (dim.: pressure, in SI: hPa)
* `esi`: Saturation vapor pressure over ice (dim.: pressure, in SI: hPa)
* `ev`: Vapor pressure, the partial pressure of the water vapor (dim.: pressure,
  in SI: hPa)
* `RH`: Relative humidity, as a fraction: 0.5 for 50 %
* `Tdp`: Dew point (dim.: temperature)
* `Tdc`: Dew point in °C, as a plain number
* `Pair`: Pressure of the air at the place of the measurement, the station
  pressure (dim.: pressure, in SI: hPa)
* `wmix`: Mixing ratio, the mass of vapor per mass of dry air (in SI: g/kg)
* `qsp`: Specific humidity, the mass of vapor per mass of humid air (in SI:
  g/kg)
* `ρvap`: Absolute humidity, the mass of vapor per volume of air (dim.:
  mass/volume, in SI: g/m³)
* `Tv`: Virtual temperature (dim.: temperature, in SI: K)
* `ρma`: Density of the humid air (dim.: mass/volume, in SI: kg/m³)
* `Twb`: Wet-bulb temperature (dim.: temperature)
* `Twc`: Wet-bulb temperature in °C, as a plain number
* `WS`: Wind speed, at 10 m above the ground or the sea (dim.: speed)
* `Vkh`: Wind speed in km/h, as a plain number
* `Twch`: Wind chill (dim.: temperature, in SI: °C)
* `Hmdx`: Humidex (dim.: temperature, in SI: °C)
* `Tvl`: Mean virtual temperature of a layer of air (dim.: temperature)
* `Hsc`: Scale height (dim.: length, in SI: m)
* `Plo`, `Pup`: Pressures at the base and at the top of a layer (dim.: pressure,
  in SI: hPa)
* `Δz`: Thickness of a layer (dim.: length, in SI: m)
* `P0`, `T0`: Pressure and temperature at the base level (dim.: pressure;
  temperature)
* `Γenv`: Lapse rate of the atmosphere, the decrease of its temperature with the
  height (dim.: temperature difference/length, in SI: K/km)
* `zh`: Height above the base level (dim.: length)
* `kb`: Exponent of the barometric formula
* `Pz`: Pressure at the height `zh` (dim.: pressure, in SI: hPa)
* `Hstn`: Elevation of the station (dim.: length)
* `Tmn`: Mean temperature of the column of air between the station and sea level
  (dim.: temperature, in SI: K)
* `Psl`: Sea level pressure (dim.: pressure, in SI: hPa)
* `QNH`: Altimeter setting (dim.: pressure, in SI: hPa)
* `θpt`: Potential temperature (dim.: temperature, in SI: K)
* `rsat`: Saturation mixing ratio, as a fraction: 0.015 for 15 g/kg
* `Γdry`, `Γsat`: Dry and saturated adiabatic lapse rates (dim.: temperature
  difference/length, in SI: K/km)
* `Hcb`: Height of the cloud base above the ground (dim.: length, in SI: m)
* `lat`: Latitude, positive to the north
* `fcor`: Coriolis parameter (dim.: 1/time, in SI: 1/s)
* `ΔP`: Pressure difference between two isobars (dim.: pressure)
* `Δn`: Distance between the two isobars (dim.: length)
* `ρa`: Density of the air (dim.: mass/volume, in SI: kg/m³)
* `Vgeo`: Geostrophic wind (dim.: speed, in SI: m/s)
* `Ucar`, `Lcar`: Characteristic speed and size of a flow (dim.: speed; length)
* `Ro`: Rossby number
* `WS1`, `WS2`: Wind speeds at the heights `z1` and `z2` (dim.: speed)
* `z1`, `z2`: Heights above the ground (dim.: length)
* `z0`: Roughness length of the ground (dim.: length)
* `dzp`: Zero-plane displacement (dim.: length)
* `ufr`: Friction velocity (dim.: speed, in SI: m/s)
* `αw`: Exponent of the power law of the wind
* `Drot`, `Arot`: Diameter of a rotor and area that it sweeps (dim.: length;
  area)
* `Pwd`: Power of the wind through the disk of the rotor (dim.: power, in SI:
  kW)
* `Pbetz`: Limit of Betz, the most that a turbine can take (dim.: power, in SI:
  kW)
* `Cpw`: Power coefficient of a wind turbine
* `Ptb`: Power of the turbine (dim.: power, in SI: kW)
* `Bft`: Beaufort number
* `Nday`: Day of the year: 1 on January 1, 172 on June 21
* `δsun`: Declination of the Sun, positive to the north
* `Hang`: Hour angle of the Sun, 15° per hour, positive after solar noon
* `hnoon`, `hsun`: Elevation of the Sun above the horizon, at solar noon and at
  the hour angle `Hang`
* `H0`, `H0r`: Hour angle of the sunset, without and with the refraction
* `Dlen`, `Dlenr`: Length of the day, without and with the refraction (dim.:
  time, in SI: h)
* `S0`: Solar constant: 1361 W/m² (dim.: power/area)
* `dr2`: Square of the mean distance of the Sun over its distance on the day
* `Qday`: Mean insolation of a day at the top of the atmosphere (dim.:
  power/area, in SI: W/m²)
* `Rain`: Rain rate (dim.: length/time, in SI: mm/h)
* `Rmm`: Rain rate in mm/h, as a plain number
* `dBZ`: Radar reflectivity, in decibels relative to 1 mm⁶/m³
* `Zrad`: Radar reflectivity factor, in mm⁶/m³, as a plain number
* `Λmp`: Slope of the distribution of the raindrops (dim.: 1/length, in SI:
  1/mm)
* `Ddr`: Diameter of a raindrop (dim.: length, in SI: mm)
* `Ndr`: Number of raindrops per volume of air and per interval of diameter (in
  SI: 1/(m³·mm))

* References:
  [1] O. A. Alduchov and R. E. Eskridge, *Improved Magnus' Form Approximation
  of Saturation Vapor Pressure*, National Climatic Data Center, NOAA, report
  DOE/ER/61011-T6, and J. Appl. Meteor. 35 (1996) 601-609 ;
  [2] National Weather Service, formula sheets of the weather calculator,
  *Mixing Ratio*, *Virtual Temperature*, *Relative Humidity and Dewpoint
  Temperature from Temperature and Wet Bulb Temperature* and *Station
  Pressure*, weather.gov/epz/wxcalc ;
  [3] R. Stull, *Wet-Bulb Temperature from Relative Humidity and Air
  Temperature*, J. Appl. Meteor. Climatol. 50 (2011),
  doi:10.1175/JAMC-D-11-0143.1 ;
  [4] National Weather Service, *Wind Chill Chart*,
  weather.gov/safety/cold-wind-chill-chart, for the index of 2001 in °F and
  mph, and Environment Canada for the same index in °C and km/h ;
  [5] J. M. Masterton and F. A. Richardson, *Humidex: a method of quantifying
  human discomfort due to excessive heat and humidity*, Environment Canada,
  1979 ;
  [6] *U.S. Standard Atmosphere, 1976*, NOAA, NASA and USAF, Washington,
  1976 ;
  [7] the formulas, the constants and the numerical examples of the other
  entries are those of the articles *Scale height*, *Hypsometric equation*,
  *Potential temperature*, *Lapse rate*, *Lifting condensation level*,
  *Coriolis frequency*, *Geostrophic wind*, *Rossby number*, *Log wind
  profile*, *Wind profile power law*, *Betz's law*, *Beaufort scale*,
  *Position of the Sun*, *Sunrise equation*, *Solar irradiance*, *Raindrop
  size distribution* and *dBZ (meteorology)* of Wikipedia, read in December
  2026.

### Humidity

The water vapor in the air: its saturation pressure, the relative humidity and
the dew point, the mixing ratio and the other measures of the amount of vapor,
the lightness of humid air, and the psychrometer.

Entries: [Saturation Vapor Pressure](#saturation vapor pressure),
[Dew Point](#dew point),
[Mixing Ratio](#mixing ratio),
[Virtual Temperature](#virtual temperature) and
[Psychrometer](#psychrometer).

#### Saturation Vapor Pressure

The pressure of the water vapor in equilibrium with a plane surface of water or
of ice, by the Magnus forms of Alduchov and Eskridge [1].

* Main results: the saturation vapor pressures `es` over water and `esi` over
  ice, from the air temperature `Tair`.
* Step: `Tc`, the temperature in °C as a plain number.
* Over water, the form is within 0.384 % of the reference formulations from −40
  to 50 °C; below 0 °C, it is the pressure over supercooled water, the one that
  meteorology uses for the relative humidity. Over ice, it is within 0.213 %
  from −80 to 0 °C, and has no meaning above.
* Over ice, the pressure is lower than over supercooled water: in a cloud that
  holds both, the ice crystals grow and the droplets evaporate.

* To calculate: `[Tc;es]` (Temperature; Saturation pressure over water) at 20 °C:
```rpl
Tair=20_°C
@ Expecting [ Tc=20. es=23.33440 6231 hPa ]
'ROOT(ⒺSaturation Vapor Pressure;[Tc;es];[1;1_hPa])'
```

* To calculate: `[Tc;es;esi]` (Temperature; Saturation pressures over supercooled water and over ice) at −20 °C:
```rpl
Tair=-20_°C
@ Expecting [ Tc=-20. es=1.25783 82410 9 hPa esi=1.03126 44365 1 hPa ]
'ROOT(ⒺSaturation Vapor Pressure;[Tc;es;esi];[1;1_hPa;1_hPa])'
```

#### Dew Point

The relative humidity is the vapor pressure over its saturation value. The dew
point is the temperature at which the air, cooled at constant pressure, becomes
saturated.

* Main results: the vapor pressure `ev` and the dew point `Tdp`, from the air
  temperature `Tair` and the relative humidity `RH`, given as a fraction (0.5
  for 50 %); or the relative humidity from the temperature and the dew point.
* Steps: `Tc` and `Tdc`, the temperature and the dew point in °C as plain
  numbers, and the saturation pressure `es`.

* To calculate: `[Tc;es;ev;Tdc;Tdp]` (Temperature; Saturation and vapor pressures; Dew point) at 20 °C and 50 % of relative humidity:
```rpl
Tair=20_°C RH=0.5
@ Expecting [ Tc=20. es=23.33440 6231 hPa ev=11.66720 31155 hPa Tdc=9.26110 66305 3 Tdp=9.26110 66305 3 °C ]
'ROOT(ⒺDew Point;[Tc;es;ev;Tdc;Tdp];[1;1_hPa;1_hPa;1;1_°C])'
```

* To calculate: `[Tc;es;Tdc;ev;RH]` (Temperature; Saturation pressure; Dew point; Vapor pressure; Relative humidity) at 30 °C with a dew point of 15 °C:
```rpl
Tair=30_°C Tdp=15_°C
@ Expecting [ Tc=30. es=42.36650 2513 hPa Tdc=15. ev=17.01982 81472 hPa RH=0.40172 84207 48 ]
'ROOT(ⒺDew Point;[Tc;es;Tdc;ev;RH];[1;1_hPa;1;1_hPa;0.5])'
```

#### Mixing Ratio

Three measures of the amount of water vapor: its mass per mass of dry air, per
mass of humid air, and per volume.

* Main results: the mixing ratio `wmix`, the specific humidity `qsp` and the
  absolute humidity `ρvap`, from the air temperature `Tair`, the relative
  humidity `RH` and the pressure `Pair`.
* Steps: `Tc`, `es` and the vapor pressure `ev`, which can also be given instead
  of the relative humidity.
* The factor 621.97 g/kg is the ratio of the molar masses of water and of dry
  air [2]. With a relative humidity of 1, `wmix` is the saturation mixing ratio.

* To calculate: `[Tc;es;ev;wmix;qsp;ρvap]` (Temperature; Saturation and vapor pressures; Mixing ratio; Specific and absolute humidity) at 20 °C, 50 % and 1013.25 hPa:
```rpl
Tair=20_°C RH=0.5 Pair=1013.25_hPa
@ Expecting [ Tc=20. es=23.33440 6231 hPa ev=11.66720 31155 hPa wmix=7.24518 26691 9 g/kg qsp=7.19306 75806 2 g/kg ρvap=8.62350 24581 3 g/m↑3 ]
'ROOT(ⒺMixing Ratio;[Tc;es;ev;wmix;qsp;ρvap];[1;1_hPa;1_hPa;1_(g/kg);1_(g/kg);1_(g/m^3)])'
```

* To calculate: `[ev;qsp]` (Vapor pressure; Specific humidity) of air at 850 hPa with a mixing ratio of 10 g/kg:
```rpl
wmix=10_(g/kg) Pair=850_hPa
@ Expecting [ ev=13.45000 55382 hPa qsp=9.90099 00990 1 g/kg ]
'ROOT(ⒺMixing Ratio;[ev;qsp];[1_hPa;1_(g/kg)])'
```

#### Virtual Temperature

Water vapor is lighter than dry air. The virtual temperature is the temperature
that dry air would need to have the density of the humid air at the same
pressure.

* Main results: the virtual temperature `Tv` and the density `ρma` of the humid
  air, from its temperature `Tair`, its vapor pressure `ev`, given by the Dew
  Point entry, and its pressure `Pair`.
* Step: `Tc`, the temperature in °C as a plain number.
* With a vapor pressure of zero, `ρma` is the density of dry air, of molar mass
  28.9644 g/mol [6].

* To calculate: `[Tc;Tv;ρma]` (Temperature; Virtual temperature; Density) of air at 30 °C and 1000 hPa with a vapor pressure of 25 hPa:
```rpl
Tair=30_°C ev=25_hPa Pair=1000_hPa
@ Expecting [ Tc=30. Tv=306.04232 9546 K ρma=1.13827 93372 3 kg/m↑3 ]
'ROOT(ⒺVirtual Temperature;[Tc;Tv;ρma];[1;300_K;1_(kg/m^3)])'
```

* To calculate: `[Tc;Tv;ρma]` of dry air at the same temperature and pressure, which is 0.9 % denser:
```rpl
Tair=30_°C ev=0_hPa Pair=1000_hPa
@ Expecting [ Tc=30. Tv=303.15 K ρma=1.14913 9568 kg/m↑3 ]
'ROOT(ⒺVirtual Temperature;[Tc;Tv;ρma];[1;300_K;1_(kg/m^3)])'
```

#### Psychrometer

A psychrometer is a pair of thermometers, one of which has its bulb kept wet:
the evaporation cools it, all the more as the air is dry.

* Main results: the vapor pressure `ev` and the relative humidity `RH`, from the
  air temperature `Tair`, the wet-bulb temperature `Twb` and the pressure `Pair`
  [2]; or the wet-bulb temperature from the relative humidity.
* Steps: `Tc` and `Twc`, both temperatures in °C as plain numbers, and the
  saturation pressure `es`.
* The dew point then follows from the Dew Point entry.

* To calculate: `[Tc;Twc;ev;es;RH]` (Temperatures; Vapor and saturation pressures; Relative humidity) for a dry bulb at 20 °C and a wet bulb at 13.7 °C, at 1013.25 hPa. The formula of Stull gives this wet-bulb temperature for 50 % [3]:
```rpl
Tair=20_°C Twb=13.7_°C Pair=1013.25_hPa
@ Expecting [ Tc=20. Twc=13.7 ev=11.36821 20264 hPa es=23.33440 6231 hPa RH=0.48718 66853 55 ]
'ROOT(ⒺPsychrometer;[Tc;Twc;ev;es;RH];[1;1;1_hPa;1_hPa;0.5])'
```

* To calculate: `[Tc;es;ev;Twc;Twb]` (Temperature; Saturation and vapor pressures; Wet-bulb temperature) at 30 °C and 40 % of relative humidity, at 1013.25 hPa:
```rpl
Tair=30_°C RH=0.4 Pair=1013.25_hPa
@ Expecting [ Tc=30. es=42.36650 2513 hPa ev=16.94660 10052 hPa Twc=20.21292 81217 Twb=20.21292 81217 °C ]
'ROOT(ⒺPsychrometer;[Tc;es;ev;Twc;Twb];[1;1_hPa;1_hPa;15;1_°C])'
```

### Comfort Indices

The temperature that the body feels, in the wind of winter and in the humid heat
of summer. The heat index of the National Weather Service, defined by pieces, is
a program of the library.

Entries: [Wind Chill](#wind chill) and
[Humidex](#humidex).

#### Wind Chill

The wind chill index adopted by Canada and the United States in 2001: the
temperature of calm air that would cool the bare skin of the face as fast as the
wind does [4].

* Main result: the wind chill `Twch`, from the air temperature `Tair` and the
  wind speed `WS` at 10 m above the ground.
* Steps: `Tc`, the temperature in °C, and `Vkh`, the wind speed in km/h, as
  plain numbers.
* The index is defined for a temperature of 10 °C (50 °F) or less, and a wind
  above 4.8 km/h (3 mph).

* To calculate: `[Tc;Vkh;Twch]` (Temperature; Wind speed; Wind chill) at −20 °C in a wind of 30 km/h. The source gives −33 [4]:
```rpl
Tair=-20_°C WS=30_km/h
@ Expecting [ Tc=-20. Vkh=30 Twch=-32.56804 44763 °C ]
'ROOT(ⒺWind Chill;[Tc;Vkh;Twch];[1;1;1_°C])'
```

* To calculate: `[Tc;Vkh;Twch]` at 0 °F in a wind of 15 mph. The source gives −19 °F [4]:
```rpl
Tair=0_°F WS=15_mph
@ Expecting [ Tc=-17.77777 77778 Vkh=24.14016 Twch=-19.45106 74216 °F ]
'ROOT(ⒺWind Chill;[Tc;Vkh;Twch];[1;1;1_°F])'
```

#### Humidex

The humidex of the Canadian weather service: the temperature of dry air that
would feel as warm as the humid air does [5].

* Main result: the humidex `Hmdx`, from the air temperature `Tair` and the dew
  point `Tdp`, given by the Dew Point entry.
* Steps: `Tc` and `Tdc`, both temperatures in °C as plain numbers.
* From 30 to 39, some discomfort; from 40 to 45, great discomfort; above 45,
  danger.

* To calculate: `[Tc;Tdc;Hmdx]` (Temperature; Dew point; Humidex) at 30 °C with a dew point of 15 °C. The source gives 34 [5]:
```rpl
Tair=30_°C Tdp=15_°C
@ Expecting [ Tc=30. Tdc=15. Hmdx=33.96900 40506 °C ]
'ROOT(ⒺHumidex;[Tc;Tdc;Hmdx];[1;1;1_°C])'
```

* To calculate: `[Tc;Tdc;Hmdx]` at 30 °C with a dew point of 25 °C. The source gives 42 [5]:
```rpl
Tair=30_°C Tdp=25_°C
@ Expecting [ Tc=30. Tdc=25. Hmdx=42.33840 99159 °C ]
'ROOT(ⒺHumidex;[Tc;Tdc;Hmdx];[1;1;1_°C])'
```

### Pressure & Stability

The pressure along the vertical, its reduction to sea level, and the temperature
of the air that rises: the potential temperature and the adiabatic lapse rates,
and the height where its clouds form. For pilots, in feet, that height is also
the [Cloud Base](#cloud base) entry of [Aeronautics](#aeronautics).

Entries: [Hypsometric Equation](#hypsometric equation),
[Barometric Formula](#barometric formula),
[Sea Level Pressure](#sea level pressure),
[Altimeter Setting](#altimeter setting),
[Potential Temperature](#potential temperature),
[Lapse Rates](#lapse rates) and
[Cloud Base Height](#cloud base height).

#### Hypsometric Equation

The thickness of a layer of air between two pressures depends only on its mean
temperature: warm air takes more room.

* Main results: the scale height `Hsc` and the thickness `Δz` of the layer
  between the pressures `Plo` at its base and `Pup` at its top, from its mean
  virtual temperature `Tvl`; or the pressure at a height above a level of known
  pressure.
* The scale height is the height over which the pressure is divided by e: 8 000
  m at 273 K [7].

* To calculate: `[Hsc;Δz]` (Scale height; Thickness) of the layer from 1000 to 500 hPa, with a mean virtual temperature of 0 °C:
```rpl
Tvl=0_°C Plo=1000_hPa Pup=500_hPa
@ Expecting [ Hsc=7 995.58377 185 m Δz=5 542.11634 839 m ]
'ROOT(ⒺHypsometric Equation;[Hsc;Δz];[1_m;1_m])'
```

* To calculate: `[Hsc;Pup]` (Scale height; Pressure) 1 500 m above a level at 1013.25 hPa, in air at 10 °C:
```rpl
Tvl=10_°C Plo=1013.25_hPa Δz=1500_m
@ Expecting [ Hsc=8 288.30146 439 m Pup=845.51025 0909 hPa ]
'ROOT(ⒺHypsometric Equation;[Hsc;Pup];[1_m;1_hPa])'
```

#### Barometric Formula

The pressure at a height, in air whose temperature decreases steadily with the
height.

* Main result: the pressure `Pz` at the height `zh` above a level where the
  pressure is `P0` and the temperature `T0`, with a lapse rate `Γenv`.
* Step: the exponent `kb`. The number 34.1632 K/km is the standard gravity times
  the molar mass of the air over the gas constant, with the values of the
  standard atmosphere [6].
* The standard atmosphere has 1013.25 hPa and 288.15 K at sea level, and 6.5
  K/km up to 11 km.

* To calculate: `[kb;Pz]` (Exponent; Pressure) at 11 km in the standard atmosphere. The standard gives 226.321 hPa [6]:
```rpl
P0=1013.25_hPa T0=288.15_K Γenv=6.5_K/km zh=11_km
@ Expecting [ kb=5.25587 69230 8 Pz=226.32058 7465 hPa ]
'ROOT(ⒺBarometric Formula;[kb;Pz];[1;1_hPa])'
```

* To calculate: `[kb;zh]` (Exponent; Height) of the level at 700 hPa, above a ground at 1000 hPa and 25 °C, with the standard lapse rate:
```rpl
P0=1000_hPa T0=25_°C Γenv=6.5_K/km Pz=700_hPa
@ Expecting [ kb=5.25587 69230 8 zh=3.00951 23643 9 km ]
'ROOT(ⒺBarometric Formula;[kb;zh];[1;1_km])'
```

#### Sea Level Pressure

The pressures of the weather map are reduced to sea level, to compare stations
at different elevations: the weight of a column of air, from the station down to
sea level, is added.

* Main result: the sea level pressure `Psl`, from the pressure `Pair` and the
  temperature `Tair` at the station, of elevation `Hstn`.
* Steps: `Tc`; the mean temperature `Tmn` of the column, with the standard lapse
  rate of 6.5 K/km; its scale height `Hsc`.
* The weather services use the mean of the temperature over the last 12 hours,
  and a correction for the humidity: their reduction differs slightly.

* To calculate: `[Tc;Tmn;Hsc;Psl]` (Temperature; Mean temperature; Scale height; Sea level pressure) for a station at 1 609 m, where the pressure is 835 hPa and the temperature 10 °C:
```rpl
Pair=835_hPa Tair=10_°C Hstn=1609_m
@ Expecting [ Tc=10. Tmn=288.37925 K Hsc=8 441.37086 377 m Psl=1 010.33837 22 hPa ]
'ROOT(ⒺSea Level Pressure;[Tc;Tmn;Hsc;Psl];[1;300_K;1_m;1_hPa])'
```

* To calculate: `[Tc;Tmn;Hsc;Pair]` (Temperature; Mean temperature; Scale height; Station pressure) at 500 m and 20 °C, under a sea level pressure of 1020 hPa:
```rpl
Psl=1020_hPa Tair=20_°C Hstn=500_m
@ Expecting [ Tc=20. Tmn=294.775 K Hsc=8 628.58578 197 m Pair=962.57403 5115 hPa ]
'ROOT(ⒺSea Level Pressure;[Tc;Tmn;Hsc;Pair];[1;300_K;1_m;1_hPa])'
```

#### Altimeter Setting

The altimeter setting is the pressure that makes an altimeter on the ground show
the elevation of the station: a reduction to sea level through the standard
atmosphere, whatever the temperature.

* Main result: the station pressure `Pair`, from the altimeter setting `QNH` and
  the elevation `Hstn` of the station [2]; or the altimeter setting from the
  station pressure.

* To calculate: `Pair` (Station pressure) at 5 000 ft, for an altimeter setting of 30.00 inHg:
```rpl
QNH=30_inHg Hstn=5000_ft
@ Expecting Pair=24.95881 53325 inHg
'ROOT(ⒺAltimeter Setting;Pair;1_inHg)'
```

* To calculate: `QNH` (Altimeter setting) for a station at 1 500 m where the pressure is 850 hPa:
```rpl
Pair=850_hPa Hstn=1500_m
@ Expecting QNH=1 018.67598 471 hPa
'ROOT(ⒺAltimeter Setting;QNH;1_hPa)'
```

#### Potential Temperature

The temperature that the air would have if it were brought to 1000 hPa without
exchanging heat. Dry air that rises or sinks keeps its potential temperature.

* Main result: the potential temperature `θpt`, from the temperature `Tair` and
  the pressure `Pair` of the air; or the temperature that the air takes at
  another pressure.
* Step: `Tc`, the temperature in °C as a plain number.
* A layer is stable when its potential temperature increases with the height.

* To calculate: `[Tc;θpt]` (Temperature; Potential temperature) of air at 0 °C and 700 hPa:
```rpl
Tair=0_°C Pair=700_hPa
@ Expecting [ Tc=0 θpt=302.48452 7925 K ]
'ROOT(ⒺPotential Temperature;[Tc;θpt];[1;300_K])'
```

* To calculate: `[Tc;Tair]` (Temperature) of air with a potential temperature of 300 K, brought to 850 hPa:
```rpl
θpt=300_K Pair=850_hPa
@ Expecting [ Tc=13.22497 71032 Tair=13.22497 71032 °C ]
'ROOT(ⒺPotential Temperature;[Tc;Tair];[1;1_°C])'
```

#### Lapse Rates

The cooling of the air that rises: 9.8 K/km as long as it is not saturated, and
less in a cloud, where the condensation releases heat.

* Main results: the dry adiabatic lapse rate `Γdry` and the saturated adiabatic
  lapse rate `Γsat`, from the temperature `Tair` and the pressure `Pair` of the
  saturated air.
* Steps: `Tc` and `TK`, the temperature in °C and in K as plain numbers; the
  saturation pressure `es`; the saturation mixing ratio `rsat`, as a fraction.
* The numbers are the gravity, 9.8067 m/s², the heat of vaporization of water, 2
  501 000 J/kg, the heat capacity of dry air, 1003.5 J/(kg·K), and the gas
  constants of dry air and of water vapor, 287 and 461.5 J/(kg·K) [7].
* A layer whose temperature decreases faster than `Γdry` is unstable; slower
  than `Γsat`, it is stable; between the two, it is unstable only for saturated
  air.

* To calculate: `[Tc;TK;es;rsat;Γdry;Γsat]` (Temperatures; Saturation pressure and mixing ratio; Dry and saturated lapse rates) at 20 °C and 1000 hPa:
```rpl
Tair=20_°C Pair=1000_hPa
@ Expecting [ Tc=20. TK=293.15 es=23.33440 6231 hPa rsat=0.01486 07678 7 Γdry=9.77249 62630 8 K/km Γsat=4.22398 75048 4 K/km ]
'ROOT(ⒺLapse Rates;[Tc;TK;es;rsat;Γdry;Γsat];[1;1;1_hPa;1;1_(K/km);1_(K/km)])'
```

* To calculate: `[Tc;TK;es;rsat;Γdry;Γsat]` at −20 °C and 500 hPa, where the air holds little vapor: the saturated lapse rate comes close to the dry one:
```rpl
Tair=-20_°C Pair=500_hPa
@ Expecting [ Tc=-20. TK=253.15 es=1.25783 82410 9 hPa rsat=1.56869 71063 3⁳⁻³ Γdry=9.77249 62630 8 K/km Γsat=7.74094 39249 7 K/km ]
'ROOT(ⒺLapse Rates;[Tc;TK;es;rsat;Γdry;Γsat];[1;1;1_hPa;1;1_(K/km);1_(K/km)])'
```

#### Cloud Base Height

The height where the air that rises from the ground becomes saturated, the
lifting condensation level: it is the base of the cumulus clouds of a fair
afternoon. The rule of Espy gives it from the spread between the temperature and
the dew point, 125 m per degree [7].

* Main result: the height `Hcb` of the cloud base above the ground, from the
  temperature `Tair` and the dew point `Tdp` measured at the ground.
* Steps: `Tc` and `Tdc`, the two temperatures in °C as plain numbers.
* The rule is for the clouds made by the air that the ground heats, not for a
  layer of stratus that the wind brings. The Cloud Base entry of Aeronautics is
  the same rule for pilots, in feet.

* To calculate: `[Tc;Tdc;Hcb]` (Temperature; Dew point; Cloud base) for 25 °C and a dew point of 15 °C:
```rpl
Tair=25_°C Tdp=15_°C
@ Expecting [ Tc=25. Tdc=15. Hcb=1 250. m ]
'ROOT(ⒺCloud Base Height;[Tc;Tdc;Hcb];[1;1;1_m])'
```

* To calculate: `[Tc;Tdc;Tdp]` (Temperature; Dew point), the dew point that puts the cloud base at 1500 m when it is 20 °C at the ground:
```rpl
Tair=20_°C Hcb=1500_m
@ Expecting [ Tc=20. Tdc=8. Tdp=8. °C ]
'ROOT(ⒺCloud Base Height;[Tc;Tdc;Tdp];[1;1;1_°C])'
```

### Wind

The wind of the weather map, from the pressure gradient and the rotation of the
Earth; the increase of the wind with the height above the ground; its power; and
the Beaufort scale.

Entries: [Geostrophic Wind](#geostrophic wind),
[Rossby Number](#rossby number),
[Log Wind Profile](#log wind profile),
[Wind Power Law](#wind power law),
[Wind Power](#wind power) and
[Beaufort Scale](#beaufort scale).

#### Geostrophic Wind

Away from the ground and from the equator, the wind blows along the isobars, at
the speed for which the Coriolis force balances the pressure gradient.

* Main results: the Coriolis parameter `fcor` at the latitude `lat`, and the
  geostrophic wind `Vgeo` for a pressure difference `ΔP` over a distance `Δn`
  across the isobars, in air of density `ρa`.
* In the northern hemisphere, the wind leaves the low pressures on its left.
  Near the ground, the friction slows it down and turns it toward the low
  pressures.

* To calculate: `[fcor;Vgeo]` (Coriolis parameter; Geostrophic wind) at 45° of latitude, for isobars 4 hPa apart drawn 400 km apart:
```rpl
lat=45_° ΔP=4_hPa Δn=400_km ρa=1.2_kg/m^3
@ Expecting [ fcor=1.03125 86718 2⁳⁻⁴ s⁻¹ Vgeo=8.08074 01295 8 m/s ]
'ROOT(ⒺGeostrophic Wind;[fcor;Vgeo];[1_(1/s);1_(m/s)])'
```

* To calculate: `[fcor;Δn]` (Coriolis parameter; Distance between isobars 4 hPa apart) for a geostrophic wind of 50 knots at 60° of latitude:
```rpl
lat=60_° ΔP=4_hPa Vgeo=50_knot ρa=1.2_kg/m^3
@ Expecting [ fcor=1.26302 87693 9⁳⁻⁴ s⁻¹ Δn=102.60228 1096 km ]
'ROOT(ⒺGeostrophic Wind;[fcor;Δn];[1_(1/s);1_km])'
```

#### Rossby Number

The Rossby number compares the inertia of a flow with the Coriolis force: small,
the rotation of the Earth governs the flow; large, it does not matter.

* Main result: the Rossby number `Ro`, from the speed `Ucar` and the size `Lcar`
  that are characteristic of the flow, and the latitude `lat`.
* It is about 0.1 to 1 for the low-pressure systems, and about 1 000 for a
  tornado [7].

* To calculate: `[fcor;Ro]` (Coriolis parameter; Rossby number) of a depression of 1 000 km with winds of 10 m/s, at 45° of latitude:
```rpl
lat=45_° Ucar=10_m/s Lcar=1000_km
@ Expecting [ fcor=1.03125 86718 2⁳⁻⁴ s⁻¹ Ro=0.09696 88815 55 ]
'ROOT(ⒺRossby Number;[fcor;Ro];[1_(1/s);1])'
```

* To calculate: `[fcor;Ro]` of a tornado of 100 m with winds of 50 m/s, at 35° of latitude:
```rpl
lat=35_° Ucar=50_m/s Lcar=100_m
@ Expecting [ fcor=8.36515 34630 3⁳⁻⁵ s⁻¹ Ro=5 977.17665 563 ]
'ROOT(ⒺRossby Number;[fcor;Ro];[1_(1/s);1])'
```

#### Log Wind Profile

Near the ground, in a neutral atmosphere, the wind speed grows as the logarithm
of the height, the faster as the ground is rough.

* Main results: the wind speed `WS2` at the height `z2`, from the speed `WS1`
  measured at the height `z1`, and the friction velocity `ufr`, over a ground of
  roughness length `z0` and of zero-plane displacement `dzp`.
* The roughness length is 0.001 to 0.005 m over snow or desert, 0.01 to 0.05 m
  over grassland, 0.1 to 0.25 m over crops, and 0.5 to 1 m over a forest. The
  displacement is zero over low vegetation, and two thirds to three quarters of
  the height of the obstacles over a forest or a town [7].
* The profile holds in the lowest 100 m.

* To calculate: `[WS2;ufr]` (Wind speed; Friction velocity) at 80 m over grassland, with 5 m/s measured at 10 m:
```rpl
WS1=5_m/s z1=10_m z2=80_m z0=0.03_m dzp=0_m
@ Expecting [ WS2=6.78980 06170 2 m/s ufr=0.35289 19848 28 m/s ]
'ROOT(ⒺLog Wind Profile;[WS2;ufr];[1_(m/s);1_(m/s)])'
```

* To calculate: `[WS2;ufr]` at 60 m over a forest of 30 m, with 4 m/s measured at 40 m:
```rpl
WS1=4_m/s z1=40_m z2=60_m z0=1_m dzp=20_m
@ Expecting [ WS2=4.92551 28526 4 m/s ufr=0.54744 54491 4 m/s ]
'ROOT(ⒺLog Wind Profile;[WS2;ufr];[1_(m/s);1_(m/s)])'
```

#### Wind Power Law

The engineers of wind power prefer a power law to the logarithm: it needs one
number only, the exponent.

* Main result: the wind speed `WS2` at the height `z2`, from the speed `WS1` at
  the height `z1` and the exponent `αw`; or the exponent from two measurements.
* In a neutral atmosphere, the exponent is about 1/7, or 0.143, over open land,
  and 0.11 over open water [7].

* To calculate: `WS2` (Wind speed) at 80 m over open land, with 5 m/s measured at 10 m:
```rpl
WS1=5_m/s z1=10_m z2=80_m αw=0.143
@ Expecting WS2=6.73150 03463 8 m/s
'ROOT(ⒺWind Power Law;WS2;1_(m/s))'
```

* To calculate: `αw` (Exponent) of a site where the wind is 5 m/s at 10 m and 7 m/s at 80 m:
```rpl
WS1=5_m/s z1=10_m WS2=7_m/s z2=80_m
@ Expecting αw=0.16180 89423 9
'ROOT(ⒺWind Power Law;αw;0.2)'
```

#### Wind Power

The power of the wind through the disk of a rotor grows as the cube of its
speed. A turbine cannot take more than 16/27 of it, the limit of Betz.

* Main results: the area `Arot` swept by a rotor of diameter `Drot`, the power
  `Pwd` of the wind of speed `WS` through it, in air of density `ρa`, the limit
  of Betz `Pbetz`, and the power `Ptb` of a turbine of power coefficient `Cpw`.
* The large modern turbines reach a power coefficient of 0.45 to 0.50 [7].

* To calculate: `[Arot;Pwd;Pbetz;Ptb]` (Swept area; Power of the wind; Limit of Betz; Power of the turbine) for a rotor of 100 m in a wind of 10 m/s, with a power coefficient of 0.45:
```rpl
Drot=100_m WS=10_m/s ρa=1.225_kg/m^3 Cpw=0.45
@ Expecting [ Arot=7 853.98163 397 m↑2 Pwd=4 810.56375 081 kW Pbetz=2 850.70444 492 kW Ptb=2 164.75368 786 kW ]
'ROOT(ⒺWind Power;[Arot;Pwd;Pbetz;Ptb];[1_m^2;1_kW;1_kW;1_kW])'
```

* To calculate: `[Arot;Pwd;Pbetz;Cpw]` (Swept area; Power of the wind; Limit of Betz; Power coefficient) of a turbine of 80 m that delivers 2 MW in a wind of 12 m/s:
```rpl
Drot=80_m WS=12_m/s ρa=1.225_kg/m^3 Ptb=2000_kW
@ Expecting [ Arot=5 026.54824 574 m↑2 Pwd=5 320.09866 33 kW Pbetz=3 152.65105 973 kW Cpw=0.37593 28776 74 ]
'ROOT(ⒺWind Power;[Arot;Pwd;Pbetz;Cpw];[1_m^2;1_kW;1_kW;0.5])'
```

#### Beaufort Scale

The scale of Admiral Beaufort, from 0 for a calm to 12 for a hurricane, and the
empirical relation that gives the wind speed at 10 m above the sea.

* Main result: the wind speed `WS` for a Beaufort number `Bft`; or the Beaufort
  number, to be rounded, for a wind speed.
* Force 4, moderate breeze, starts at 11 knots; force 6, strong breeze, at 22;
  force 8, gale, at 34; force 10, storm, at 48; force 12, hurricane, at 64 knots
  [7].

* To calculate: `WS` (Wind speed) for a Beaufort number of 9.5, the limit between forces 9 and 10. The source gives 24.5 m/s [7]:
```rpl
Bft=9.5
@ Expecting WS=24.47888 80058 m/s
'ROOT(ⒺBeaufort Scale;WS;1_(m/s))'
```

* To calculate: `Bft` (Beaufort number) for a wind of 50 knots: force 10:
```rpl
WS=50_knot
@ Expecting Bft=9.81901 98724 1
'ROOT(ⒺBeaufort Scale;Bft;5)'
```

### Sun & Rain

The height of the Sun and the length of the day through the year, the energy
that the Sun brings to the top of the atmosphere, and the rain seen by a weather
radar.

Entries: [Solar Declination](#solar declination),
[Sun Elevation](#sun elevation),
[Day Length](#day length),
[Insolation](#insolation),
[Radar Rain Rate](#radar rain rate) and
[Raindrop Sizes](#raindrop sizes).

#### Solar Declination

The declination of the Sun, its angular distance north of the celestial equator,
from the day of the year.

* Main result: the declination `δsun` for the day `Nday` of the year, counted
  from 1 on January 1.
* The error is less than 0.2° [7]. The numbers are the sine of the obliquity,
  23.44°, the mean motion of the Earth, 0.98565° per day, and its equation of
  the center, 1.914°.

* To calculate: `δsun` (Declination) on June 21, day 172:
```rpl
Nday=172
@ Expecting δsun=23.43994 27625 °
'ROOT(ⒺSolar Declination;δsun;1_°)'
```

* To calculate: `δsun` on November 1, day 305:
```rpl
Nday=305
@ Expecting δsun=-14.43357 27301 °
'ROOT(ⒺSolar Declination;δsun;1_°)'
```

#### Sun Elevation

The height of the Sun above the horizon, at solar noon and at any other time of
the day.

* Main results: the elevation `hnoon` of the Sun at solar noon and its elevation
  `hsun` at the hour angle `Hang`, from the latitude `lat` and the declination
  `δsun`, given by the Solar Declination entry.
* The hour angle is 15° per hour from solar noon. The refraction of the
  atmosphere is neglected.
* The form of `hnoon` holds where the Sun culminates in the south, north of the
  tropics.

* To calculate: `[hnoon;hsun]` (Elevation at noon; Elevation) of the Sun at the latitude of Montréal, at the summer solstice, 3 hours after solar noon:
```rpl
lat=45.5_° δsun=23.44_° Hang=45_°
@ Expecting [ hnoon=67.94 ° hsun=47.59875 90577 ° ]
'ROOT(ⒺSun Elevation;[hnoon;hsun];[1_°;1_°])'
```

* To calculate: `[hnoon;hsun]` at the winter solstice, 2 hours before solar noon:
```rpl
lat=45.5_° δsun=-23.44_° Hang=-30_°
@ Expecting [ hnoon=21.06 ° hsun=15.85421 41119 ° ]
'ROOT(ⒺSun Elevation;[hnoon;hsun];[1_°;1_°])'
```

#### Day Length

The time between sunrise and sunset, from the latitude and the declination of
the Sun.

* Main results: the hour angle `H0` of the sunset and the length `Dlen` of the
  day, for the center of the Sun on a horizon without atmosphere; the same,
  `H0r` and `Dlenr`, for the upper limb of the Sun seen through the refraction,
  0.833° below the horizon [7].
* Beyond the polar circles, the Sun does not rise or does not set for a part of
  the year: the equations then have no solution.

* To calculate: `[H0;Dlen;H0r;Dlenr]` (Hour angle of the sunset; Length of the day; The same with the refraction) at the latitude of Montréal, at the summer solstice:
```rpl
lat=45.5_° δsun=23.44_°
@ Expecting [ H0=116.18058 3095 ° Dlen=15.49074 44127 h H0r=117.63317 7871 ° Dlenr=15.68442 37161 h ]
'ROOT(ⒺDay Length;[H0;Dlen;H0r;Dlenr];[1_°;1_h;1_°;1_h])'
```

* To calculate: `[H0;Dlen;H0r;Dlenr]` at the winter solstice:
```rpl
lat=45.5_° δsun=-23.44_°
@ Expecting [ H0=63.81941 6905 ° Dlen=8.50925 55873 4 h H0r=65.25412 29173 ° Dlenr=8.70054 97223 1 h ]
'ROOT(ⒺDay Length;[H0;Dlen;H0r;Dlenr];[1_°;1_h;1_°;1_h])'
```

#### Insolation

The power that the Sun brings to a horizontal surface at the top of the
atmosphere, averaged over the 24 hours of a day.

* Main result: the mean insolation `Qday` of the day, from the latitude `lat`,
  the declination `δsun`, the solar constant `S0`, 1361 W/m², and the factor
  `dr2`, the square of the mean distance of the Sun over its distance on that
  day: 1.034 in early January, 0.967 in early July [7].
* Step: the hour angle `H0` of the sunset.
* Over the whole Earth and the whole year, the mean is a quarter of the solar
  constant, 340 W/m².

* To calculate: `[H0;Qday]` (Hour angle of the sunset; Mean insolation) at the latitude of Montréal, at the summer solstice:
```rpl
lat=45.5_° δsun=23.44_° S0=1361_W/m^2 dr2=0.967
@ Expecting [ H0=116.18058 3095 ° Qday=482.77116 5395 W/m↑2 ]
'ROOT(ⒺInsolation;[H0;Qday];[1_°;1_(W/m^2)])'
```

* To calculate: `[H0;Qday]` at the equator, at an equinox, at the mean distance of the Sun:
```rpl
lat=0_° δsun=0_° S0=1361_W/m^2 dr2=1
@ Expecting [ H0=90. ° Qday=433.21975 5096 W/m↑2 ]
'ROOT(ⒺInsolation;[H0;Qday];[1_°;1_(W/m^2)])'
```

#### Radar Rain Rate

A weather radar measures the reflectivity of the rain. The relation of Marshall
and Palmer turns it into a rain rate.

* Main results: the rain rate `Rain` for a reflectivity `dBZ`, in decibels; or
  the reflectivity for a rain rate.
* Steps: `Rmm`, the rain rate in mm/h as a plain number, and `Zrad`, the
  reflectivity factor in mm⁶/m³.
* The relation is for the widespread rain of the middle latitudes; showers and
  snow follow other relations.

* To calculate: `[Zrad;Rmm;Rain]` (Reflectivity factor; Rain rate) for 40 dBZ. The source gives 11.53 mm/h [7]:
```rpl
dBZ=40
@ Expecting [ Zrad=10 000 Rmm=11.53071 53908 Rain=11.53071 53908 mm/h ]
'ROOT(ⒺRadar Rain Rate;[Zrad;Rmm;Rain];[1;1;1_(mm/h)])'
```

* To calculate: `[Rmm;Zrad;dBZ]` (Rain rate; Reflectivity factor; Reflectivity) of a heavy rain of 25 mm/h:
```rpl
Rain=25_mm/h
@ Expecting [ Rmm=25 Zrad=34 493.24153 65 dBZ=45.37734 00954 ]
'ROOT(ⒺRadar Rain Rate;[Rmm;Zrad;dBZ];[1;1;30])'
```

#### Raindrop Sizes

The distribution of Marshall and Palmer: the number of raindrops decreases
exponentially with their diameter, the slower as the rain is heavy.

* Main results: the slope `Λmp` of the distribution for a rain rate `Rain`, and
  the number `Ndr` of drops of diameter `Ddr`, per cubic meter of air and per
  millimeter of diameter [7].
* Step: `Rmm`, the rain rate in mm/h as a plain number.

* To calculate: `[Rmm;Λmp;Ndr]` (Rain rate; Slope; Number of drops) of 2 mm in a rain of 10 mm/h:
```rpl
Rain=10_mm/h Ddr=2_mm
@ Expecting [ Rmm=10 Λmp=2.52803 95076 3 mm⁻¹ Ndr=50.96391 35793 (m↑3·mm)⁻¹ ]
'ROOT(ⒺRaindrop Sizes;[Rmm;Λmp;Ndr];[1;1_(1/mm);1_(1/(m^3*mm))])'
```

* To calculate: `[Rmm;Λmp;Ndr]` of 2 mm in a drizzle of 1 mm/h:
```rpl
Rain=1_mm/h Ddr=2_mm
@ Expecting [ Rmm=1 Λmp=4.1 mm⁻¹ Ndr=2.19722 85597 8 (m↑3·mm)⁻¹ ]
'ROOT(ⒺRaindrop Sizes;[Rmm;Λmp;Ndr];[1;1_(1/mm);1_(1/(m^3*mm))])'
```

## Climatology

The `Climatology` section gathers the simple models that explain the
climate of a planet and its change: the balance of radiation, the forcing
of the greenhouse gases and the warming that answers it, the budgets of
carbon and of methane, the metrics that compare the gases, the Kaya
identity and the rise of the sea level, in six submenus:
[Radiative Balance](#radiative balance),
[Forcing & Sensitivity](#forcing & sensitivity),
[Carbon & Methane](#carbon & methane),
[Emission Metrics](#emission metrics),
[Kaya](#kaya) and
[Sea Level](#sea level).

**Temperatures.** The temperatures of this section are absolute, and the
warmings are temperature differences: enter both in K. A warming of 3 °C
is `3_K`, since `3_°C` is the temperature 276.15 K.

**Abundances.** The abundances of the gases are mole fractions in dry
air, entered as plain numbers: in ppm for CO₂, in ppb for methane and for
nitrous oxide.

**Masses.** `Gt` is the gigatonne and `Tg` the teragram, a million
tonnes. A budget of carbon is counted in gigatonnes of carbon, GtC, or of
carbon dioxide, GtCO₂: both are `Gt`, and each entry says which one it
takes.

**Numbers of the sources.** The examples take the published values, which
are revised every year. The equations stay; the numbers are those of the
sources read in December 2026.

The 87 variables in the Climatology section are:

* `S0`: Solar irradiance at the distance of the planet: 1361 W/m² for the Earth
  (dim.: power/area)
* `Abond`: Bond albedo, the fraction of the light that the planet sends back to
  space
* `Fabs`: Absorbed flux, averaged on the sphere (dim.: power/area, in SI: W/m²)
* `Te`: Equilibrium temperature (dim.: temperature, in SI: K)
* `Ts`: Temperature of the surface (dim.: temperature, in SI: K)
* `Tatm`: Temperature of the layer of atmosphere (dim.: temperature, in SI: K)
* `εatm`: Emissivity of the layer of atmosphere in the infrared, between 0 and 1
* `Nlay`: Number of opaque layers
* `Cco2`, `Cref`: Abundance of CO₂ and reference abundance, in ppm, as plain
  numbers
* `Mch4`: Abundance of methane, in ppb, as a plain number
* `Nn2o`: Abundance of nitrous oxide, in ppb, as a plain number
* `αc`: Coefficient of the logarithm in the forcing of CO₂
* `ΔFc`, `ΔFm`, `ΔFn`: Radiative forcing of CO₂, of methane and of nitrous oxide
  (dim.: power/area, in SI: W/m²)
* `ΔF`: Radiative forcing (dim.: power/area, in SI: W/m²)
* `F2x`: Forcing of a doubling of the CO₂: 3.93 W/m² (dim.: power/area)
* `ECS`: Equilibrium climate sensitivity (dim.: temperature difference, in SI:
  K)
* `λcs`: Climate sensitivity parameter (in SI: K·m²/W)
* `ΔTeq`: Warming at equilibrium (dim.: temperature difference, in SI: K)
* `ΔN`: Imbalance of energy at the top of the atmosphere (dim.: power/area, in
  SI: W/m²)
* `ΔT`: Warming of the surface (dim.: temperature difference, in SI: K)
* `αfb`: Net feedback parameter, negative for a stable climate (in SI: W/(m²·K))
* `TCR`: Transient climate response (dim.: temperature difference, in SI: K)
* `hmix`: Depth of the layer of the ocean that warms (dim.: length)
* `Chc`: Heat capacity of that layer per unit area (in SI: J/(m²·K))
* `τcl`: Time constant of the warming (dim.: time, in SI: yr)
* `tyr`: Time (dim.: time, in SI: yr)
* `ΔTs`: Warming of the surface after the time `tyr` (dim.: temperature
  difference, in SI: K)
* `ΔCppm`: Change of the abundance of CO₂, in ppm, as a plain number
* `mC`, `mCO2`: Mass of carbon and mass of carbon dioxide (dim.: mass, in SI:
  Gt)
* `Efos`, `Eluc`: Emissions of carbon from fossil fuels and from land-use change
  (dim.: mass/time, in SI: Gt/yr)
* `Gatm`: Growth of the carbon of the atmosphere (dim.: mass/time, in SI: Gt/yr)
* `Soc`, `Sld`: Ocean sink and land sink of carbon (dim.: mass/time, in SI:
  Gt/yr)
* `Bim`: Budget imbalance (dim.: mass/time, in SI: Gt/yr)
* `AF`: Airborne fraction
* `Brem`: Remaining carbon budget (dim.: mass, in SI: Gt)
* `Eann`: Emissions of a year (dim.: mass/time, in SI: Gt/yr)
* `tleft`: Time that the remaining budget lasts (dim.: time, in SI: yr)
* `TCRE`: Transient climate response to cumulative emissions of CO₂: 0.45 mK/Gt
  (dim.: temperature difference/mass)
* `Ecum`: Cumulative emissions of CO₂ (dim.: mass, in SI: Gt)
* `ΔTce`: Warming caused by the cumulative emissions (dim.: temperature
  difference, in SI: K)
* `Ech4`, `Lch4`: Emissions and loss of methane (dim.: mass/time, in SI: Tg/yr)
* `Bch4`: Mass of methane in the atmosphere (dim.: mass, in SI: Tg)
* `dBch4`: Growth of the mass of methane (dim.: mass/time, in SI: Tg/yr)
* `kch4`: Mass of methane per ppb of abundance: about 2.75 Tg (dim.: mass)
* `τch4`: Lifetime of methane in the atmosphere (dim.: time, in SI: yr)
* `Mgro`: Growth of the abundance of methane, in ppb per year (dim.: 1/time, in
  SI: 1/yr)
* `Mex0`, `Mex`: Excess of methane at the start and after the time `tyr`
* `τpert`: Perturbation lifetime of methane: 11.8 years (dim.: time)
* `GWP`: Global warming potential of a gas, relative to CO₂
* `mgas`: Mass of the gas (dim.: mass)
* `mCO2e`: Mass of CO₂ equivalent (dim.: mass, in SI: Gt)
* `Eslg`, `Eold`: Emissions of a gas of short lifetime, now and twenty years
  earlier (dim.: mass/time, in SI: Tg/yr)
* `Ewe`: Warming-equivalent emissions of CO₂ (dim.: mass/time, in SI: Gt/yr)
* `Fco2`: Emissions of CO₂ (dim.: mass/time, in SI: Gt/yr)
* `Pop`: Population
* `gpc`: Gross domestic product per person, in dollars per year, as a plain
  number
* `eint`: Energy intensity of the economy, in MJ per dollar, as a plain number
* `cint`: Carbon intensity of the energy, in kg of CO₂ per MJ, as a plain number
* `gFco2`, `gPop`, `ggpc`, `geint`, `gcint`: Growth rates of the emissions, of
  the population, of the product per person, of the energy intensity and of the
  carbon intensity, in percent per year
* `Xini`, `Xend`: Values of a quantity at the start and at the end of a period
* `gX`: Mean growth rate of that quantity, in percent per year
* `nyr`: Number of years of the period
* `αsw`: Coefficient of volume expansion of the water (dim.: 1/temperature
  difference, in SI: 1/K)
* `ΔTw`: Warming of the layer of water (dim.: temperature difference, in SI: K)
* `hw`: Thickness of the layer of water (dim.: length)
* `Δhsl`: Rise of the sea level by thermal expansion (dim.: length, in SI: mm)
* `Rpl`: Radius of the planet: 6371 km for the Earth (dim.: length)
* `foc`: Fraction of the planet that the ocean covers: 0.71
* `Aoc`: Area of the ocean (dim.: area, in SI: km²)
* `mice`: Mass of the melted ice (dim.: mass, in SI: Gt)
* `Δsl`: Rise of the sea level by the melting of ice (dim.: length, in SI: mm)
* `ρice`: Density of the ice: 917 kg/m³ (dim.: mass/volume)
* `Vice`: Volume of the ice (dim.: volume, in SI: km³)

* References:
  [1] D. R. Williams, *Planetary Fact Sheets* of the Earth, of Venus and
  of Mars, NASA Goddard Space Flight Center,
  nssdc.gsfc.nasa.gov/planetary/factsheet ;
  [2] NOAA Global Monitoring Laboratory, *The NOAA Annual Greenhouse Gas
  Index (AGGI)*, updated in the fall of 2026, gml.noaa.gov/aggi, for the
  expressions of the Sixth Assessment Report of the IPCC and for the
  abundances and the forcings of 2025 ;
  [3] P. Friedlingstein et al., *Global Carbon Budget 2025*, Earth Syst.
  Sci. Data 18 (2026) 3211-3288, doi:10.5194/essd-18-3211-2026 ;
  [4] M. Saunois et al., *Global Methane Budget 2000-2020*, Earth Syst.
  Sci. Data 17 (2025) 1873-1958, doi:10.5194/essd-17-1873-2025 ;
  [5] World Bank Open Data, indicators *Population, total* and *GDP per
  capita (constant 2015 US$)* of the world, data.worldbank.org ;
  [6] National Snow and Ice Data Center, *Ice Sheet Quick Facts*,
  nsidc.org ; NASA Sea Level Change, *Ice Melt*, sealevel.nasa.gov ;
  NOAA, *Ocean and coasts*, noaa.gov/education ;
  [7] the formulas and the numerical examples of the other entries are
  those of the articles *Idealized greenhouse model*, *Radiative forcing*,
  *Climate sensitivity*, *Kaya identity* and *Thermal expansion* of
  Wikipedia, read in December 2026 ;
  [8] IPCC, *Climate Change 2021: The Physical Science Basis*,
  Contribution of Working Group I to the Sixth Assessment Report,
  Cambridge University Press, 2021: *Summary for Policymakers* (A.4.4,
  D.1.1, table SPM.2) and chapter 7, *The Earth's Energy Budget, Climate
  Feedbacks and Climate Sensitivity* (box 7.1, sections 7.5.2 and 7.6.1,
  table 7.15), ipcc.ch/report/ar6/wg1. Only figures and formulas are
  taken.

### Radiative Balance

The temperature of a planet that radiates to space what it absorbs from its
star, and the warming of its surface by an atmosphere that absorbs the infrared
radiation: the greenhouse effect, with one layer and with several.

Entries: [Equilibrium Temperature](#equilibrium temperature),
[Greenhouse Layer](#greenhouse layer) and
[Greenhouse Layers](#greenhouse layers).

#### Equilibrium Temperature

A planet absorbs the light of its star on a disk and radiates from its whole
sphere, four times larger. Its equilibrium temperature is the one of the black
body that radiates what it absorbs.

* Main results: the absorbed flux `Fabs`, averaged on the sphere, and the
  equilibrium temperature `Te`, from the solar irradiance `S0` at the distance
  of the planet and from its Bond albedo `Abond`.
* It is the temperature seen from space, not the one of the ground: 255 K for
  the Earth, whose surface is at 288 K, and 227 K for Venus, whose surface is at
  737 K [1].

* To calculate: `[Fabs;Te]` (Absorbed flux; Equilibrium temperature) of the Earth, with the irradiance and the Bond albedo of its fact sheet. The sheet prints 254.0 K, the value for an albedo of 0.306 [1]:
```rpl
S0=1361.0_W/m^2 Abond=0.294
@ Expecting [ Fabs=240.2165 W/m↑2 Te=255.12191 9945 K ]
'ROOT(ⒺEquilibrium Temperature;[Fabs;Te];[1_W/m^2;1_K])'
```

* To calculate: `[Fabs;Te]` of Venus, twice as close to the Sun but much brighter. The sheet gives 226.6 K [1]:
```rpl
S0=2601.3_W/m^2 Abond=0.77
@ Expecting [ Fabs=149.57475 W/m↑2 Te=226.62699 345 K ]
'ROOT(ⒺEquilibrium Temperature;[Fabs;Te];[1_W/m^2;1_K])'
```

* To calculate: `[Fabs;Te]` of Mars. The sheet gives 209.8 K [1]:
```rpl
S0=586.2_W/m^2 Abond=0.250
@ Expecting [ Fabs=109.9125 W/m↑2 Te=209.82577 5729 K ]
'ROOT(ⒺEquilibrium Temperature;[Fabs;Te];[1_W/m^2;1_K])'
```

#### Greenhouse Layer

The simplest model of the greenhouse effect: one layer of atmosphere,
transparent to the light of the Sun, that absorbs a fraction of the infrared
radiation of the ground and sends half of it back down [7].

* Main results: the temperature `Ts` of the surface and the temperature `Tatm`
  of the layer, from the equilibrium temperature `Te` and the emissivity `εatm`
  of the layer, between 0 and 1.
* The temperatures of this section are absolute: enter them in K.
* An emissivity of 0.78 gives the mean temperature of the surface of the Earth.
  A layer that absorbs everything gives the most that one layer can do, a factor
  1.189.

* To calculate: `[Ts;Tatm]` (Surface; Atmosphere) for an equilibrium temperature of 254.8 K and an emissivity of 0.78. The source gives 288.3 K for the surface [7]:
```rpl
Te=254.8_K εatm=0.78
@ Expecting [ Ts=288.31481 8859 K Tatm=242.44289 7643 K ]
'ROOT(ⒺGreenhouse Layer;[Ts;Tatm];[1_K;1_K])'
```

* To calculate: `[εatm;Tatm]` (Emissivity; Atmosphere), the emissivity that warms the surface to 288 K from the 255.1 K of the first example:
```rpl
Te=255.1_K Ts=288_K
@ Expecting [ εatm=0.76887 57693 3 Tatm=242.17816 7593 K ]
'ROOT(ⒺGreenhouse Layer;[εatm;Tatm];[0.5;1_K])'
```

#### Greenhouse Layers

Several layers, each of which absorbs all the infrared radiation of the one
below: every layer adds once the absorbed flux to what the surface receives.

* Main result: the temperature `Ts` of the surface under `Nlay` opaque layers,
  from the equilibrium temperature `Te`; or the number of layers that a surface
  temperature takes.
* The number of layers need not be whole: it measures the infrared thickness of
  an atmosphere.

* To calculate: `Ts` (Surface) under one opaque layer, for an equilibrium temperature of 254.8 K. The source gives 303.0 K [7]:
```rpl
Te=254.8_K Nlay=1
@ Expecting Ts=303.00997 2903 K
'ROOT(ⒺGreenhouse Layers;Ts;1_K)'
```

* To calculate: `Nlay` (Number of layers) that the surface of Venus takes, at 737 K for an equilibrium temperature of 226.6 K [1]:
```rpl
Te=226.6_K Ts=737_K
@ Expecting Nlay=110.90006 2559
'ROOT(ⒺGreenhouse Layers;Nlay;10)'
```

### Forcing & Sensitivity

The radiative forcing of the greenhouse gases, in watts per square meter of the
Earth, from their abundance in the atmosphere, and the warming that answers a
forcing: at equilibrium, and on the way to it.

Entries: [CO2 Forcing](#co2 forcing),
[CO2 Effective Forcing](#co2 effective forcing),
[Methane Forcing](#methane forcing),
[Nitrous Oxide Forcing](#nitrous oxide forcing),
[Climate Sensitivity](#climate sensitivity),
[Energy Budget](#energy budget) and
[Warming Response](#warming response).

#### CO2 Forcing

The forcing of carbon dioxide grows as the logarithm of its abundance: every
doubling adds the same 3.7 W/m². This is the simple expression of 1998 [7].

* Main result: the forcing `ΔFc` of an abundance `Cco2` of CO₂ relative to a
  reference abundance `Cref`, both in ppm; or the abundance that gives a
  forcing.
* The abundances are mole fractions in dry air, entered as plain numbers: 425.62
  for 425.62 ppm.

* To calculate: `ΔFc` (Forcing) of a doubling of the 278 ppm of 1750. The source gives 3.71 W/m² [7]:
```rpl
Cref=278 Cco2=556
@ Expecting ΔFc=3.70833 7416 W/m↑2
'ROOT(ⒺCO2 Forcing;ΔFc;1_W/m^2)'
```

* To calculate: `ΔFc` of the 425.62 ppm of 2025, relative to the 278.3 ppm of 1750 [2]:
```rpl
Cref=278.3 Cco2=425.62
@ Expecting ΔFc=2.27293 28456 7 W/m↑2
'ROOT(ⒺCO2 Forcing;ΔFc;1_W/m^2)'
```

#### CO2 Effective Forcing

The expression of the Sixth Assessment Report of the IPCC, as the NOAA uses it
for its greenhouse gas index: the coefficient of the logarithm depends a little
on the abundance of CO₂ and on the one of N₂O, whose absorption bands overlap
[2].

* Main result: the effective radiative forcing `ΔFc` of CO₂ since 1750, from its
  abundance `Cco2`, in ppm, and from the abundance `Nn2o` of nitrous oxide, in
  ppb.
* Step: the coefficient `αc` of the logarithm.
* The reference abundances are those of 1750: 278.3 ppm of CO₂, 729.2 ppb of CH₄
  and 270.1 ppb of N₂O.

* To calculate: `[αc;ΔFc]` (Coefficient; Forcing) for the abundances of 2025. The source gives 2.372 W/m² [2]:
```rpl
Cco2=425.62 Nn2o=338.86
@ Expecting [ αc=5.31565 59674 7 ΔFc=2.37125 89714 W/m↑2 ]
'ROOT(ⒺCO2 Effective Forcing;[αc;ΔFc];[1;1_W/m^2])'
```

* To calculate: `[αc;ΔFc]` for a doubling of the CO₂ of 1750, the N₂O staying at its value of 1750. The report gives 3.93 ± 0.47 W/m² [8]:
```rpl
Cco2=556.6 Nn2o=270.1
@ Expecting [ αc=5.40548 72326 8 ΔFc=3.93413 81466 3 W/m↑2 ]
'ROOT(ⒺCO2 Effective Forcing;[αc;ΔFc];[1;1_W/m^2])'
```

#### Methane Forcing

The forcing of methane grows as the square root of its abundance, with a
correction for its own abundance and for the one of N₂O [2].

* Main result: the effective radiative forcing `ΔFm` of methane since 1750, from
  its abundance `Mch4` and from the abundance `Nn2o` of nitrous oxide, both in
  ppb.

* To calculate: `ΔFm` (Forcing) for the abundances of 2025. The source gives 0.569 W/m² [2]:
```rpl
Mch4=1936.03 Nn2o=338.86
@ Expecting ΔFm=0.56934 44139 68 W/m↑2
'ROOT(ⒺMethane Forcing;ΔFm;1_W/m^2)'
```

* To calculate: `Mch4` (Abundance) that would halve this forcing, the N₂O staying where it is:
```rpl
ΔFm=0.2847_W/m^2 Nn2o=338.86
@ Expecting Mch4=1 248.68801 805
'ROOT(ⒺMethane Forcing;Mch4;1200)'
```

#### Nitrous Oxide Forcing

The forcing of nitrous oxide, with the overlap of its absorption bands with
those of CO₂ and of methane [2].

* Main result: the effective radiative forcing `ΔFn` of N₂O since 1750, from its
  abundance `Nn2o`, in ppb, and from the abundances `Cco2`, in ppm, and `Mch4`,
  in ppb.

* To calculate: `ΔFn` (Forcing) for the abundances of 2025. The source gives 0.229 W/m² [2]:
```rpl
Cco2=425.62 Mch4=1936.03 Nn2o=338.86
@ Expecting ΔFn=0.22936 93796 05 W/m↑2
'ROOT(ⒺNitrous Oxide Forcing;ΔFn;1_W/m^2)'
```

* To calculate: `ΔFn` for the same N₂O, with the CO₂ and the methane of 1750: the overlap takes away one tenth of the forcing:
```rpl
Cco2=278.3 Mch4=729.2 Nn2o=338.86
@ Expecting ΔFn=0.24097 76905 66 W/m↑2
'ROOT(ⒺNitrous Oxide Forcing;ΔFn;1_W/m^2)'
```

#### Climate Sensitivity

The equilibrium climate sensitivity is the warming of the surface, once the
climate has settled, for a doubling of the CO₂. A forcing warms in proportion
[7].

* Main results: the sensitivity parameter `λcs`, in kelvins per W/m², and the
  warming `ΔTeq` at equilibrium for a forcing `ΔF`, from the equilibrium climate
  sensitivity `ECS` and the forcing `F2x` of a doubling.
* The warmings are temperature differences: enter them in K.
* The Sixth Assessment Report of the IPCC gives a best estimate of 3 K for the
  sensitivity, a likely range from 2.5 to 4 K and a very likely range from 2 to
  5 K [8].

* To calculate: `[λcs;ΔTeq]` (Sensitivity parameter; Warming at equilibrium) for the 3.587 W/m² of all the long-lived greenhouse gases in 2025 [2], with a sensitivity of 3 K. The aerosols, which cool, are left out:
```rpl
ECS=3_K F2x=3.93_W/m^2 ΔF=3.587_W/m^2
@ Expecting [ λcs=0.76335 87786 26 K·m↑2/W ΔTeq=2.73816 79389 3 K ]
'ROOT(ⒺClimate Sensitivity;[λcs;ΔTeq];[1_(K*m^2/W);1_K])'
```

* To calculate: `[λcs;ΔF]` (Sensitivity parameter; Forcing) that warms by 1.5 K at equilibrium, at the low end of the sensitivity:
```rpl
ECS=2.5_K F2x=3.93_W/m^2 ΔTeq=1.5_K
@ Expecting [ λcs=0.63613 23155 22 K·m↑2/W ΔF=2.358 W/m↑2 ]
'ROOT(ⒺClimate Sensitivity;[λcs;ΔF];[1_(K*m^2/W);1_W/m^2])'
```

#### Energy Budget

The energy budget of the Earth as the IPCC writes it: a forcing leaves an
imbalance at the top of the atmosphere, which the warming of the surface reduces
through the feedbacks. Measured over the industrial era, the three terms give an
estimate of the sensitivity [8].

* Main results: the net feedback parameter `αfb`, negative for a stable climate,
  from the imbalance `ΔN`, the forcing `ΔF` and the warming `ΔT`; the
  equilibrium climate sensitivity `ECS`, the warming at which the imbalance of a
  doubling vanishes; and the transient climate response `TCR`, the warming at
  the time of a doubling that takes 70 years.
* The report assesses a feedback parameter of −1.16 W/(m²·K) from the
  understanding of the processes, with a very likely range from −1.81 to −0.51,
  and a transient response of 1.8 K, likely between 1.4 and 2.2 K.

* To calculate: `[αfb;ECS;TCR]` (Feedback parameter; Sensitivity; Transient response) from the changes between 1850-1900 and 2006-2019: an imbalance of 0.59 W/m², a forcing of 2.20 W/m² and a warming of 1.03 K. With the uncertainties, the report finds 2.5 K, between 1.6 and 4.8, and 1.9 K, between 1.3 and 2.7 [8]:
```rpl
ΔN=0.59_W/m^2 ΔF=2.20_W/m^2 ΔT=1.03_K F2x=3.93_W/m^2
@ Expecting [ αfb=-1.56310 67961 2 W/(m↑2·K) ECS=2.51422 36024 8 K TCR=1.83995 45454 5 K ]
'ROOT(ⒺEnergy Budget;[αfb;ECS;TCR];[-1_W/(m^2*K);1_K;1_K])'
```

* To calculate: `[ΔN;ECS]` (Imbalance; Sensitivity) with the feedback parameter of −1.16 W/(m²·K): the imbalance that is left when the surface has warmed by 2 K under a doubling of the CO₂, and the warming at which it vanishes:
```rpl
αfb=-1.16_W/(m^2*K) ΔF=3.93_W/m^2 F2x=3.93_W/m^2 ΔT=2_K
@ Expecting [ ΔN=1.61 W/m↑2 ECS=3.38793 10344 8 K ]
'ROOT(ⒺEnergy Budget;[ΔN;ECS];[1_W/m^2;1_K])'
```

#### Warming Response

The ocean delays the warming. In the simplest model, one layer of water of
uniform temperature takes up the heat, and the surface approaches its
equilibrium with a time constant.

* Main results: the time constant `τcl` and the warming `ΔTs` after a time `tyr`
  under a constant forcing `ΔF`, from the depth `hmix` of the layer of water
  that warms.
* Steps: the sensitivity parameter `λcs` and the heat capacity `Chc` of the
  layer per unit area, with 4.184 MJ/(m³·K) for water.
* This is an illustration, not a projection: the deep ocean goes on taking heat
  for centuries, which one layer does not show.

* To calculate: `[λcs;Chc;τcl;ΔTs]` (Sensitivity parameter; Heat capacity; Time constant; Warming) ten years after a doubling of the CO₂, for a layer of 100 m and a sensitivity of 3 K:
```rpl
ECS=3_K F2x=3.93_W/m^2 ΔF=3.93_W/m^2 hmix=100_m tyr=10_yr
@ Expecting [ λcs=0.76335 87786 26 K·m↑2/W Chc=418 400 000. J/(m↑2·K) τcl=10.12105 30111 yr ΔTs=1.88308 23376 9 K ]
'ROOT(ⒺWarming Response;[λcs;Chc;τcl;ΔTs];[1_(K*m^2/W);1_(J/(m^2*K));1_yr;1_K])'
```

* To calculate: `[λcs;Chc;τcl;tyr]` (Sensitivity parameter; Heat capacity; Time constant; Time) to reach 2 K under the same forcing, with a layer of 300 m:
```rpl
ECS=3_K F2x=3.93_W/m^2 ΔF=3.93_W/m^2 hmix=300_m ΔTs=2_K
@ Expecting [ λcs=0.76335 87786 26 K·m↑2/W Chc=1.2552⁳⁹ J/(m↑2·K) τcl=30.36315 90332 yr tyr=33.35733 96366 yr ]
'ROOT(ⒺWarming Response;[λcs;Chc;τcl;tyr];[1_(K*m^2/W);1_(J/(m^2*K));1_yr;10_yr])'
```

### Carbon & Methane

The budgets of the two main greenhouse gases that human activities emit: where
the carbon dioxide goes, how long the emissions can last, and the balance
between the sources and the sinks of methane.

Entries: [Carbon Units](#carbon units),
[Carbon Budget](#carbon budget),
[Remaining Carbon Budget](#remaining carbon budget),
[Cumulative Emissions](#cumulative emissions),
[Methane Budget](#methane budget) and
[Methane Decay](#methane decay).

#### Carbon Units

The carbon of the atmosphere is counted in three ways: in ppm of CO₂, in
gigatonnes of carbon, GtC, and in gigatonnes of carbon dioxide, GtCO₂ [3].

* Main results: the mass of carbon `mC` and the mass of carbon dioxide `mCO2`
  for a change `ΔCppm` of the abundance of CO₂ in the atmosphere, in ppm; or the
  reverse.
* One ppm is 2.124 GtC, and one tonne of carbon makes 3.664 tonnes of CO₂.

* To calculate: `[mC;mCO2]` (Carbon; Carbon dioxide) for 1 ppm:
```rpl
ΔCppm=1
@ Expecting [ mC=2.124 Gt mCO2=7.78233 6 Gt ]
'ROOT(ⒺCarbon Units;[mC;mCO2];[1_Gt;1_Gt])'
```

* To calculate: `[ΔCppm;mCO2]` for the 7.9 GtC that the atmosphere gained in 2024. The source gives 3.73 ppm [3]:
```rpl
mC=7.9_Gt
@ Expecting [ ΔCppm=3.71939 73634 7 mCO2=28.9456 Gt ]
'ROOT(ⒺCarbon Units;[ΔCppm;mCO2];[1;1_Gt])'
```

#### Carbon Budget

The carbon budget of a year: what the fossil fuels and the changes of land use
emit either stays in the atmosphere or is taken up by the ocean and by the land
[3].

* Main results: the budget imbalance `Bim`, what the independent estimates of
  the five terms leave unexplained, and the airborne fraction `AF`, the share of
  the emissions that stays in the atmosphere.
* The terms are the fossil emissions `Efos`, the emissions `Eluc` of land-use
  change, the growth `Gatm` of the atmosphere, the ocean sink `Soc` and the land
  sink `Sld`, in gigatonnes of carbon per year.

* To calculate: `[Bim;AF]` (Imbalance; Airborne fraction) of the decade 2015-2024 [3]:
```rpl
Efos=9.8_Gt/yr Eluc=1.4_Gt/yr Gatm=5.6_Gt/yr Soc=3.2_Gt/yr Sld=2.4_Gt/yr
@ Expecting [ Bim=0 Gt/yr AF=0.5 ]
'ROOT(ⒺCarbon Budget;[Bim;AF];[1_Gt/yr;0.5])'
```

* To calculate: `[Bim;AF]` of 2024, a year when the land took up little. The source gives −1.7 GtC, from terms that are not rounded [3]:
```rpl
Efos=10.3_Gt/yr Eluc=1.3_Gt/yr Gatm=7.9_Gt/yr Soc=3.4_Gt/yr Sld=1.9_Gt/yr
@ Expecting [ Bim=-1.6 Gt/yr AF=0.68103 44827 59 ]
'ROOT(ⒺCarbon Budget;[Bim;AF];[1_Gt/yr;0.5])'
```

#### Remaining Carbon Budget

The warming follows the sum of all the CO₂ emitted: a limit of warming leaves a
budget of emissions, and the emissions of a year tell how long it lasts [3].

* Main result: the time `tleft` that a remaining budget `Brem` lasts at constant
  emissions `Eann`, here in gigatonnes of CO₂.
* The Sixth Assessment Report of the IPCC counted, from the beginning of 2020
  and for one chance in two, 500 GtCO₂ for 1.5 °C, 850 for 1.7 °C and 1350 for 2
  °C [8].

* To calculate: `tleft` (Time left) for the 170 GtCO₂ left at the beginning of 2026 for one chance in two to stay under 1.5 °C, at the 42.2 GtCO₂ of 2025. The source says around 4 years [3]:
```rpl
Brem=170_Gt Eann=42.2_Gt/yr
@ Expecting tleft=4.02843 60189 6 yr
'ROOT(ⒺRemaining Carbon Budget;tleft;1_yr)'
```

* To calculate: `tleft` for the 1055 GtCO₂ left for 2 °C. The source says 25 years [3]:
```rpl
Brem=1055_Gt Eann=42.2_Gt/yr
@ Expecting tleft=25. yr
'ROOT(ⒺRemaining Carbon Budget;tleft;1_yr)'
```

#### Cumulative Emissions

The warming is nearly proportional to the sum of all the CO₂ ever emitted. The
ratio is the transient climate response to cumulative emissions of CO₂, the
TCRE: 0.45 °C for 1000 GtCO₂, likely between 0.27 and 0.63 °C [8].

* Main result: the warming `ΔTce` that cumulative emissions `Ecum` cause, here
  in gigatonnes of CO₂, for a response `TCRE`; or the emissions that a warming
  allows.
* The response is entered in millikelvins per gigatonne: 0.45 °C for 1000 GtCO₂
  is `0.45_mK/Gt`.
* This is why the warming only stops when the net emissions of CO₂ reach zero.

* To calculate: `ΔTce` (Warming) for the 2390 GtCO₂ emitted from 1850 to 2019. The report attributes 1.07 °C to human activities, all gases together [8]:
```rpl
TCRE=0.45_mK/Gt Ecum=2390_Gt
@ Expecting ΔTce=1.0755 K
'ROOT(ⒺCumulative Emissions;ΔTce;1_K)'
```

* To calculate: `Ecum` (Cumulative emissions) of CO₂ alone for the 0.43 K that were left to 1.5 °C. The report keeps 500 GtCO₂ of them, once the warming of the other gases is counted [8]:
```rpl
TCRE=0.45_mK/Gt ΔTce=0.43_K
@ Expecting Ecum=955.55555 5556 Gt
'ROOT(ⒺCumulative Emissions;Ecum;1_Gt)'
```

#### Methane Budget

Methane is destroyed in the atmosphere within about ten years: its abundance
follows the balance between the emissions and this loss [4].

* Main results: the growth `dBch4` of the mass of methane in the atmosphere,
  from the emissions `Ech4` and the loss `Lch4`; the mass `Bch4` for an
  abundance `Mch4`, in ppb; the lifetime `τch4`; and the growth `Mgro` of the
  abundance, in ppb per year.
* The mass per ppb `kch4` is close to 2.75 Tg.

* To calculate: `[dBch4;Bch4;τch4;Mgro]` (Growth of the mass; Mass; Lifetime; Growth of the abundance) for the emissions and the loss of the decade 2010-2019, and the 1912 ppb of 2022. The source gives a growth of 7.6 ppb per year [4]:
```rpl
Ech4=575_Tg/yr Lch4=554_Tg/yr kch4=2.75_Tg Mch4=1912
@ Expecting [ dBch4=21 Tg/yr Bch4=5 258. Tg τch4=9.49097 47292 4 yr Mgro=7.63636 36363 6 yr⁻¹ ]
'ROOT(ⒺMethane Budget;[dBch4;Bch4;τch4;Mgro];[1_Tg/yr;1_Tg;1_yr;1_(1/yr)])'
```

* To calculate: `[dBch4;Bch4;Lch4;Ech4]`, the emissions that would hold the abundance at 1912 ppb, with a lifetime of 9.5 years:
```rpl
Mgro=0_1/yr τch4=9.5_yr kch4=2.75_Tg Mch4=1912
@ Expecting [ dBch4=0. Tg/yr Bch4=5 258. Tg Lch4=553.47368 4211 Tg/yr Ech4=553.47368 4211 Tg/yr ]
'ROOT(ⒺMethane Budget;[dBch4;Bch4;Lch4;Ech4];[1_Tg/yr;1_Tg;1_Tg/yr;1_Tg/yr])'
```

#### Methane Decay

An excess of methane decays with a perturbation lifetime that is longer than the
lifetime of a molecule, because methane slows down its own destruction: 11.8 ±
1.8 years [8].

* Main result: what is left `Mex` of an excess `Mex0` after a time `tyr`, for a
  perturbation lifetime `τpert`; or the time that a decay takes.

* To calculate: `Mex` (Excess left) of an excess of 100 after 20 years:
```rpl
Mex0=100 τpert=11.8_yr tyr=20_yr
@ Expecting Mex=18.36147 88944
'ROOT(ⒺMethane Decay;Mex;10)'
```

* To calculate: `tyr` (Time) for the excess to halve:
```rpl
Mex0=100 Mex=50 τpert=11.8_yr
@ Expecting tyr=8.17913 67306 1 yr
'ROOT(ⒺMethane Decay;tyr;10_yr)'
```

### Emission Metrics

How the emissions of the other greenhouse gases are counted as emissions of CO₂:
with the global warming potential, and with the warming-equivalent emissions
that suit the gases of short lifetime.

Entries: [CO2 Equivalent](#co2 equivalent) and
[Warming Equivalent](#warming equivalent).

#### CO2 Equivalent

The global warming potential of a gas compares the energy that one tonne of it
traps over a time horizon with the one that one tonne of CO₂ traps. It turns a
mass of gas into a mass of CO₂ equivalent.

* Main result: the mass `mCO2e` of CO₂ equivalent for a mass `mgas` of a gas of
  global warming potential `GWP`.
* The Sixth Assessment Report of the IPCC gives, over 20, 100 and 500 years:
  82.5, 29.8 and 10.0 for the methane of fossil origin; 79.7, 27.0 and 7.2 for
  the other methane; 273, 273 and 130 for nitrous oxide [8].
* These potentials are uncertain: 27.0 ± 11 and 79.7 ± 25.8 for methane, 273 ±
  130 for nitrous oxide over 100 years. The choice of the horizon weighs even
  more, since methane stays 11.8 years in the atmosphere and nitrous oxide 109
  years.

* To calculate: `mCO2e` (CO₂ equivalent) of the 575 Tg of methane emitted every year from 2010 to 2019 [4], over 100 years:
```rpl
GWP=27.0 mgas=575_Tg
@ Expecting mCO2e=15.525 Gt
'ROOT(ⒺCO2 Equivalent;mCO2e;1_Gt)'
```

* To calculate: `mCO2e` of the same methane over 20 years: more than the 42.4 Gt of CO₂ emitted in 2024 [3]:
```rpl
GWP=79.7 mgas=575_Tg
@ Expecting mCO2e=45.8275 Gt
'ROOT(ⒺCO2 Equivalent;mCO2e;1_Gt)'
```

#### Warming Equivalent

A gas of short lifetime warms through the change of its emissions more than
through their amount: constant emissions keep the abundance constant, where
constant emissions of CO₂ keep adding. The metric called GWP* counts 28 % of the
emissions, and 4.24 times their change over the last twenty years [8].

* Main result: the warming-equivalent emissions `Ewe` of CO₂, from the emissions
  `Eslg` of the gas now, from its emissions `Eold` twenty years earlier and from
  its global warming potential `GWP` over 100 years.
* For constant emissions of methane, the potential over 100 years alone counts
  3.6 times too much; for a new source, it counts 4.5 times too little during
  twenty years.

* To calculate: `Ewe` (Warming-equivalent emissions) of 575 Tg of methane a year, constant for twenty years: 28 % of the 15.5 Gt of the previous entry:
```rpl
GWP=27.0 Eslg=575_Tg/yr Eold=575_Tg/yr
@ Expecting Ewe=4.347 Gt/yr
'ROOT(ⒺWarming Equivalent;Ewe;1_Gt/yr)'
```

* To calculate: `Eold` (Emissions twenty years earlier) for which the same emissions add no warming: a decrease of 6 % in twenty years is enough:
```rpl
GWP=27.0 Eslg=575_Tg/yr Ewe=0_Gt/yr
@ Expecting Eold=612.97169 8113 Tg/yr
'ROOT(ⒺWarming Equivalent;Eold;500_Tg/yr)'
```

### Kaya

The identity of Yoichi Kaya splits the emissions of CO₂ into four factors that
policies address one by one: the population, the wealth of each person, the
energy that the wealth takes and the carbon that the energy emits.

Entries: [Kaya Identity](#kaya identity) and
[Kaya Growth](#kaya growth).

#### Kaya Identity

The emissions are the product of the population, of the gross domestic product
per person, of the energy intensity of the economy and of the carbon intensity
of the energy [7].

* Main result: the emissions `Fco2` of CO₂, from the population `Pop`, the
  product per person `gpc`, in dollars per year, the energy intensity `eint`, in
  megajoules per dollar, and the carbon intensity `cint`, in kilograms of CO₂
  per megajoule; or any one of the four factors.

* To calculate: `eint` (Energy intensity) of the world in 2018: 33.7 Gt of CO₂ [7], 7.696 billion people and 10 822.57 dollars of 2015 per person [5], 58.0 kg of CO₂ per gigajoule [7]:
```rpl
Fco2=33.7_Gt/yr Pop=7696159728 gpc=10822.57 cint=0.0580
@ Expecting eint=6.97585 47824 1
'ROOT(ⒺKaya Identity;eint;5)'
```

* To calculate: `eint` in 1978: 18.0 Gt of CO₂, 4.283 billion people, 5 843.07 dollars per person and 66.3 kg of CO₂ per gigajoule:
```rpl
Fco2=18.0_Gt/yr Pop=4283309396 gpc=5843.07 cint=0.0663
@ Expecting eint=10.84771 93731
'ROOT(ⒺKaya Identity;eint;5)'
```

#### Kaya Growth

The growth rate of the emissions is close to the sum of the growth rates of the
four factors, as long as they are small.

* Main results: the growth rate `gFco2` of the emissions from those of the
  population `gPop`, of the product per person `ggpc`, of the energy intensity
  `geint` and of the carbon intensity `gcint`, in percent per year; and the mean
  growth rate `gX` of a quantity that goes from `Xini` to `Xend` in `nyr` years.

* To calculate: `gX` (Mean growth rate) of the population from 1978 to 2018 [5]:
```rpl
Xini=4283309396 Xend=7696159728 nyr=40
@ Expecting gX=1.47577 23905
'ROOT(ⒺKaya Growth;gX;1)'
```

* To calculate: `gFco2` (Growth of the emissions) from 1978 to 2018, from the mean growth rates of the four factors found in the same way. The emissions themselves grew by 1.58 % per year:
```rpl
gPop=1.476 ggpc=1.553 geint=-1.098 gcint=-0.334
@ Expecting gFco2=1.597
'ROOT(ⒺKaya Growth;gFco2;1)'
```

### Sea Level

The two causes of the rise of the sea level: the water expands as it warms, and
the ice of the land melts into the ocean.

Entries: [Ocean Thermal Expansion](#ocean thermal expansion) and
[Ice Melt](#ice melt).

#### Ocean Thermal Expansion

A layer of water that warms gets thicker, in proportion to its thickness, to its
warming and to its coefficient of thermal expansion.

* Main result: the rise `Δhsl` of the surface for a warming `ΔTw` of a layer of
  thickness `hw`, with a coefficient of volume expansion `αsw`.
* The coefficient of water is 207·10⁻⁶ per kelvin at 20 °C [7]. It is smaller in
  cold water, and larger under pressure.

* To calculate: `Δhsl` (Rise) for a warming of 0.5 K of the upper 700 m of the ocean:
```rpl
αsw=207E-6_1/K ΔTw=0.5_K hw=700_m
@ Expecting Δhsl=72.45 mm
'ROOT(ⒺOcean Thermal Expansion;Δhsl;1_mm)'
```

* To calculate: `ΔTw` (Warming) of the same layer that raises the sea level by 10 cm:
```rpl
αsw=207E-6_1/K Δhsl=100_mm hw=700_m
@ Expecting ΔTw=0.69013 11249 14 K
'ROOT(ⒺOcean Thermal Expansion;ΔTw;1_K)'
```

#### Ice Melt

The ice of the land that melts spreads over the ocean, which covers 71 % of the
Earth: about 360 gigatonnes of ice raise the sea level by one millimeter [6].

* Main results: the area `Aoc` of the ocean, from the radius `Rpl` of the planet
  and the fraction `foc` that the ocean covers; the rise `Δsl` of the sea level
  for a mass `mice` of melted ice; and the volume `Vice` of that ice, of density
  `ρice`.
* Ice that already floats, or that rests below the sea level, does not count:
  the 30 million km³ of ice of Antarctica would raise the sea by 58 m, not by 76
  m.

* To calculate: `[Aoc;Δsl;Vice]` (Ocean area; Sea level rise; Volume of ice) for the 270 Gt that Greenland and the 150 Gt that Antarctica lose every year. The source says nearly 1.2 mm [6]:
```rpl
foc=0.71 Rpl=6371_km mice=420_Gt ρice=917_kg/m^3
@ Expecting [ Aoc=362 145 775.056 km↑2 Δsl=1.15975 39690 6 mm Vice=458.01526 7176 km↑3 ]
'ROOT(ⒺIce Melt;[Aoc;Δsl;Vice];[1_km^2;1_mm;1_km^3])'
```

* To calculate: `[Aoc;mice;Vice]` (Ocean area; Mass; Volume of ice) for the 7.4 m that the whole ice sheet of Greenland would add. The source gives a volume of 2.9 million km³ [6]:
```rpl
foc=0.71 Rpl=6371_km Δsl=7.4_m ρice=917_kg/m^3
@ Expecting [ Aoc=362 145 775.056 km↑2 mice=2 679 878.73541 Gt Vice=2 922 441.36904 km↑3 ]
'ROOT(ⒺIce Melt;[Aoc;mice;Vice];[1_km^2;1_Gt;1_km^3])'
```
