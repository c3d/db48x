mple # Constants library

The DB48X calculator features a library of constants covering mathematics,
physics, chemistry, astronomy, materials science and computer science.
The built-in constants can be extended using the `config/constants.csv`
configuration file.

## Configuration file

Using the `config/constants.csv` file, users can add their own constants,
or overrule built in constants.

The first column is interpreted as either:
* a menu label (when there is no second column);
* a constant name.

The second column is interpreted as the constant value.

A hierarchy of menus is created by using a forward slash as separator between
the levels in the menu label.

```
"Dates"

"Dates/America"
"IndigenousPeoplesDay",		"14921012_date"
```

Only the deepest menu level may contain constants.
Constants on intermediate levels are ignored.


The constant value can be a single value, as above, or an array containing:
* value;
* standard uncertainty;
* relative uncertainty;
* optionally a label (defaults to the value).

The standard uncertainty follows the GUM (JCGM 100:2008). Where the source gives
a standard deviation or a standard error, it is used as given. Where it gives an
accuracy as ± bounds, the bounds are taken as those of a rectangular
distribution, whose standard uncertainty is the half-width divided by √3
(GUM 4.3.7). The description of each constant says which applies.

```
"Sample"

"C1",	"[ 3 0.5 0.16667 aLabel ]"
"C2",	"[ '1+2' 0.5 1/6 ]"
"C3",	"[ v sv 'sv / v' ]"
```

As shown in the example above, algebraic expressions can be used, which may
refer to other constants, as long as definitions are not circular. Although you
can have user-defined variables in a constant definition, this is not
recommended, in particular because for performance reasons the calculator will
cache the value of constants on first use.


## Mathematics constants

### π constant

The ratio between the circumference and the diameter of a circle.

![Definition of π](img/definition_of_pi.bmp)

### e constant

Euler's constant is the base for the natural logarithm.

![Definition of e](img/definition_of_e.bmp)

### ⅈ constant

The imaginary unit, such that ⅈ²=-1.

The picture below shows imaginary unit ⅈ in the complex plane: Real numbers are
conventionally drawn on the horizontal axis, and imaginary numbers on the
vertical axis.

![Imaginary unit](img/imaginary_unit.bmp)

### ⅉ constant

An alternative notation, often preferred by physicists, for the imaginary unit ⅈ, verifying ⅉ²=-1.

### ∞ constant

Infinity is something that is larger than any natural number.
Its numerical value is an arbitrary large number that is not really infinite.

### ? constant

The undefined constant is used to represent undefined values, such as the result of undefined operations.

### rad constant

This constant defines corresponds to one radian.

### twoπ constant

This constant holds the value of two times [π](#π-constant).

### τ constant

The circle constant tau, equal to 2π (approximately 6.28318). An alias for
[twoπ](#twoπ-constant), tau represents the ratio of a circle's circumference
to its radius. Some mathematicians argue that τ is more natural than π for many
formulas, particularly in trigonometry and angular mathematics.

### angl constant

This constants holds one half-turn expressed in degrees.

### −∞ constant

Minus infinity, the negative counterpart of ∞.
Its numerical value is an arbitrary large negative number that
is not really infinite.

### γ constant

The Euler-Mascheroni constant is a mathematical constant
approximately equal to 0.5772, appearing in analysis and
number theory, notably in the Laurent expansion of the Riemann
zeta function and in integrals involving the natural logarithm.
Its exact nature (rational or irrational) remains unknown.

### ϕ constant

The golden ratio, approximately 1.618033988749895. This is the positive solution
to the equation x² = x + 1, which can also be expressed as (1 + √5)/2. The golden
ratio appears frequently in geometry, art, architecture, and nature. It is the
most irrational of all irrational numbers in the sense that it has the slowest
converging continued fraction expansion.

### Gⓒ constant

Catalan's constant, approximately 0.9159655941772191. This constant appears in
combinatorics and is defined as the alternating sum: G = 1 - 1/9 + 1/25 - 1/49 + ...
= Σ((-1)ⁿ/(2n+1)²). It appears in various mathematical contexts including the
evaluation of certain integrals and series.

### K₀ constant

Khinchin's constant, approximately 2.6854520010653. For almost all real numbers,
the geometric mean of the first n terms in the continued fraction representation
tends to Khinchin's constant as n approaches infinity. This is a remarkable result
in number theory discovered by Aleksandr Khinchin.

### Fα constant

Feigenbaum's alpha constant, approximately 2.5029078750959. This is the
ratio between the diameters of successive circles in the bifurcation diagram
of the logistic map. It is one of the two Feigenbaum constants in chaos theory.

### Fδ constant

Feigenbaum's delta constant, approximately 4.6692016091030. This is the
limiting ratio of each bifurcation interval to the next in the period-doubling
cascade of the logistic map. Together with Fα, this universal constant appears
in many chaotic systems, not just the logistic map.

### δₛ constant

The silver ratio, approximately 2.4142135623731, equal to 1 + √2. Like the golden
ratio, the silver ratio appears in various geometric and mathematical contexts.
It is the positive solution to x² = 2x + 1 and represents the ratio of sides in
a silver rectangle.


## Chemistry constants

### NA constant

Avogradro constant is the number of constituent particles per mole.

Since the redefinition of the mole in 2019, the `NA` constant is therefore
defined as an exact value. [CODATA](#codata)

### k constant

The Boltzmann constant is the proportionality factor that relates the average relative thermal
energy of particles in a gas with the thermodynamic temperature of the gas.

Since the 2019 redefinition of the SI units, the `k` constant is therefore
defined as an exact value. [CODATA](#codata)

### Vm constant

Molar volume of an ideal gas at 1 atmosphere of pressure and 0°C.

By convention, it is chosen as to be the exact result of `R·StdT/StdP`.

### R constant

The universal gas constant is the molar equivalent to the Boltzmann constant,
expressed in units of energy per temperature increment per amount of substance,
rather than energy per temperature increment per particle.

Since the 2019 redefinition of the SI units, the `R` constant is therefore
defined as an exact quantity.

Since the 2019 redefinition of the SI units, the `σ` constant is defined as an
exact result. [CODATA](#codata)

### F constant

Faraday constant. In physical chemistry, the Faraday constant is a
physical constant defined as the quotient of the total electric charge
(`qe`) by the amount (`n`) of elementary charge carriers in any given
sample of matter. It's an exact constant. [CODATA](#codata)

### StdT constant

Standard temperature as defined by IUPAC in 1982.

Standard temperature and pressure (STP) or Standard conditions for temperature
and pressure are various standard sets of conditions for experimental
measurements used to allow comparisons to be made between different sets of
data. The most used standards are those of the International Union of Pure and
Applied Chemistry (IUPAC, used by DB48X) and the National Institute of Standards
and Technology (NIST). Other organizations have established a variety of other
definitions. By convention, it is chosen as the exact value `StdT=273.15_K`.

### StdP constant

Standard pressure as defined by IUPAC in 1982, corresponding to 1 atm

Standard temperature and pressure (STP) or Standard conditions for temperature
and pressure are various standard sets of conditions for experimental
measurements used to allow comparisons to be made between different sets of
data. The most used standards are those of the International Union of Pure and
Applied Chemistry (IUPAC, used by DB48X) and the National Institute of Standards
and Technology (NIST). Other organizations have established a variety of other
definitions. By convention, it is chosen as the exact value `StdP=101.325_kPa`.

### Mu constant

Molar mass constant, defined as one twelfth of the molar mass of carbon-12.

The molar mass of an element or compound is its relative atomic mass (or atomic
weight, noted `Ar`) or relative molecular mass multiplied by the molar mass
constant.

Following the 2019 revision of the SI system, the
[Avogadro constant](#NA-constant) became exact. As a result the molar mass
constant is no longer exactly `1_g/mol`. For internal consistency this value
depends therefore on the mass unit `u` [u-constant](#u-constant) and is
calculated by the following expression: `NA·u`. [CODATA](#codata)

### MC12 constant

Molar mass of carbon-12. Since 1960, mole is the amount of substance of
a system which contains as many elementary entities as there are atoms in
12 gram of carbon-12. Since 2019, the SI definition of mole changed such
that the molar mass of carbone-12 remains nearly but no longer exactly
12 g/mol. For internal consistency this value depends therefore on the
mass unit `u` [u-constant](#u-constant) and is calculated by the following
expression: `12·Mu`. [CODATA](#codata)

### Da constant

The Dalton constant is the unit mass defined as one twelfth the mass of an
unbound neutral atom of carbon-12 in its nuclear and electronic ground state and
at rest. [CODATA](#codata)

### n0 constant

Loschmidt constant or Loschmidt's number is the number of particles
(atoms or molecules) of an ideal gas per volume (the number density),
and usually quoted at standard temperature and pressure. Since 2019 with
the redifinition of the mole, it is calculated exactly as: `NA·Vm`. [CODATA](#codata)

### SoR constant

Sakur-Tetrode constant gives the absolute entropy at an absolute temperature
of `T=1_K` and standard atmospheric pressure `StdP` for one mole of an ideal
monoatomic gas composed of particles of mass equal to the atomic mass constant.

This constant is used in the Sakur-Tetrode equation expression the entropy of a
monoatomic ideal gas in terms of its thermodynamic state. [CODATA](#codata)

### kq constant

This constant expresses the ratio of Boltzmann constant [k](#k-constant) to the
elementary charge [qe](#qe-constant). It has the exact value `kq=k/qe`.


## Physics constants

### ⅉ constant

Notation often used in physics for the imaginary verifying  `ⅉ²=-1`.

### c constant

Speed of light in vaccuum, a universal physical constant that is exactly equal
to 299,792,458 metres per second (by definition of the metre).

According to the [special theory of relativity](http://en.wikipedia.org/wiki/Special_relativity),
`c` is the upper limit for the speed at which conventional matter or energy
(and thus any signal carrying information) can travel through space.

The [theory of incomplete measurements](http://physics.dinechin.org) presents
space and time as having no existence on their own. We only derive them from
*measurements* of distance and duration made using photons. In that viewpoint,
`c` is the limit of what can be measured using photons. Anything travelling
faster than light is indistinguishable from anti-matter. This is illustrated by
the thought experiment known (or not) as the *bat and the supersonic jet*.
This little tidbit is only mentioned here because this particular theory was
devised by the primary author of DB48X.

### G constant

The gravitational constant is an empirical physical constant involved in the
calculation of gravitational effects in Sir Isaac Newton's law of universal
gravitation and in Albert Einstein's theory of general relativity.

According to Newton's law of universal gravitation, the magnitude of the
attractive force `F` between two bodies each with a spherically symmetric
density distribution is directly proportional to the product of their masses,
`m₁` and `m₂`, and inversely proportional to the square of the distance, `r`,
directed along the line connecting their centres of mass [CODATA](#codata):

![Newton Gravitation](img/NewtonGravitation.bmp)

### g constant

Acceleration of Earth gravity, equivalent to the free-fall acceleration.
Its value is exactly defined by convention as `g=9.80665_m/s²`.  It is also
a comparative units for the common concept of g-force.

### σ constant

Stefan-Boltzmann constant, the factor of proportionality in the Stefan-Boltzmann
law describing the intensity of the thermal radiation emitted by matter in terms
of that matter's temperature.

For an ideal absorber/emitter or black body, the Stefan–Boltzmann law states
that the total energy radiated per unit surface area per unit time (also known
as the radiant exitance) is directly proportional to the fourth power of the
black body's temperature, T:`M°=σ·T⁴`. [CODATA](#codata)

### ε₀ constant

Vacuum permittivity, commonly denoted ε₀ (pronounced "epsilon nought" or
"epsilon zero"), is the value of the absolute dielectric permittivity of
classical vacuum. It may also be referred to as the permittivity of free space,
the electric constant, or the distributed capacitance of the vacuum. It is an
ideal (baseline) physical constant. It is a measure of how dense of an electric
field is "permitted" to form in response to electric charges and relates the
units for electric charge to mechanical quantities such as length and force.
Its value depends on the vaccuum permeability constant `μ0`. [CODATA](#codata)

### μ₀ constant

The vacuum magnetic permeability (variously vacuum permeability, permeability of
free space, permeability of vacuum, magnetic constant) is the magnetic
permeability in a classical vacuum. It is a physical constant, conventionally
written as μ₀ (pronounced "mu nought" or "mu zero"). It quantifies the strength
of the magnetic field induced by an electric current. Its value depends on the
fine structure constant measurement `α`. [CODATA](#codata)

### ke constant

Coulomb constant as it appears in the expression of the Coulomb force:
`Fe=ke·q1·q2/r^2`. Its value depends on the vacuum permittivity `ε0`. [CODATA](#codata)

### Z₀ constant

Vaccuum characteristic impedance, also called impedance of free space.

This constant relates the magnitudes of the electric and magnetic fields of
electromagnetic radiation travelling through free space: `Zo=|E|/|H|`. Its
value depends on the vacuum permittivity `μ0`. [CODATA](#codata)

### ε₀q constant

Ratio of the vacuum permittivity to the elementary charge: `ε₀q=ε₀/qe`.
Its uncertainty is inherited from `ε₀`. [CODATA](#codata)

### qε₀ constant

Product of the vacuum permittivity by the elementary charge: `qε₀=ε₀·qe`.
Its uncertainty inherited from `ε₀`. [CODATA](#codata)

### I₀ constant

The reference sound intensity corresponds to the level of the intensity
of a sound relative to a minimal reference value, most often expressed
in decibels `dB`. `I₀=1E-12 w/m²` corresponds then to `β=0_dB` in the
definition `β=10·LOG10(I/I₀)`. By convention it has an exact value.


## Mass constants

This section documents the mass of fundamental particles.

### u constant

Unified atomic mass unit.

A unit of mass defined as one twelfth of the mass of an unbound neutral atom of
carbon-12 in its nuclear and electronic ground state and at rest. It is a non-SI
unit accepted for use with SI. It is identical to the
[Dalton](#dalton constant). Its value is calculated from the measured constants
`α`, `R∞` and `Are` as `u=2·h·R∞/(α²·c·Are)`, so that it follows any update of
these measurements, and so does its uncertainty. [CODATA](#codata)

### uc² constant

Energy equivalent of the atomic mass unit. This is the energy equivalent of
one atomic mass unit (u) according to Einstein's mass-energy equivalence
E = mc². The value is calculated as `u·c²` where c is the speed of light, and
its relative uncertainty is the one of `u`. This constant
is useful for converting between mass units and energy units in nuclear and
particle physics, with a value of approximately 1.492×10⁻¹⁰ J or about 931.5 MeV. [CODATA](#codata)

### me constant

Electron mass. In particle physics, the electron mass is the mass of a
stationary electron, also known as the invariant mass of the electron and it is
one of the fundamental constants of physics. Its value is closely related to
the unit mass measurement through the electron relative atomic mass:
`me=u·Ar(e)` where `Ar(e)`, i.e. [Are](#Are-constant), is determined
iteratively by frequency measurements using Penning trap. Its value can also be
calculated with the fine structure constant `α` and the Rysberg constant `R∞`. [CODATA](#codata)

### mn constant

Neutron mass. Its value is calculated as `mn=Ar(n)·u` from the measured neutron
relative atomic mass [Arn](#arn-constant). [CODATA](#codata)

### mp constant

Mass of the proton, which is the hydrogen H-1 nucleus. Its value is calculated
as `mp=Ar(p)·u` from the measured proton relative atomic mass
[Arp](#arp-constant). [CODATA](#codata)

### mH constant

Hydrogen mass measurement. The electrically neutral hydrogen H-1
atom contains a single positively charged proton in the nucleus, and
a single negatively charged electron bound to the nucleus by the Coulomb
force. Its value is measured by spectrometry.

Its value can be determined from the calculation of the electron rest mass `me`
and the measurement of the electron relative atomic mass `Ar(e)`
[Are-constant](#Are-constant) (that is, the mass of electron divided by the
atomic mass constant). [CODATA](#codata)

### mD constant

Mass of the neutral deuterium atom which is a stable isotope of hydrogen.
The electrically neutral deuterium atom H-2 (also known as heavy hydrogen)
contains a single positively charged proton and a neutron in the nucleus,
and a single negatively charged electron bound to the nucleus by the
Coulomb force. Precise measurements of deuterium is obtained by
spectrometry. [CODATA](#codata)

### mT constant

Mass of the neutral tritium atom which is an unstable isotope of hydrogen
H-3 . Its nucleus contains a single positively charged proton and two
neutrons, surrounded by a single negatively charged electron bound to
the nucleus by the Coulomb force. Its mass is measured by spectrometry. [CODATA](#codata)

### mHe constant

Mass of the neutral helium atom. The electrically neutral helium atom
He-4 contains two positively charged protons and two neutrons, and two
negatively charged electrons bound to the nucleus by the Coulomb force.
Its mass is measured by spectrometry. [CODATA](#codata)

### mμ constant

Mass of the muon which is an unstable elementary particle similar
to the electron (both are classified as leptons), with an electric
charge of `−qe` and spin -1/2, but with a much greater mass. Its mass
is evaluated from energy conservation budget in pair creation reaction.
The value in kilograms is calculated as `mμ=Arμ·u` from the relative mass
[Arμ](#arμ-constant). [CODATA](#codata)

### mτ constant

Mass of the tau which is an elementary particle similar to the
electron (both are classidief as leptons), with an electric charge
of `−qe` and spin -1/2, but it is heaviest of leptons. Its mass is
evaluated from energy conservation budget in pair creation reaction.
The value in kilograms is calculated as `mτ=Arτ·u` from the relative mass
[Arτ](#arτ-constant). [CODATA](#codata)

### mpme constant

Dimensionless ratio between the mass of the proton `mp` and the mass
of the electron `me`. Currently, the most precise measurements of the
charge-to-mass ratio of a proton still use a magnetic field like Thompson
did, but rely on measuring (cyclotron) frequencies rather than deflection. [CODATA](#codata)

### mnmp constant

Neutron-to-proton mass ratio. This dimensionless constant represents
the ratio of the neutron mass `mn` to the proton mass `mp`, with a value
of approximately 1.00137841946. It is calculated as `Arn/Arp`. This ratio is slightly greater than 1,
reflecting that the neutron is slightly heavier than the proton. This
mass difference is crucial in nuclear physics and explains why free neutrons
are unstable and undergo beta decay with a half-life of about 10 minutes,
while protons bound in nuclei are stable. [CODATA](#codata)

### Are constant

Electron relative atomic mass. The experimental value of the electron
relative atomic mass is an important dimensionless constant (usually noted
as `Ar(e)`) which is needed to calculate the unit mass value `u`
[u-constant](#u-constant). According to COTATA2022, it is a quantity which
is determined iteratively by frequency measurements using Penning trap. [CODATA](#codata)

### Arn constant

Neutron relative atomic mass, usually noted as `Ar(n)`. This measured
dimensionless constant is the ratio of the neutron mass to the atomic mass
constant `u`. The value of `mn` is calculated from it. [CODATA](#codata)

### Arp constant

Proton relative atomic mass, usually noted as `Ar(p)`. This measured
dimensionless constant is the ratio of the proton mass to the atomic mass
constant `u`. The value of `mp` is calculated from it. [CODATA](#codata)

### Arμ constant

Muon relative atomic mass, that is the muon mass in atomic mass units `u`. The
value of `mμ` in kilograms is calculated from it. [CODATA](#codata)

### Arτ constant

Tau relative atomic mass, that is the tau mass in atomic mass units `u`. The
value of `mτ` in kilograms is calculated from it. [CODATA](#codata)

### mQtop constant

The top quark is the heaviest known elementary particle and decays before
it can hadronize. Its mass is measured at particle colliders via decay
product reconstruction. [Particle Data Group 2024](#particle-data-group-2024)

### mQbot constant

Bottom quark mass (also called beauty quark). It is a heavy quark whose
mass is determined from quarkonium spectroscopy and lattice QCD
calculations. [Particle Data Group 2024](#particle-data-group-2024)

### mQcha constant

Charm quark mass. A heavy quark whose mass is determined from charmonium
spectroscopy and QCD sum rules. [Particle Data Group 2024](#particle-data-group-2024)

### mQstr constant

Strange quark mass. A light quark whose mass is determined from QCD sum
rules and lattice calculations. Value in `MeV/c²`. [Particle Data Group 2024](#particle-data-group-2024)

### mQdwn constant

Down quark mass. One of the two lightest quarks forming ordinary matter.
Its mass is determined from lattice QCD calculations. Value in `MeV/c²`. [Particle Data Group 2024](#particle-data-group-2024)

### mQup constant

Up quark mass. The lightest quark and a constituent of protons and neutrons.
Its mass is determined from lattice QCD calculations. Value in `MeV/c²`. [Particle Data Group 2024](#particle-data-group-2024)

### mνmax constant

Maximum neutrino mass upper bound from the KATRIN experiment (April 2025),
expressed in `eV/c²`. Neutrino mass is non-zero but extremely small; only
upper bounds are currently measurable. [Particle Data Group 2024](#particle-data-group-2024)

### mνmin constant

Minimum neutrino mass lower bound consistent with neutrino oscillation
experiments, expressed in `eV/c²`. [Particle Data Group 2024](#particle-data-group-2024)

### mHig constant

Combined measurement of the Higgs boson mass from the `H → γγ` and
`H → ZZ* → 4ℓ` (4 leptons) decay channels with the ATLAS detector using 7,
8 and 13 TeV proton-proton collision data. [Reference 15](#reference-15)

### mW constant

The new 2026 CMS measurement, the W boson mass is considered the most precise
single measurement to date at the LHC and strongly confirms the Standard Model,
decreasing the likelihood that the 2022 CDF II result indicated new physics. [Reference 16](#reference-16)

### mZ° constant

The measured value of the Z° boson mass is determined primarily by the scan
method performed at e+e- colliders (LEP) using: resonance scan, cross-section
mapping & Breit-Wigner fit. [Reference 17](#reference-17)


## Electromagnetism constants

### qe constant

The elementary electric charge is a fundamental physical constant, defined as
the electric charge carried by a single proton or, equivalently, the magnitude
of the negative electric charge carried by a single electron, which has charge
`−qe`.

In the SI system of units, the value of the elementary charge is exactly defined
as `qe=1.602176634⁳⁻¹⁹` coulombs. Since the 2019 redefinition of SI base units,
the seven SI base units are defined by seven fundamental physical constants, of
which the elementary charge is one. As a consequence of this change, the value
of that constant in DB48X differs from the value in the HP50G, which named it q,
with value `1.60217733⁳⁻¹⁹` coulombs. [CODATA](#codata)

### λ₀ constant

Photon wavelength. Photon energy can be expressed using any unit of energy
such as the electronvolt (eV) or the Joule (J). For short wavelength sources,
researchers often discuss photon energies in units of eV (or keV for hard
X-rays) out of convenience.  The SI definition for 1 eV derives from the
[definitional value of the electron charge](#me-constant). Photon energy `E`
in eV can be computed from wavelength `λ` in nm as: `E=λ0/λ`. This is an
exact constant.

### f₀ constant

Photon frequency. This is the exact frequency associated to the
[photon wavelength λ0][#λ₀-constant].

### ge constant

Electron g-factor. It is a dimensionless quantity that characterizes
the magnetic moment and angular momentum of an electron. It is the
ratio of the magnetic moment (or, equivalently, the gyromagnetic ratio)
of the electron to that expected of a classical particle of the same
charge and angular momentum. The electron g-factor is one of the most
precisely measured values in physics. [CODATA](#codata)

### R∞ constant

Rydberg constant. In spectroscopy, the Rydberg constant is a physical
constant relating to the electromagnetic spectra of an atom. The constant
first arose as an empirical fitting parameter in the Rydberg formula for
the hydrogen spectral series, but Niels Bohr later showed that its value
is related to more fundamental constants according to his model of the
atom. The Rydberg constant value is inferred from measurements of atomic
transition frequencies in three different atoms (hydrogen, deuterium,
and antiprotonic helium). [CODATA](#codata)

### qme constant

Ratio between the electron charge `qe` and its mass `me`. The uncertainty
of `qme` dépends on the one of `me`. [CODATA](#codata)

### μe constant

Electron magnetic moment. The electron magnetic moment, or more
specifically the electron magnetic dipole moment, is the magnetic
moment of an electron resulting from its intrinsic properties of spin
and electric charge. Its angular momentum comes from two types of
rotation: spin and orbital motion. Therefore an external magnetic field
exerts a torque on the electron magnetic moment revealing its existence.
It's a measured quantity. [CODATA](#codata)

### μeμB constant

Electron magnetic moment to Bohr magneton ratio. This dimensionless
constant represents the ratio of the electron magnetic moment `μe` to
the Bohr magneton `μB`, with a value of approximately -1.00115965218046.
The value being very close to -1 (but not exactly -1) is a consequence
of quantum electrodynamics (QED) corrections. The small deviation from
-1 is due to the anomalous magnetic dipole moment of the electron, which
has been calculated and measured to extraordinary precision and serves
as one of the most stringent tests of QED theory. [CODATA](#codata)

### μp constant

Proton magnetic moment. It is the magnetic dipole moment of the proton
resulting from its intrinsic properties of spin and electric charge. Its
angular momentum comes from two types of rotation: spin and orbital motion.
Therefore an external magnetic field exerts a torque on the proton magnetic
moment revealing its existence. It's a measured quantity.

### μn constant

Neutron magnetic moment. It is the magnetic dipole moment of the meutron
resulting from its intrinsic properties of spin. Normally it sould be
zero for an elementary neutral particle because of zero charge. The fact
that it was non-vanishing prooves that the neutron is a composite particle.
Its angular momentum comes from two types of rotation: spin and orbital
motion. Therefore an external magnetic field exerts a torque on the
neutron magnetic moment revealing its existence.
It's a measured quantity. [CODATA](#codata)

### μμ constant

Muon magnetic moment. It is the magnetic dipole moment of the meutron
resulting from its intrinsic properties of spin and electric charge.
Its angular momentum comes from two types of rotation: spin and orbital
motion. Therefore an external magnetic field exerts a torque on the muon
magnetic moment revealing its existence. It's a measured quantity. [CODATA](#codata)

### μB constant

Bohr magneton. In atomic physics, the Bohr magneton is a physical constant
and the natural unit for expressing the magnetic moment of an electron caused
by its orbital or spin angular momentum. In SI units, the Bohr magneton
depends on the electron mass `me`. [CODATA](#codata)

### μN constant

The nuclear magneton is a physical constant of magnetic moment. It
is the standard unit used to measure the magnetic dipole moment of
atomic nuclei and nucleons (protons and neutrons), essentially acting
as a scale to quantify their magnetic strength. Defined in SI units,
it depends on the measured value of the proton mass `mp`. [CODATA](#codata)

### γe constant

Electron gyromagnetic ratio. It is the ratio of the electron's magnetic
moment to its angular momentum. It can be used to determine the direction
of precession and the resonance frequency of an electron in a magnetic
field. Its value depends on the electron magnetic moment `μe`. [CODATA](#codata)

### γp constant

Proton gyromagnetic ratio. It is the ratio of the proton's magnetic
moment to its angular momentum. It can be used to determine the direction
of precession and the resonance frequency of a proton in a magnetic field.
Its value depends on the proton magnetic moment `μp`. [CODATA](#codata)

### γn constant

Neutron gyromagnetic ratio. It is the ratio of the Neutron's magnetic
moment to its angular momentum. It is a characteristic of the neutron's
nuclear spin and its sign determines the direction of precession. Its
value depends on the neutron magnetic moment `μn`. [CODATA](#codata)

### c1 constant

First radiation constant. This constant appears in the Radiance
expression of the Planck's law: `Bλ(λ;T)=c1/λ^5/EXPM1(c2/λT)`.
It's an exact constant. [CODATA](#codata)

### c2 constant

Second radiation constant. This constant appears in the Radiance
expression of the Planck's law: `Bλ(λ;T)=c1/λ^5/EXPM1(c2/λT)`.
It's an exact constant. [CODATA](#codata)

### c3 constant

Wien's constant also knowm as the third radiation constant. In physics, Wien's
displacement law states that the black-body radiation curve for different
temperatures will peak at different wavelengths that are inversely proportional
to the temperature. The shift of that peak is a direct consequence of the
Planck radiation law, which describes the spectral brightness or intensity of
black-body radiation as a function of wavelength at any given temperature.
However, it had been discovered by German physicist Wilhelm Wien several years
before Max Planck developed that more general equation, and describes the
entire shift of the spectrum of black-body radiation toward shorter
wavelengths as temperature increases.

Formally, the wavelength version of Wien's displacement law states that the
spectral radiance of black-body radiation per unit wavelength, peaks at the
wavelength `λpeak=c3/T` where `T` is absolute temperature. From a theoretic
expression (using Lambert W function), it's an exact constant. [CODATA](#codata)

### c3f constant

Wien's frequency constant is the frequency version of the third radiation
constant. In physics, Wien's frequency displacement law states that the
black-body radiation curve for different temperatures will peak at different
frequencies that are directly proportional to the temperature. The shift of
that peak is a direct consequence of the Planck radiation law, which describes
the spectral brightness or intensity of black-body radiation as a function
of frequency at any given temperature.

Formally, the frequency version of Wien's displacement law states that the
spectral radiance of black-body radiation per unit frequency, peaks at the
frequency `fpeak=Ⓒc3f·T` where `T` is absolute temperature. From a theoretic
expression (using Lambert W function), it's an exact constant. [CODATA](#codata)

### Rk constant

Von Klitzing constant. It appears in the expression of the Hall resistance
`Rxy=Rk/ν` (`ν` being either an integer or a fraction) of the quantum Hall
effect, a quantized version of the Hall effect which is observed in
two-dimensional electron systems subjected to low temperatures and strong
magnetic fields. It's an exact constant. [CODATA](#codata)

### G0 constant

Conductance quantum constant. It is the quantized unit of electrical
conductance. It is required when measuring the conductance of a quantum
point contact, and also, it appears explicitly in the Landauer formula:
`G(μ)=G0·ΣTn(μ) sum over n` which relates the electrical conductance of
a quantum conductor to its quantum properties. It's an exact constant. [CODATA](#codata)

### G0F constant

Fermi reduced coupling constant. It is a fundamental physical constant
that represents the strength of the weak nuclear interaction, essentially
indicating how readily particles can interact via the weak force; a
larger value signifies a stronger interaction, and it is a key parameter
in the Standard Model of particle physics, primarily used to calculate
the decay rates of particles involved in weak interactions like beta
decay. It's a measured quantity. [CODATA](#codata)

### ø constant

Magnetic flux quantum. The (superconducting) magnetic flux quantum is a
combination of fundamental physical constants: the Planck constant `h`
and the electron charge `qe`. Its value is, therefore, the same for
any superconductor. It's an exact constant. [CODATA](#codata)

### KJ constant

Josephson constant. The Josephson constant is a constant of
proportionality that relates the potential difference across a
Josephson junction to the frequency of irradiation. It's also
the inverse of the magnetic flux quantum `ø`. It's an exact
constant. [CODATA](#codata)

### Kc constant

Quantum of circulation constant. It represents the discrete unit
of circulation in a superfluid, meaning that such circulation around
a vortex can only occur in multiples of this value. The existence
of quantum vortices was first predicted by Lars Onsager in 1949 in
connection with superfluid helium. It is defined as the ratio of
Planck's constant `h` to the mass of the relevant particle `m`
chosen here as the electron. [CODATA](#codata)

## Size constants

Consants describing the size of fundamental particles

### re constant

The classical electron radius. Through the Bohr radius `a0`, it
depends on fine structure constant `α`. [CODATA](#codata)

### rp constant

Proton charge radius. A direct measure of the proton radius. Since 2010,
the measure was done using either spectroscopy method with muonic hydrogen,
and then with deuterium atom, or either using a more recent electron-proton
scattering experiment. [CODATA](#codata)

### a0 constant

Bohr radius. The Bohr radius is a physical constant, approximately equal to
the most probable distance between the nucleus and the electron in a hydrogen
atom in its ground state. Its value depends on the vacuum electric
permittivity `ε0`. [CODATA](#codata)


## Scattering constants

Scattering constants for the Compton effect.

### σe constant

The Thomson cross-section. This type of scattering is valid when the field
energy `h·ν` is much less than the rest mass of the electron `m0·c^2`, the
electric field of the incident wave accelerates the charged target-particle,
causing it, in turn, to emit radiation at the same frequency `ν` as the
incident wave, hence the scattering of the wave. Through the classical
electron radius `re`, its value depends on fine structure constant `α`. [CODATA](#codata)

### λc constant

Electron Compton wavelength. The Compton wavelength is a quantum
mechanical property of a particle, defined as the wavelength of a
photon whose energy is the same as the rest energy of that particle
(based on the mass–energy equivalence). The standard Compton wavelength
`λ` of a particle of mass `m` is given by `λ=h/(m·c)`. Since it is
defined here for the electron, it depends on the value of the electron
mass `me`. [CODATA](#codata)

### λcp constant

Proton Compton wavelength. The Compton wavelength is a quantum
mechanical property of a particle, defined as the wavelength of
a photon whose energy is the same as the rest energy of that particle
(based on the mass–energy equivalence). The standard Compton wavelength
`λ` of a particle of mass `m` is given by `λ=h/(m·c)`. Since it is
defined here for the proton, it depends on the measured value of the
proton mass `mp`. [CODATA](#codata)

### λcn constant

Neutron Compton wavelength. The Compton wavelength is a quantum
mechanical property of a particle, defined as the wavelength of
a photon whose energy is the same as the rest energy of that particle
(based on the mass–energy equivalence). The standard Compton wavelength
`λ` of a particle of mass `m` is given by `λ=h/(m·c)`. Since it is
defined here for the neutron, it depends on the measured value of the
neutron mass `mn`. [CODATA](#codata)

### λcμ constant

Muon Compton wavelength. The Compton wavelength is a quantum
mechanical property of a particle, defined as the wavelength of
a photon whose energy is the same as the rest energy of that particle
(based on the mass–energy equivalence). The standard Compton wavelength
`λ` of a particle of mass `m` is given by `λ=h/(m·c)`. Since it is
defined here for the muon particle, it depends on the measured value of
the muon mass `mμ`. [CODATA](#codata)

### λcτ constant

Tau Compton wavelength. The Compton wavelength is a quantum
mechanical property of a particle, defined as the wavelength of
a photon whose energy is the same as the rest energy of that particle
(based on the mass–energy equivalence). The standard Compton wavelength
`λ` of a particle of mass `m` is given by `λ=h/(m·c)`. Since it is
defined here for the tau particle, it depends on the measured value of
the tau mass `mτ`. [CODATA](#codata)


## Quantum constants

### h constant

The Planck constant is a fundamental physical constant that appears in quantum
mechanics. A photon's energy is equal to its frequency multiplied by the Planck
constant (`E=h·ν`), and the wavelength of a matter wave equals the Planck
constant divided by the associated particle momentum (`λ=h/p`). Since the 2019
SI redefinition, it has an exact value. [CODATA](#codata)

### ℏ constant

The reduced Planck constant, ℏ, also known as the Dirac Constant, is
exactly defined as `ℏ=h/2π`. [CODATA](#codata)

### α constant

Fine-structure constant. In physics, the fine-structure constant, also known as
the Sommerfeld constant, commonly denoted by α (the Greek letter alpha), is a
fundamental physical constant which quantifies the strength of the
electromagnetic interaction between elementary charged particles. It is measured
by observing the recoil frequency of atoms, like cesium or rubidium, when they
absorb a photon, essentially gauging how strongly the atoms recoil, which
provides an accurate determination of the constant's value using high precision
measurements achieved through techniques like matter-wave interferometry.

It is a dimensionless quantity, independent of the system of units used, which
is related to the strength of the coupling of an elementary charge `qe` with
the electromagnetic field. [CODATA](#codata)

### ΔfCs constant

Caesium (Cs) hyperfine transition. It is the transition between the two
hyperfine ground states of the caesium atom. The frequency `ΔfCs` of this
transition is used to define the second as the official time unit of the
International System of Units (SI): one second is therefore the duration
of exactly 9192631770 cycles of this radiation. It represents the "tick"
of an extremely accurate atomic clock based on the properties of the
Caesium atom. By convention this constant is exact. [CODATA](#codata)

### θw constant

The weak mixing angle or Weinberg angle. It is a parameter in the
Weinberg–Salam theory of the electroweak interaction, part of the
Standard Model of particle physics. It is the angle by which spontaneous
symmetry breaking rotates the original W0 and B0 vector boson plane,
producing as a result the Z0 boson, and the photon. Its value is
calculated from the mesurement of the following dimensionless parameter
for the W and Z bosons: `(sinθw)^2 = 1 - (mW/mZ)^2 = 0.22305 ± 0.00023`. [CODATA](#codata)

### Lpl constant

Planck length unit. As an attempt to devise a universal and natural units
system, the Planck units are combinations of basic universal constants. It
is the smallest distance that can be measured, and it represents the
scale at which quantum gravity effects become dominant. It is the distance
travelled by light during one Planck time `Tpl`. Its value depends on the
measured value of the gravitational constant `G`. [CODATA](#codata)

### Tpl constant

Planck time unit. As an attempt to devise a universal and natural units
system, the Planck units are combinations of basic universal constants.
It is the shortest time interval that can be measured and it is fundamental
in the study of the universe beginning. It is the time required for light
to travel one Planck length `Lpl`. Its value depends on the measured value
of the gravitational constant `G`. [CODATA](#codata)

### Mpl constant

Planck mass unit. As an attempt to devise a universal and natural units
system, the Planck units are combinations of basic universal constants.
It can be viewed as the mass of a black hole with a Swarzhchild radius
of 2 Planck lengths (`rs=2·Lpl`) or, the minimum mass of a black hole
is one half of the Planck mass, the latter having a Planck Length radius.
Its value depends on the measured value of the gravitational constant
`G`. [CODATA](#codata)

### Epl constant

Planck energy unit. As an attempt to devise a universal and natural units
system, the Planck units are combinations of basic universal constants.
According to the mass-energy equivalence: `Epl=Mpl·c^2` it is the energy
equivalent to the Planck mass. Considered to be the smallest possible unit
of energy, which is theoretically meaningful within the framework of quantum
gravity, where both effects of quantum mechanics and general relativity
become significant; and also the energy scale at which the universe is thought
to have existed at times near the start of the Big Bang, characterized by
extremely high densities and temperatures. Its value depends on the measured
value of the gravitational constant `G`. [CODATA](#codata)

### T°pl constant

Planck temperature unit. As an attempt to devise a universal and natural
units system, the Planck units are combinations of basic universal constants.
It is the highest temperature that conventional physics can describe. It's a
fundamental limit of quantum mechanics and is considered the temperature of
the universe during the Big Bang when quantum gravity effects became
dominant. Its value depends on the measured value of the gravitational
constant `G`. [CODATA](#codata)

### qpl constant

Planck charge

The Planck charge unit is the natural unit of electric charge in Planck units,
defined as `qpl=√(4π·ε₀·ℏ·c)`. Its value depends on the vacuum permittivity `ε₀`. [CODATA](#codata)

### ppl constant

Planck momentum

The Planck momentum unit is the natural unit of momentum in Planck units, defined
as `ppl=√(ℏ·c³/G)`. Its value depends on the gravitational constant `G`. [CODATA](#codata)

### Fpl constant

Planck force

The Planck force unit is the natural unit of force in Planck units, defined as
`Fpl=c⁴/G`. It is the maximum force postulated in general relativity. Its value
depends on the gravitational constant `G`. [CODATA](#codata)

### ρvpl constant

Planck density

The Planck density unit is the natural unit of density in Planck units, defined
as `ρvpl=c⁵/(ℏ·G²)`. Its value depends on the gravitational constant `G`. [CODATA](#codata)

### Eh constant

Hartree energy constant. It is a unit of energy used in atomic physics
and computational chemistry, which is also used in molecular orbital
calculations. It is approximately the negative electric potential energy
of an electron in a hydrogen atom's ground state, and also approximately
twice the ionization energy of a hydrogen atom. Its value depends on the
measured value of the Rydberg constant `R∞`. [CODATA](#codata)


## Astronomy constants

## Mercury constants

### GM☿ constant

Mercury gravitational parameter

It is measured by radio tracking of spacecraft (Mariner 10, MESSENGER). DE440 publishes no uncertainty: the standard uncertainty, 0.0012 km³/s², is the
one of the MESS160A gravity field in the Planetary Data System.
[Reference 4](#reference-4) [Reference 39](#reference-39)

### M☿ constant

Mercury mass

Mercury's mass, derived from the gravitational parameter `GM☿` and the measured
gravitational constant `G` as `GM☿/G`. The relative uncertainty is carried as
`ⓇG` (the dominant term), so the mass self-corrects whenever `G` is updated. [Reference 4](#reference-4) [Reference 5](#reference-5)

### Req☿ constant

Mercury equatorial radius

It is measured by radar altimetry and spacecraft imaging. [Reference 22](#reference-22)

### Rp☿ constant

Mercury polar radius

Mercury's polar radius is measured by MESSENGER laser altimetry and radio occultations
(best-fit ellipsoid of Perry et al. 2015). It is about 2.3 km smaller than the equatorial radius. [Reference 22](#reference-22)

### f☿ constant

Mercury oblateness

Mercury's oblateness is calculated from its equatorial and polar radii measurement.
Mercury is nearly spherical: its oblateness is about 0.001. [Reference 22](#reference-22)

### ρv☿ constant

Mercury mean density

It is calculated from measurement of its gravitational parameter and volume.
Its high density indicates a large metallic core. [Reference 4](#reference-4) [Reference 22](#reference-22)

### g☿ constant

Mercury surface gravity

It is calculated from measurement of `GM☿` and the equatorial radius
`Req☿`. [Reference 4](#reference-4) [Reference 22](#reference-22)

### Ve☿ constant

Mercury escape velocity

Mercury's escape velocity at the equatorial surface is calculated from
measured quantities. It is the minimum speed needed to break free from
Mercury's gravitational pull and never return. [Reference 4](#reference-4) [Reference 22](#reference-22)

### Prot☿ constant

Mercury sidereal rotation period

Mercury's sidereal rotation period is a measured quantity. It is the true time
it takes to spin 360° on its axis. Mercury is in a 3:2 spin-orbit resonance with
the Sun, rotating three times for every two orbits. [Reference 22](#reference-22)

### ωrot☿ constant

Mercury rotation angular velocity

Mercury's sidereal rotation angular velocity, computed as `2π/Prot☿` from the
sidereal rotation period. The unit is radians per second (`r/s`). [Reference 22](#reference-22)

### ϵ☿ constant

Mercury axial tilt

Mercury's axial tilt (obliquity) is measured from spacecraft observations.
The nearly zero value is consistent with its spin-orbit resonance. It is the
angle of the planet's rotational axis relative to its orbital plane. [Reference 22](#reference-22)

### a☿ constant

Mercury semi-major axis

Mercury's orbital semi-major axis is a measured quantity. It is half the length
of the longest diameter of the elliptical orbit, which is also the average
distance from one of the radii to the orbit.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### e☿ constant

Mercury orbital eccentricity

Mercury's orbital eccentricity is a measured quantity, it is the largest of
all major planets. When different from 0, it is a measure of how much a
planet's elliptical path deviates from a perfect circle.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### i☿ constant

Mercury orbital inclination

Mercury's orbital inclination with respect to the ecliptic plane is a measured
angle.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Ω☿ constant

Mercury longitude of ascending node

Mercury's longitude of the ascending node is a measured angle quantifying the
horizontal orientation of the orbit. It represents where Mercury crosses
northward through Earth's orbital plane.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### ω☿ constant

Mercury argument of perihelion

It is the measured angle between the ascending node (where the orbit crosses
the reference plane northward) and the perihelion (the closest point to the
Sun), measured in the direction of motion.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Porb☿ constant

Mercury orbital period

Mercury's sidereal orbital period — the time to complete one revolution around
the Sun. It is distinct from the rotation period `Prot☿` (the spin period).
Computed from Meeus' Chapter 38 orbital elements and cross-checked against JPL
Horizons. The stored value is a mean orbital period, used as an approximation of
the anomalistic period that governs the recurrence of the perihelion passages
exposed by `T₀☿`. [Reference 27](#reference-27) [Reference 23](#reference-23)

### T₀☿ constant

Mercury time of perihelion passage

Computed, not stored: `T₀☿` evaluates an expression (IFTE) that advances from a
reference perihelion passage (Tp) by whole orbital periods (`Porb☿`) and returns
the most recent perihelion passage at or before the current date. The
computation is carried out in Julian Day Number and converted to a date with
`JDN→`, so the constant displays as a date but tracks "now". Mercury passes
perihelion roughly four times per year. [Reference 27](#reference-27)


## Venus constants

### GM♀ constant

Venus gravitational parameter

Venus's gravitational parameter, measured by radio tracking of spacecraft
(Magellan, Venus Express). DE440 publishes no uncertainty: the standard uncertainty, 0.0064 km³/s², is the
one of the MGN180U gravity field in the Planetary Data System.
[Reference 4](#reference-4) [Reference 39](#reference-39)

### M♀ constant

Venus mass

Venus's mass, derived from the gravitational parameter `GM♀` and the measured
gravitational constant `G` as `GM♀/G`. The relative uncertainty is carried as
`ⓇG` (the dominant term), so the mass self-corrects whenever `G` is updated. [Reference 4](#reference-4) [Reference 5](#reference-5)

### Req♀ constant

Venus equatorial radius

Venus's equatorial radius is a measured quantity. Venus is essentially spherical.
[Reference 22](#reference-22)

### Rp♀ constant

Venus polar radius

Venus's polar radius is a measured quantity, essentially equal to the equatorial
radius. [Reference 22](#reference-22)

### f♀ constant

Venus oblateness

Venus's oblateness obtained from measurement is effectively zero given its near-
spherical shape. [Reference 22](#reference-22)

### ρv♀ constant

Venus mean density

Venus's mean density, calculated from measurement of its gravitational parameter and
volume. [Reference 4](#reference-4) [Reference 22](#reference-22)

### g♀ constant

Venus surface gravity

Venus's surface gravity is calculated from measurement of `GM♀` and `Req♀`.
[Reference 4](#reference-4) [Reference 22](#reference-22)

### Ve♀ constant

Venus escape velocity

Venus's escape velocity at the equatorial surface is calculated from measured
quantities. It is the minimum speed needed to break free from Venus’s gravitational
pull and never return. [Reference 4](#reference-4) [Reference 22](#reference-22)

### Prot♀ constant

Venus sidereal rotation period

Measured. Venus's sidereal rotation period is the true time it takes to spin 360°
on its axis. Venus rotates retrograde (opposite to its orbital motion), with a
rotation period longer than its orbital period. [Reference 22](#reference-22)

### ωrot♀ constant

Venus rotation angular velocity

Venus's sidereal rotation angular velocity, computed as `2π/Prot♀` from the
sidereal rotation period. The value is negative because Venus rotates retrograde
(opposite to its orbital motion); the uncertainty uses the positive magnitude.
The unit is radians per second (`r/s`). [Reference 22](#reference-22)

### ϵ♀ constant

Venus axial tilt

Measured. Venus's axial tilt. The near-180° value reflects its retrograde rotation.
It is the angle of the planet's rotational axis relative to its orbital plane. [Reference 22](#reference-22)

### a♀ constant

Venus semi-major axis

Measured. Venus's orbital semi-major axis is half the length of the longest
diameter of the elliptical orbit, which is also the average distance from one
of the radii to the orbit.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### e♀ constant

Venus orbital eccentricity

Measured. Venus's orbital eccentricity, nearly circular (therefore, near 0).
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### i♀ constant

Venus orbital inclination

Venus's orbital inclination with respect to the ecliptic plane is a measured angle.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Ω♀ constant

Venus longitude of ascending node

Venus's longitude of the ascending node is a measured angle quantifying the
horizontal orientation of the orbit. It represents where Venus crosses northward
through Earth's orbital plane.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### ω♀ constant

Venus argument of perihelion

It is the measured angle between the ascending node (where the orbit crosses
the reference plane northward) and the perihelion (the closest point to the Sun),
measured in the direction of motion.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Porb♀ constant

Venus orbital period

Venus's sidereal orbital period — the time to complete one revolution around the
Sun. It is distinct from the rotation period `Prot♀` (the spin period). Computed
from Meeus' Chapter 38 orbital elements and cross-checked against JPL Horizons.
The stored value is a mean orbital period, used as an approximation of the
anomalistic period that governs the recurrence of the perihelion passages
exposed by `T₀♀`. [Reference 27](#reference-27) [Reference 23](#reference-23)

### T₀♀ constant

Venus time of perihelion passage

Computed, not stored: `T₀♀` evaluates an expression (IFTE) that advances from a
reference perihelion passage (Tp) by whole orbital periods (`Porb♀`) and returns
the most recent perihelion passage at or before the current date. The
computation is carried out in Julian Day Number and converted to a date with
`JDN→`. Venus passes perihelion about twice per year. [Reference 27](#reference-27)


## Earth constants

### GM♁ constant

Earth gravitational parameter

Exact nominal value (IAU 2015). Earth's gravitational parameter. An exact nominal
value defined by the IAU (2015). [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### GMs♁ constant

Earth-Moon system gravitational parameter

Measured. Gravitational parameter of the Earth and the Moon together, the sum of
the values of the JPL planetary ephemeris DE440 (398600.435507 and
4902.800118 km³/s²). Use it far from the Earth, beyond the orbit of the Moon:
sphere of influence, Lagrange points of the Sun-Earth system, heliocentric
orbits. Near the Earth, use `GM♁`. The standard uncertainty is the one of the
Earth's GM in the IERS Conventions, 0.0008 km³/s².
[Reference 4](#reference-4) [Reference 44](#reference-44)

### M♁ constant

Earth mass

Earth's mass, derived from the gravitational parameter `GM♁` and the measured
gravitational constant `G` as `GM♁/G`. The relative uncertainty is carried as
`ⓇG` (the dominant term), so the mass self-corrects whenever `G` is updated. [IAU 2015 Resolution B3](#iau-2015-resolution-b3) [Reference 5](#reference-5)

### Req♁ constant

Earth equatorial radius

Exact nominal value (IAU 2015). Earth's equatorial radius. An exact nominal value
defined by the IAU (2015). [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### Rp♁ constant

Earth polar radius

Exact nominal value (IAU 2015). Earth's polar radius. An exact nominal value
defined by the IAU (2015). [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### f♁ constant

Earth oblateness

Calculated from nominal value. Earth's oblateness, reflecting its equatorial
bulge due to rotation. Calculated from `Req♁` and `Rp♁`. When greater than 0, it
describes how much a celestial body deviates from a perfect sphere, forming an
"oblate spheroid". [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### ρv♁ constant

Earth mean density

Calculated from nominal value. Earth's mean density, calculated from its gravitational
parameter and volume. [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### g♁ constant

Earth surface gravity

Calculated from nominal value. Earth's surface gravity at the equator, calculated
from `GM♁` and `Req♁`. [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### Ve♁ constant

Earth escape velocity

Calculated from nominal value, it is valid at the equatorial surface. It is the
minimum speed needed to break free from Earth's gravitational pull and never return. [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### Prot♁ constant

Earth sidereal rotation period

Earth's sidereal rotation period, the time for one rotation relative to the
fixed stars (the stellar day). It is 86400 s divided by the rate of the Earth
rotation angle, 1.00273781191135448 turns per UT1 day. The sidereal day of
astronomers, 86164.0905 s, is measured from the equinox, which precesses: it is
8.4 ms shorter. The uncertainty reflects the variations of the length of the
day, of the order of a millisecond. [Reference 44](#reference-44)

### ωrot♁ constant

Earth rotation angular velocity

Earth's sidereal rotation angular velocity, computed as `2π/Prot♁` from the
sidereal rotation period. The unit is radians per second (`r/s`). [Reference 44](#reference-44)

### ϵ♁ constant

Earth axial tilt

Earth's axial tilt (obliquity of the ecliptic at J2000, 84381.406″), the primary
driver of the seasons. It is the angle of the planet's rotational axis relative
to its orbital plane. [Reference 43](#reference-43)

### a♁ constant

Earth semi-major axis

Exact nominal value (1 AU by definition). Earth's orbital semi-major axis, defined
as exactly 1 astronomical unit (AU). It is half the length of the longest diameter
of the elliptical orbit, which is also the average distance from one of the radii
to the orbit. [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### e♁ constant

Earth orbital eccentricity

Measured. Earth's orbital eccentricity (low since the orbit is nearly circular) .
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### i♁ constant

Earth orbital inclination

Measured (reference plane constant

near zero relative to the J2000.0 ecliptic plane).
The Earth's orbital inclination is often defined by convention with respect to
the reference plane (effectively zero) as being the ecliptic plane (in such case
this angle is zero).
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Ω♁ constant

Earth longitude of ascending node

Earth’s longitude of the ascending node is a measured angle quantifying the
horizontal orientation of the orbit. It represents where the Earth crosses
northward through Earth's orbital plane.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### ω♁ constant

Earth argument of perihelion

It is the measured angle between the ascending node (where the orbit crosses
the reference plane northward) and the perihelion (the closest point to the
Sun), measured in the direction of motion.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Porb♁ constant

Earth orbital period

Earth's sidereal orbital period — the time to complete one revolution around the
Sun. It is distinct from the rotation period `Prot♁` (the sidereal day). Computed
from Meeus' Chapter 38 orbital elements and cross-checked against JPL Horizons.
The stored value is the mean (anomalistic) year used to advance `T₀♁` between
successive perihelion passages. [Reference 27](#reference-27) [Reference 23](#reference-23)

### T₀♁ constant

Earth time of perihelion passage

Computed, not stored: `T₀♁` evaluates an expression (IFTE) that advances from a
reference perihelion passage (Tp) by whole orbital periods (`Porb♁`, the
anomalistic year) and returns the most recent perihelion passage at or before
the current date (early January each year). The computation is carried out in
Julian Day Number and converted to a date with `JDN→`. [Reference 27](#reference-27)


### a♁GPS constant

Earth equatorial radius (WGS-84)

The semi-major axis of the WGS-84 reference ellipsoid, a defining constant of the
World Geodetic System 1984 used by GPS. Exact by definition. [WGS-84](#wgs-84)

### f♁GPS constant

Earth flattening (WGS-84)

The flattening of the WGS-84 reference ellipsoid, `1/298.257223563`, a defining
constant. Exact by definition. [WGS-84](#wgs-84)

### ω♁GPS constant

Earth nominal mean angular velocity (WGS-84)

The nominal mean angular velocity of the Earth in the WGS-84 system. Exact by
definition, and distinct from the sidereal value `ωrot♁` derived from `Prot♁`. [WGS-84](#wgs-84)

### GM♁GPS constant

Earth gravitational parameter (WGS-84)

The geocentric gravitational constant of the WGS-84 system, including the mass of
the Earth's atmosphere. Exact by definition, and distinct from the IAU nominal
`GM♁`. [WGS-84](#wgs-84)

### e12♁GPS constant

Earth first eccentricity squared (WGS-84)

The square of the first eccentricity of the WGS-84 reference ellipsoid, computed
from the flattening as `2·f♁GPS−f♁GPS²`. This is an ellipsoid (shape) eccentricity,
not the orbital eccentricity `e♁`. [WGS-84](#wgs-84)

### e22♁GPS constant

Earth second eccentricity squared (WGS-84)

The square of the second eccentricity of the WGS-84 reference ellipsoid, computed
from the first as `e12♁GPS/(1−e12♁GPS)`. An ellipsoid eccentricity, distinct from
the orbital eccentricity `e♁`. [WGS-84](#wgs-84)

### Ytrop♁ constant

Tropical year

The tropical (seasonal) year, equinox to equinox, about 365.24219 days at J2000.
It is distinct from `Porb♁` (the anomalistic year, perihelion to perihelion, used
by `T₀♁`) and from the calendar years `YJul♁` and `YGreg♁`. [Reference 24](#reference-24)

### YJul♁ constant

Julian year

The Julian year, exactly 365.25 days. It is the year used to define the
light-year. [Reference 24](#reference-24)

### YGreg♁ constant

Gregorian mean year

The mean year of the Gregorian calendar, exactly 365.2425 days
(365 + 1/4 − 1/100 + 1/400). [Reference 24](#reference-24)


## Moon constants

### GM☽ constant

Moon gravitational parameter

Measured. Moon's gravitational parameter, measured by lunar laser ranging
and spacecraft radio tracking. [Reference 4](#reference-4)

### M☽ constant

Moon mass

The Moon's mass, derived from the gravitational parameter `GM☽` and the measured
gravitational constant `G` as `GM☽/G`. The relative uncertainty is carried as
`ⓇG` (the dominant term), so the mass self-corrects whenever `G` is updated. [Reference 4](#reference-4) [Reference 5](#reference-5)

### Req☽ constant

Moon equatorial radius

Measured. Moon's equatorial radius, measured by laser altimetry (LRO mission).
The source gives no uncertainty: the one shown is one unit of the last digit.
[Reference 28](#reference-28)

### Rp☽ constant

Moon polar radius

Measured. Moon's polar radius. The source gives no uncertainty: the one shown
is one unit of the last digit. [Reference 28](#reference-28)

### f☽ constant

Moon oblateness

Calculated from measurement. Moon's oblateness, reflecting its slight equatorial
bulge. Calculated from `Req☽` and `Rp☽`. When greater than 0, it describes how
much a celestial body deviates from a perfect sphere, forming an "oblate spheroid".
[Reference 28](#reference-28)

### ρv☽ constant

Moon mean density

Calculated from measurement. Moon's mean density, reflecting its predominantly
silicate composition with a small iron core. [Reference 4](#reference-4) [Reference 22](#reference-22)

### g☽ constant

Moon surface gravity

Calculated from measurement. Moon's surface gravity, approximately one sixth
of Earth's. [Reference 4](#reference-4) [Reference 22](#reference-22)

### Ve☽ constant

Moon escape velocity

Calculated from measurement, it is valid at the equatorial surface. It is
the minimum speed needed to break free from Moon's gravitational pull and
never return. [Reference 4](#reference-4) [Reference 22](#reference-22)

### Prot☽ constant

Moon sidereal rotation period

Measured. Moon's sidereal rotation period is the true time it takes to spin
360° on its axis. The Moon is tidally locked to Earth, so its rotation period
equals its orbital period. [Reference 22](#reference-22)

### ωrot☽ constant

Moon rotation angular velocity

The Moon's sidereal rotation angular velocity, computed as `2π/Prot☽` from the
sidereal rotation period. Because the Moon is tidally locked, this equals its
orbital mean motion. The unit is radians per second (`r/s`). [Reference 22](#reference-22)

### ϵ☽ constant

Moon axial tilt

Measured. Moon's axial tilt is the angle of its rotational axis relative to
the ecliptic. By Cassini's laws, the axis, the normal to the orbit and the
normal to the ecliptic stay in one plane: relative to its own orbit, the tilt
is about 6.7°. [Reference 22](#reference-22)

### a☽ constant

Moon semi-major axis

Measured. Moon's orbital semi-major axis (mean Earth-Moon distance). It is half
the length of the longest diameter of the elliptical orbit, which is also the
average distance from one of the radii to the orbit.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 45](#reference-45)


### e☽ constant

Moon orbital eccentricity

Measured. Moon's orbital eccentricity. The Moon's elliptical orbit causes
noticeable variation in its apparent size (supermoon and micromoon effects).
When different from 0, it is a measure of how much the moon's elliptical path
deviates from a perfect circle.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 45](#reference-45)


### i☽ constant

Moon orbital inclination

Moon's orbital inclination is a measured angle with respect to the ecliptic
plane.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 28](#reference-28)


### Ω☽ constant

Moon longitude of ascending node

Mean longitude of the ascending node of the lunar orbit at J2000,
Ω = 125.0445479° − 1934.1362891°·T (T in Julian centuries from J2000). The
node regresses by 19.34° per year, one turn in 18.61 years, so the value is
only valid near J2000. The uncertainty is the rounding to the last digit, a
bound of a uniform distribution divided by √3.
[Reference 27](#reference-27)


### ω☽ constant

Moon argument of perigee

Mean argument of perigee of the lunar orbit at J2000, the mean longitude of
perigee ϖ = 83.3532465° + 4069.0137287°·T minus the longitude of the node Ω.
The perigee advances by 40.69° per year, one turn in 8.85 years, so the value
is only valid near J2000. The uncertainty is the rounding to the last digit, a
bound of a uniform distribution divided by √3.
[Reference 27](#reference-27)


### Porb☽ constant

Moon orbital period

The Moon's anomalistic month — the mean interval between successive perigee
passages (about 27.55 days). It is distinct from the rotation period `Prot☽` and
from the sidereal month. Its absolute uncertainty (±1.12 days) is the measured 1σ
spread of real perigee-to-perigee intervals over 2000–2050, made large by the
solar perturbation; this variability is why the Moon differs from the planets.
The value is the standard anomalistic month used by `ⓁPeriSel`. [Reference 27](#reference-27)

### T₀☽ constant

Moon time of perigee passage

Computed, not stored: `T₀☽` evaluates `JDN→(ⓁPeriSel(→Num(JDN(DateTime))))`,
calling the library routine `ⓁPeriSel` on the current date to obtain the nearest
lunar perigee, then converting the Julian Day Number to a date. `ⓁPeriSel`
implements Meeus' Chapter 50 perigee formula in full — all 60 Table 50.A periodic
terms, including the time-dependent coefficients — and matches the PyMeeus
reference implementation to better than 0.001 minute over 1950–2100. The accuracy
of the perigee *instant* against the true Earth–Moon distance minimum is limited by
the Chapter 50 method itself: about 5 minutes typical (1σ), up to ~30 minutes in
rare cases; this is the basis for the ±5 minutes (`300_s`) uncertainty. `ⓁPeriSel`
accepts either a date or a Julian Day Number as input. The perigee recurs about
every 27.55 days (`Porb☽`). Validated against observed perigees: JDN 2457706.5 →
2457706.974818 (2016-Nov-14, k=224) and 2464291.5 → 2464292.421948 (2034-Nov-25,
k=463). Note: Meeus' worked example at p.357 (JDN 2447442.35) is an apogee, not a
perigee, and must not be used to check this value. [Reference 27](#reference-27)


## Mars constants

### GM♂ constant

Mars gravitational parameter

Measured. Gravitational parameter of Mars alone, without Phobos and Deimos, from
the JPL MAR097 satellite ephemeris. It is the one to use near the planet
(orbits, captures, flybys) and the one from which the mass, density, surface
gravity and escape velocity are derived. For heliocentric trajectories, use the
system value `GMs♂`. [Reference 37](#reference-37)

### GMs♂ constant

Mars system gravitational parameter

Measured. Gravitational parameter of Mars together with Phobos and Deimos, as
used by the JPL planetary ephemeris DE440 for the motion around the Sun. Use it
far from the planet, for heliocentric trajectories; near the planet, use `GM♂`.
DE440 publishes no uncertainty: the standard uncertainty is the one of the
planet alone in the MAR097 satellite ephemeris. [Reference 4](#reference-4)
[Reference 37](#reference-37)

### M♂ constant

Mars mass

Mars's mass, derived from the gravitational parameter `GM♂` and the measured
gravitational constant `G` as `GM♂/G`. The relative uncertainty is carried as
`ⓇG` (the dominant term), so the mass self-corrects whenever `G` is updated. [Reference 37](#reference-37) [Reference 5](#reference-5)

### Req♂ constant

Mars equatorial radius

Measured. Mars's equatorial radius. [Reference 22](#reference-22)

### Rp♂ constant

Mars polar radius

Measured. Mars's polar radius. Mars is noticeably oblate due to its rotation. [Reference 22](#reference-22)

### f♂ constant

Mars oblateness

Calculated from measurement. When greater than 0, it describes how much a
celestial body deviates from a perfect sphere, forming an "oblate spheroid". [Reference 22](#reference-22)

### ρv♂ constant

Mars mean density

Calculated from measurement. Mars's mean density, intermediate between rocky
and metallic compositions. [Reference 37](#reference-37) [Reference 22](#reference-22)

### g♂ constant

Mars surface gravity

Calculated from measurement. Mars's surface gravity, approximately 38% of
Earth's. [Reference 37](#reference-37) [Reference 22](#reference-22)

### Ve♂ constant

Mars escape velocity

Calculated from measurement, it is valid at the equatorial surface. It is the
minimum speed needed to break free from Mars's gravitational pull and never
return. [Reference 37](#reference-37) [Reference 22](#reference-22)

### Prot♂ constant

Mars sidereal rotation period

Measured. Mars's sidereal rotation period is the true time it takes to spin
360° on its axis. A Martian day (sol) is very similar in length to an Earth day.
[Reference 22](#reference-22)

### ωrot♂ constant

Mars rotation angular velocity

Mars's sidereal rotation angular velocity, computed as `2π/Prot♂` from the
sidereal rotation period. The unit is radians per second (`r/s`). [Reference 22](#reference-22)

### ϵ♂ constant

Mars axial tilt
Measured. Mars's axial tilt, similar to Earth's, gives Mars comparable
seasonal variations. It is the angle of the planet's rotational axis
relative to its orbital plane. [Reference 22](#reference-22)

### a♂ constant

Mars semi-major axis

Measured. Mars's orbital semi-major axis is half the length of the longest
diameter of the elliptical orbit, which is also the average distance from
one of the radii to the orbit.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### e♂ constant

Mars orbital eccentricity

Measured. Mars's orbital eccentricity, significantly larger than Earth's.
When different from 0, it is a measure of how much a planet's elliptical
path deviates from a perfect circle.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### i♂ constant

Mars orbital inclination

Mars's orbital inclination is a measured angle with respect to the ecliptic
plane.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Ω♂ constant

Mars longitude of ascending node
Mars's longitude of the ascending node is a measured angle quantifying the
horizontal orientation of the orbit. It represents where Mars crosses
northward through Earth's orbital plane.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### ω♂ constant

Mars argument of perihelion

It is the measured angle between the ascending node (where the orbit crosses
the reference plane northward) and the perihelion (the closest point to the
Sun), measured in the direction of motion.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Porb♂ constant

Mars orbital period

Mars's sidereal orbital period — the time to complete one revolution around the
Sun. It is distinct from the rotation period `Prot♂` (the spin period, close to
an Earth day). Computed from Meeus' Chapter 38 orbital elements and cross-checked
against JPL Horizons. The stored value is a mean orbital period, used as an
approximation of the anomalistic period that governs the recurrence of the
perihelion passages exposed by `T₀♂`. [Reference 27](#reference-27) [Reference 23](#reference-23)

### T₀♂ constant

Mars time of perihelion passage

Computed, not stored: `T₀♂` evaluates an expression (IFTE) that advances from a
reference perihelion passage (Tp) by whole orbital periods (`Porb♂`) and returns
the most recent perihelion passage at or before the current date. The
computation is carried out in Julian Day Number and converted to a date with
`JDN→`. Mars's orbital period is approximately 1.88 years. [Reference 27](#reference-27)


## Jupiter constants

### GM♃ constant

Jupiter gravitational parameter

Exact nominal value (IAU 2015). Jupiter system gravitational parameter.
An exact nominal value defined by the IAU (2015). [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### GMs♃ constant

Jupiter system gravitational parameter

Measured. Gravitational parameter of Jupiter together with the Galilean moons,
as used by the JPL planetary ephemeris DE440 for the motion around the Sun. Use
it far from the planet, for heliocentric trajectories; near the planet, use
`GM♃`. DE440 publishes no uncertainty: the standard uncertainty is the one of
the planet alone in the JUP365 satellite ephemeris. [Reference 4](#reference-4)
[Reference 37](#reference-37)

### M♃ constant

Jupiter mass

Jupiter's mass, derived from the gravitational parameter `GM♃` and the measured
gravitational constant `G` as `GM♃/G`. The relative uncertainty is carried as
`ⓇG` (the dominant term), so the mass self-corrects whenever `G` is updated. [IAU 2015 Resolution B3](#iau-2015-resolution-b3) [Reference 5](#reference-5)

### Req♃ constant

Jupiter equatorial radius

Exact nominal value (IAU 2015). Jupiter's equatorial radius. An exact
nominal value defined by the IAU (2015). [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### Rp♃ constant

Jupiter polar radius

Exact nominal value (IAU 2015). Jupiter's polar radius. An exact nominal
value defined by the IAU (2015). [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### f♃ constant

Jupiter oblateness

Calculated from nominal value. It is the largest of any planet due to its
rapid rotation and gaseous composition. When greater than 0, it describes
how much a celestial body deviates from a perfect sphere, forming an
"oblate spheroid". [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### ρv♃ constant

Jupiter mean density

Calculated from nominal value. Jupiter's mean density, lower than water
due to its gaseous composition. [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### g♃ constant

Jupiter surface gravity

Calculated from nominal value. Jupiter's surface gravity at the 1-bar
pressure level. [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### Ve♃ constant

Jupiter escape velocity

Calculated from nominal value, it is valid at the equatorial surface.
It is the minimum speed needed to break free from Jupiter's gravitational
pull and never return. [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### Prot♃ constant

Jupiter sidereal rotation period

Measured. Jupiter's sidereal rotation period is the true time it takes to
spin 360° on its axis (System III, based on radio emissions from its
magnetosphere). [Reference 22](#reference-22)

### ωrot♃ constant

Jupiter rotation angular velocity

Jupiter's sidereal rotation angular velocity, computed as `2π/Prot♃` from the
sidereal rotation period (System III). The unit is radians per second (`r/s`). [Reference 22](#reference-22)

### ϵ♃ constant

Jupiter axial tilt

Measured. Jupiter's axial tilt is the angle of the planet's rotational
axis relative to its orbital plane. It is very small compared to Earth's.
[Reference 22](#reference-22)

### a♃ constant

Jupiter semi-major axis

Measured. Jupiter's orbital semi-major axis is half the length of the
longest diameter of the elliptical orbit, which is also the average
distance from one of the radii to the orbit.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### e♃ constant

Jupiter orbital eccentricity

Measured. Jupiter's orbital eccentricity. When different from 0, it
is a measure of how much a planet's elliptical path deviates from a
perfect circle.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### i♃ constant

Jupiter orbital inclination

Jupiter's orbital inclination is a measured angle with respect to the
ecliptic plane.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Ω♃ constant

Jupiter longitude of ascending node

Jupiter's longitude of the ascending node is a measured angle
quantifying the horizontal orientation of the orbit. It represents
where Jupiter crosses northward through Earth's orbital plane.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### ω♃ constant

Jupiter argument of perihelion

It is the measured angle between the ascending node (where the orbit
crosses the reference plane northward) and the perihelion (the closest
point to the Sun), measured in the direction of motion.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Porb♃ constant

Jupiter orbital period

Jupiter's orbital period — the time to complete one revolution around the Sun
(about 11.86 years). It is distinct from the rotation period `Prot♃` (the ~10 h
spin period). The value is the anomalistic period (perihelion to perihelion),
computed from Meeus' Chapter 38, which governs the recurrence of the perihelion
passages exposed by `T₀♃`. [Reference 27](#reference-27)

### T₀♃ constant

Jupiter time of perihelion passage

Computed, not stored: `T₀♃` evaluates an expression (IFTE) that advances from a
reference perihelion passage (Tp) by whole orbital periods (`Porb♃`) and returns
the most recent perihelion passage at or before the current date. The
computation is carried out in Julian Day Number and converted to a date with
`JDN→`. Jupiter's orbital period is approximately 11.86 years. [Reference 27](#reference-27)


## Saturn constants

### GM♄ constant

Saturn gravitational parameter

Measured. Gravitational parameter of Saturn alone, without Titan and the other
moons, from the JPL SAT441 satellite ephemeris. It is the one to use near the
planet (orbits, captures, flybys) and the one from which the mass, density,
surface gravity and escape velocity are derived. For heliocentric trajectories,
use the system value `GMs♄`. [Reference 37](#reference-37)

### GMs♄ constant

Saturn system gravitational parameter

Measured. Gravitational parameter of Saturn together with Titan and the other
moons, as used by the JPL planetary ephemeris DE440 for the motion around the
Sun. Use it far from the planet, for heliocentric trajectories; near the planet,
use `GM♄`. DE440 publishes no uncertainty: the standard uncertainty is the one
of the planet alone in the SAT441 satellite ephemeris. 
[Reference 4](#reference-4) [Reference 37](#reference-37)

### M♄ constant

Saturn mass

Saturn's mass, derived from the gravitational parameter `GM♄` and the measured
gravitational constant `G` as `GM♄/G`. The relative uncertainty is carried as
`ⓇG` (the dominant term), so the mass self-corrects whenever `G` is updated. [Reference 37](#reference-37) [Reference 5](#reference-5)

### Req♄ constant

Saturn equatorial radius

Measured. Saturn's equatorial radius at the 1-bar pressure level. [Reference 22](#reference-22)

### Rp♄ constant

Saturn polar radius

Measured. Saturn's polar radius at the 1-bar pressure level. [Reference 22](#reference-22)

### f♄ constant

Saturn oblateness

Calculated from measurement. It is the second largest of any planet.
When greater than 0, it describes how much a celestial body deviates
from a perfect sphere, forming an "oblate spheroid". [Reference 22](#reference-22)

### ρv♄ constant

Saturn mean density

Calculated from measurement. Saturn's mean density, the lowest of any
planet constant

less than that of water. [Reference 37](#reference-37) [Reference 22](#reference-22)

### g♄ constant

Saturn surface gravity

Calculated from measurement. Saturn's surface gravity at the 1-bar
pressure level. [Reference 37](#reference-37) [Reference 22](#reference-22)

### Ve♄ constant

Saturn escape velocity

Calculated from measurement, it is valid at the equatorial surface.
It is the minimum speed needed to break free from Saturn's gravitational
pull and never return. [Reference 37](#reference-37) [Reference 22](#reference-22)

### Prot♄ constant

Saturn sidereal rotation period

Measured. Saturn's sidereal rotation period is the true time it takes
to spin 360° on its axis. The period of Saturn's radio emissions changed by
several minutes between Voyager and Cassini and does not follow the interior.
This value, 10 h 33 min 38 s, comes from the waves that Saturn's interior
excites in the C ring. The source gives +1 min 52 s / −1 min 19 s as a 90 %
interval; the standard uncertainty is its mean half-width divided by 1.645.
[Reference 40](#reference-40)

### ωrot♄ constant

Saturn rotation angular velocity

Saturn's sidereal rotation angular velocity, computed as `2π/Prot♄` from the
sidereal rotation period (System III). The unit is radians per second (`r/s`). [Reference 22](#reference-22)

### ϵ♄ constant

Saturn axial tilt

Measured. Saturn's axial tilt, which causes its rings to appear at
varying angles from Earth, It is the angle of the planet's rotational
axis relative to its orbital plane.. [Reference 22](#reference-22)

### a♄ constant

Saturn semi-major axis

Measured. Saturn's orbital semi-major axis is half the length of the
longest diameter of the elliptical orbit, which is also the average
distance from one of the radii to the orbit.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### e♄ constant

Saturn orbital eccentricity

Measured. Saturn's orbital eccentricity. When different from 0, it is
a measure of how much a planet's elliptical path deviates from a perfect
circle.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### i♄ constant

Saturn orbital inclination

Saturn's orbital inclination is a measured angle with respect to the
ecliptic plane.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Ω♄ constant

Saturn longitude of ascending node

Saturn's longitude of the ascending node is a measured angle quantifying
the horizontal orientation of the orbit. It represents where Saturn
crosses northward through Earth's orbital plane.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### ω♄ constant

Saturn argument of perihelion

It is the measured angle between the ascending node (where the orbit
crosses the reference plane northward) and the perihelion (the closest
point to the Sun), measured in the direction of motion.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Porb♄ constant

Saturn orbital period

Saturn's orbital period — the time to complete one revolution around the Sun
(about 29.46 years). It is distinct from the rotation period `Prot♄` (the ~10.7 h
spin period). The value is the anomalistic period (perihelion to perihelion),
computed from Meeus' Chapter 38, which governs the recurrence of the perihelion
passages exposed by `T₀♄`. [Reference 27](#reference-27)

### T₀♄ constant

Saturn time of perihelion passage

Computed, not stored: `T₀♄` evaluates an expression (IFTE) that advances from a
reference perihelion passage (Tp) by whole orbital periods (`Porb♄`) and returns
the most recent perihelion passage at or before the current date. The
computation is carried out in Julian Day Number and converted to a date with
`JDN→`. Saturn's orbital period is approximately 29.46 years. [Reference 27](#reference-27)


## Uranus constants

### GM⛢ constant

Uranus gravitational parameter

Measured. Gravitational parameter of Uranus alone, without its moons, from the
JPL URA111 satellite ephemeris. It is the one to use near the planet (orbits,
captures, flybys) and the one from which the mass, density, surface gravity and
escape velocity are derived. For heliocentric trajectories, use the system value
`GMs⛢`. [Reference 37](#reference-37)

### GMs⛢ constant

Uranus system gravitational parameter

Measured. Gravitational parameter of Uranus together with its moons, as used by
the JPL planetary ephemeris DE440 for the motion around the Sun. Use it far from
the planet, for heliocentric trajectories; near the planet, use `GM⛢`. DE440
publishes no uncertainty: the standard uncertainty is the one of the planet
alone in the URA111 satellite ephemeris. [Reference 4](#reference-4) 
[Reference 37](#reference-37)

### M⛢ constant

Uranus mass

Uranus's mass, derived from the gravitational parameter `GM⛢` and the measured
gravitational constant `G` as `GM⛢/G`. The relative uncertainty is carried as
`ⓇG` (the dominant term), so the mass self-corrects whenever `G` is updated. [Reference 37](#reference-37) [Reference 5](#reference-5)

### Req⛢ constant

Uranus equatorial radius

Measured. Uranus's equatorial radius, measured by Voyager 2 and stellar
occultations. [Reference 22](#reference-22)

### Rp⛢ constant

Uranus polar radius

Measured. Uranus's polar radius. [Reference 22](#reference-22)

### f⛢ constant

Uranus oblateness

Calculated from measurement. When greater than 0, it describes how much
a celestial body deviates from a perfect sphere, forming an "oblate
spheroid". [Reference 22](#reference-22)

### ρv⛢ constant

Uranus mean density

Calculated from measurement. Uranus's mean density, characteristic of
an ice giant. [Reference 37](#reference-37) [Reference 22](#reference-22)

### g⛢ constant

Uranus surface gravity

Calculated from measurement. Uranus's surface gravity at the 1-bar
pressure level. [Reference 37](#reference-37) [Reference 22](#reference-22)

### Ve⛢ constant

Uranus escape velocity

Calculated from measurement, it is valid at the equatorial surface.
It is the minimum speed needed to break free from Uranus's gravitational
pull and never return. [Reference 37](#reference-37) [Reference 22](#reference-22)

### Prot⛢ constant

Uranus sidereal rotation period

Measured. Uranus's sidereal rotation period is the true time it takes
to spin 360° on its axis, 17.247864 ± 0.000010 h, from ten years of Hubble
observations of its aurorae, which follow the magnetic poles. It is 28 s longer
than the Voyager 2 value of 1986, 17.24 ± 0.01 h. Uranus rotates retrograde
relative to its orbital motion. [Reference 41](#reference-41)

### ωrot⛢ constant

Uranus rotation angular velocity

Uranus's sidereal rotation angular velocity, computed as `2π/Prot⛢` from the
sidereal rotation period. The value is negative because Uranus rotates retrograde
relative to its orbital motion; the uncertainty uses the positive magnitude. The
unit is radians per second (`r/s`). [Reference 22](#reference-22)

### ϵ⛢ constant

Uranus axial tilt

Measured. Uranus's axial tilt is the angle of the planet's rotational
axis relative to its orbital plane. Its extreme obliquity (≈98°) means
it rotates almost on its side. [Reference 22](#reference-22)

### a⛢ constant

Uranus semi-major axis

Measured. Uranus's orbital semi-major axis is half the length of the
longest diameter of the elliptical orbit, which is also the average
distance from one of the radii to the orbit.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### e⛢ constant

Uranus orbital eccentricity

Measured. Uranus's orbital eccentricity. When different from 0, it
is a measure of how much a planet's elliptical path deviates from a
perfect circle.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### i⛢ constant

Uranus orbital inclination

Uranus's orbital inclination is a measured angle with respect to the
ecliptic plane.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Ω⛢ constant

Uranus longitude of ascending node

Uranus's longitude of the ascending node is a measured angle quantifying
the horizontal orientation of the orbit. It represents where Uranus
crosses northward through Earth's orbital plane.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### ω⛢ constant

Uranus argument of perihelion

It is the measured angle between the ascending node (where the orbit
crosses the reference plane northward) and the perihelion (the closest
point to the Sun), measured in the direction of motion.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Porb⛢ constant

Uranus orbital period

Uranus's orbital period — the time to complete one revolution around the Sun
(about 84 years). It is distinct from the rotation period `Prot⛢` (the ~17 h spin
period). The value is the anomalistic period (perihelion to perihelion), computed
from Meeus' Chapter 38, which governs the recurrence of the perihelion passages
exposed by `T₀⛢`. [Reference 27](#reference-27)

### T₀⛢ constant

Uranus time of perihelion passage

Computed, not stored: `T₀⛢` evaluates an expression (IFTE) that advances from a
reference perihelion passage (Tp) by whole orbital periods (`Porb⛢`) and returns
the most recent perihelion passage at or before the current date. The
computation is carried out in Julian Day Number and converted to a date with
`JDN→`. Uranus's orbital period is approximately 84 years; the last perihelion
was in 1966 and the next is around 2050, so the returned value can be decades in
the past. [Reference 27](#reference-27)


## Neptune constants

### GM♆ constant

Neptune gravitational parameter

Measured. Gravitational parameter of Neptune alone, without Triton, from the JPL
NEP097 satellite ephemeris. It is the one to use near the planet (orbits,
captures, flybys) and the one from which the mass, density, surface gravity and
escape velocity are derived. For heliocentric trajectories, use the system value
`GMs♆`. [Reference 37](#reference-37)

### GMs♆ constant

Neptune system gravitational parameter

Measured. Gravitational parameter of Neptune together with Triton, as used by
the JPL planetary ephemeris DE440 for the motion around the Sun. Use it far from
the planet, for heliocentric trajectories; near the planet, use `GM♆`. DE440
publishes no uncertainty: the standard uncertainty is the one of the planet
alone in the NEP097 satellite ephemeris. [Reference 4](#reference-4) 
[Reference 37](#reference-37)

### M♆ constant

Neptune mass

Neptune's mass, derived from the gravitational parameter `GM♆` and the measured
gravitational constant `G` as `GM♆/G`. The relative uncertainty is carried as
`ⓇG` (the dominant term), so the mass self-corrects whenever `G` is updated. [Reference 37](#reference-37) [Reference 5](#reference-5)

### Req♆ constant

Neptune equatorial radius

Measured. Neptune's equatorial radius, measured by Voyager 2 and stellar
occultations. [Reference 22](#reference-22)

### Rp♆ constant

Neptune polar radius

Measured. Neptune's polar radius. [Reference 22](#reference-22)

### f♆ constant

Neptune oblateness

Calculated from measurement. When greater than 0, it describes how
much a celestial body deviates from a perfect sphere, forming an
"oblate spheroid". [Reference 22](#reference-22)

### ρv♆ constant

Neptune mean density

Calculated from measurement. Neptune's mean density, characteristic of
an ice giant. [Reference 37](#reference-37) [Reference 22](#reference-22)

### g♆ constant

Neptune surface gravity

Calculated from measurement. Neptune's surface gravity at the 1-bar
pressure level. [Reference 37](#reference-37) [Reference 22](#reference-22)

### Ve♆ constant

Neptune escape velocity

Calculated from measurement, it is valid at the equatorial surface. It
is the minimum speed needed to break free from Neptune's gravitational
pull and never return. [Reference 37](#reference-37) [Reference 22](#reference-22)

### Prot♆ constant

Neptune sidereal rotation period

Measured. Neptune's sidereal rotation period is the true time it takes
to spin 360° on its axis, 16.11 ± 0.05 h from the periodicity of the radio
emissions observed by Voyager 2 in 1989 (System III). It is the only
measurement of the rotation of the interior. Two long-lived cloud features give
15.96630 ± 0.00003 h (Karkoschka 2011), the period adopted by the IAU for
cartography; it is not known which of the two follows the interior.
[Reference 42](#reference-42) [Reference 22](#reference-22)

### ωrot♆ constant

Neptune rotation angular velocity

Neptune's sidereal rotation angular velocity, computed as `2π/Prot♆` from the
sidereal rotation period (System III). The unit is radians per second (`r/s`). [Reference 22](#reference-22)

### ϵ♆ constant

Neptune axial tilt

Measured. Neptune's axial tilt, comparable to Earth's, is the angle of
the planet's rotational axis relative to its orbital plane. [Reference 22](#reference-22)

### a♆ constant

Neptune semi-major axis

Measured. Neptune's orbital semi-major axis is half the length of the
longest diameter of the elliptical orbit, which is also the average
distance from one of the radii to the orbit.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### e♆ constant

Neptune orbital eccentricity

Measured. Neptune's orbital eccentricity. When different from 0, it
is a measure of how much a planet's elliptical path deviates from a
perfect circle.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### i♆ constant

Neptune orbital inclination

Neptune's orbital inclination is a measured angle with respect to
the ecliptic plane.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Ω♆ constant

Neptune longitude of ascending node

Neptune's longitude of the ascending node is a measured angle quantifying
the horizontal orientation of the orbit. It represents where Neptune
crosses northward through Earth's orbital plane.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### ω♆ constant

Neptune argument of perihelion

It is the measured angle between the ascending node (where the orbit
crosses the reference plane northward) and the perihelion (the closest
point to the Sun), measured in the direction of motion.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Porb♆ constant

Neptune orbital period

Neptune's sidereal orbital period — the time to complete one revolution around
the Sun (about 165 years). It is distinct from the rotation period `Prot♆` (the
~16 h spin period). Tabulated sidereal value from the NASA Planetary Fact Sheet,
used as an approximation of the anomalistic period that governs the recurrence
of the perihelion passages exposed by `T₀♆`. [Reference 28](#reference-28)

### T₀♆ constant

Neptune time of perihelion passage

Computed, not stored: `T₀♆` evaluates an expression (IFTE) that advances from a
reference perihelion passage (Tp) by whole orbital periods (`Porb♆`) and returns
the most recent perihelion passage at or before the current date, carried out in
Julian Day Number and converted to a date with `JDN→`. Neptune is a deliberate
exception to the "most recent past perihelion" convention: its true last
perihelion (~1876) is uninformative and hard to source, so Tp is set to the next
perihelion (2042-09-04). Because that date is in the future, the floor-IFTE
returns it unchanged, giving the useful upcoming date. [Reference 4](#reference-4)


## Pluto constants

### GM♇ constant

Pluto gravitational parameter

Measured. Gravitational parameter of Pluto alone, without Charon, from the JPL
PLU060 satellite ephemeris. It is the one to use near the planet (orbits,
captures, flybys) and the one from which the mass, density, surface gravity and
escape velocity are derived. For heliocentric trajectories, use the system value
`GMs♇`. [Reference 37](#reference-37)

### GMs♇ constant

Pluto system gravitational parameter

Measured. Gravitational parameter of Pluto together with Charon, as used by the
JPL planetary ephemeris DE440 for the motion around the Sun. Use it far from the
planet, for heliocentric trajectories; near the planet, use `GM♇`. DE440
publishes no uncertainty: the standard uncertainty combines those of Pluto (0.4
km³/s²) and Charon (0.3 km³/s²) in the PLU060 satellite ephemeris. 
[Reference 4](#reference-4) [Reference 37](#reference-37)

### M♇ constant

Pluto mass

Pluto's mass, derived from the gravitational parameter `GM♇` and the measured
gravitational constant `G` as `GM♇/G`. The relative uncertainty is carried as
`ⓇG` (the dominant term), so the mass self-corrects whenever `G` is updated. [Reference 37](#reference-37) [Reference 5](#reference-5)

### Req♇ constant

Pluto equatorial radius

Measured. Pluto's equatorial radius, measured by New Horizons occultation
and imaging. The source gives 1188.3 ± 1.6 km at two standard deviations;
the standard uncertainty is half of it. [Reference 26](#reference-26)

### Rp♇ constant

Pluto polar radius

Measured. Pluto's polar radius. Pluto is essentially spherical: the source
finds no measurable oblateness (less than 0.6 %). [Reference 26](#reference-26)

### f♇ constant

Pluto oblateness

Calculated from measurement. Pluto being spherical, its oblateness is
effectively zero. [Reference 26](#reference-26)

### ρv♇ constant

Pluto mean density

Calculated from measurement. Pluto's mean density, consistent with
a mixture of rock and ice. [Reference 37](#reference-37) [Reference 26](#reference-26)

### g♇ constant

Pluto surface gravity

Calculated from measurement. Pluto's surface gravity. [Reference 37](#reference-37) [Reference 26](#reference-26)

### Ve♇ constant

Pluto escape velocity

Calculated from measurement, it is valid at the equatorial surface.
It is the minimum speed needed to break free from Pluto's gravitational
pull and never return. [Reference 37](#reference-37) [Reference 26](#reference-26)

### Prot♇ constant

Pluto sidereal rotation period

Measured. Pluto's sidereal rotation period is the true time it takes to
spin 360° on its axis, 360°/|Ẇ| from the recommended rotation rate. Pluto
rotates retrograde and is tidally locked to its moon Charon. [Reference 22](#reference-22)

### ωrot♇ constant

Pluto rotation angular velocity

Pluto's sidereal rotation angular velocity, computed as `2π/Prot♇` from the
sidereal rotation period. The value is negative because Pluto rotates retrograde;
the uncertainty uses the positive magnitude. The unit is radians per second
(`r/s`). [Reference 26](#reference-26)

### ϵ♇ constant

Pluto axial tilt

Pluto's axial tilt is the angle of the planet's rotational axis relative to
its orbital plane. It is computed from the recommended direction of the north
pole of rotation (α₀ = 132.993°, δ₀ = −6.163°) and the orbit of Pluto.
[Reference 22](#reference-22)

### a♇ constant

Pluto semi-major axis

Measured. Pluto's orbital semi-major axis is half the length of the
longest diameter of the elliptical orbit, which is also the average
distance from one of the radii to the orbit.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### e♇ constant

Pluto orbital eccentricity

Measured. Pluto's orbital eccentricity, large enough to bring it inside
Neptune's orbit near perihelion. When different from 0, it is a measure
of how much a planet's elliptical path deviates from a perfect circle.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### i♇ constant

Pluto orbital inclination

Pluto's orbital inclination is a measured angle with respect to the ecliptic
plane, ir is the highest of any solar system body traditionally listed.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Ω♇ constant

Pluto longitude of ascending node

Pluto's longitude of the ascending node is a measured angle quantifying
the horizontal orientation of the orbit. It represents where Pluto crosses
northward through Earth's orbital plane.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### ω♇ constant

Pluto argument of perihelion

It is the measured angle between the ascending node (where the orbit crosses
the reference plane northward) and the perihelion (the closest point to the
Sun), measured in the direction of motion.
The source gives no uncertainty: the value is taken as exact to ± one unit of its last digit, a bound
of a uniform distribution, whose standard uncertainty is that bound divided by √3.
[Reference 23](#reference-23)


### Porb♇ constant

Pluto orbital period

Pluto's sidereal orbital period — the time to complete one revolution around the
Sun (about 248 years). It is distinct from the rotation period `Prot♇` (the
~6.4 day spin period). Tabulated sidereal value from the NASA Planetary Fact
Sheet, used as an approximation of the anomalistic period that governs the
recurrence of the perihelion passages exposed by `T₀♇`. [Reference 28](#reference-28)

### T₀♇ constant

Pluto time of perihelion passage

Computed, not stored: `T₀♇` evaluates an expression (IFTE) that advances from a
reference perihelion passage (Tp) by whole orbital periods (`Porb♇`) and returns
the most recent perihelion passage at or before the current date. The
computation is carried out in Julian Day Number and converted to a date with
`JDN→`. Pluto's orbital period is approximately 248 years; the last perihelion
was in 1989 (Sep 05) and the next is around 2237, so the returned value can be
decades in the past. [Reference 4](#reference-4)

## Sun constants

### M☉ constant

Solar mass

It is derived from the exact nominal solar gravitational parameter
`GM☉` and the measured gravitational constant `G`. [Particle Data Group 2024](#particle-data-group-2024) [IAU 2015 Resolution B3](#iau-2015-resolution-b3) [Reference 5](#reference-5)

### GM☉ constant

Solar gravitational parameter

It is an exact nominal value defined by the International Astronomical
Union (IAU 2015 Resolution B3). [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### L☉ constant

Solar luminosity

It is an exact nominal value defined by the IAU (2015). [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### Req☉ constant

Solar equatorial radius

It is an exact nominal value defined by the IAU (2015). [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### Rp☉ constant

Solar polar radius

The Sun is very slightly flattened by its rotation: its equatorial radius
exceeds its polar radius by 7.2 ± 0.5 milliarcseconds seen from Earth, that is
5.22 ± 0.36 km, as measured by the HMI instrument of the Solar Dynamics
Observatory. The polar radius is the nominal radius `Req☉` minus that
difference.
[IAU 2015 Resolution B3](#iau-2015-resolution-b3) [Reference 38](#reference-38)

### f☉ constant

Solar oblateness

The Solar oblateness (or flattening) is calculated from the nominal
equatorial radius and the polar radius measurement as
`f☉=1−Rp☉/Req☉`. Its uncertainty comes from the measured difference
between the two radii, about 7 %. When greater than 0, it describes how much
a celestial body deviates from a perfect sphere, forming an "oblate spheroid".
[IAU 2015 Resolution B3](#iau-2015-resolution-b3) [Reference 38](#reference-38)

### ρv☉ constant

Solar mean density

It is calculated from the nominal gravitational parameter `GM☉`, the
gravitational constant `G`, and the solar radii measurement. [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### g☉ constant

Solar surface gravity

The Solar surface gravity at the equator is calculated from `GM☉`
and the measurement of the equatorial radius `Req☉`. [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### Ve☉ constant

Solar escape velocity

The Solar escape velocity at the equatorial surface is calculated from
`GM☉` and the measurement of solar radii. It is the minimum speed needed
to break free from Sun's gravitational pull and never return. [IAU 2015 Resolution B3](#iau-2015-resolution-b3)

### Prot☉ constant

Solar sidereal rotation period

The Solar sidereal rotation period at the equator (System I) is measured
by tracking surface features using Doppler techniques. It is the true
time it takes to spin 360° on its axis. [Reference 20](#reference-20) [Reference 21](#reference-21)


### ωrot☉ constant

Solar rotation angular velocity

The Sun's sidereal rotation angular velocity at the equator (System I), computed
as `2π/Prot☉` from the sidereal rotation period. The unit is radians per second
(`r/s`). [Reference 20](#reference-20) [Reference 21](#reference-21)

## Cosmology constants

### Λ constant

Cosmological constant

It represents the measured energy density of empty space (dark energy)
in Einstein's field equations. Its value is inferred from observations
of the large-scale structure and expansion of the universe. [Planck 2020](#planck-2020) [Particle Data Group 2024](#particle-data-group-2024)

### H₀ constant

Hubble constant

It is the measured current rate of expansion of the universe, expressed
in `km/(s·Mpc)`. Its value is measured from observations of the cosmic
microwave background and Type Ia supernovae.
Planck 2018, base-ΛCDM, TT,TE,EE+lowE+lensing; the uncertainty is the 68 %
interval, one standard deviation. [Planck 2020](#planck-2020)

### ωb constant

Baryon density parameter

It is the measured physical density of baryonic matter (ordinary matter)
in the universe, measured from the cosmic microwave background power
spectrum.
Planck 2018, base-ΛCDM, TT,TE,EE+lowE+lensing; the uncertainty is the 68 %
interval, one standard deviation. [Planck 2020](#planck-2020)

### ωc constant

Dark matter density parameter

It is the measured physical density of cold dark matter in the universe,
measured from the cosmic microwave background power spectrum.
Planck 2018, base-ΛCDM, TT,TE,EE+lowE+lensing; the uncertainty is the 68 %
interval, one standard deviation. [Planck 2020](#planck-2020)

### 100θ* constant

CMB acoustic scale

The CMB Acoustic scale corresponds to the measure of one hundred times
the angular size of the sound horizon at recombination, measured from
the position of the first acoustic peak in the CMB power spectrum.
Planck 2018, base-ΛCDM, TT,TE,EE+lowE+lensing; the uncertainty is the 68 %
interval, one standard deviation. [Planck 2020](#planck-2020)

### τr constant

Reionization optical depth

It is the measured integrated optical depth to Thomson scattering from
the epoch of reionization, measured from the CMB polarization spectrum.

Planck 2018, base-ΛCDM, TT,TE,EE+lowE+lensing; the uncertainty is the 68 %
interval, one standard deviation. [Planck 2020](#planck-2020)

### ns constant

Scalar spectral index

It is the measured tilt of the primordial power spectrum of density
fluctuations, where ns=1 corresponds to a scale-invariant Harrison-
Zel'dovich spectrum.
Planck 2018, base-ΛCDM, TT,TE,EE+lowE+lensing; the uncertainty is the 68 %
interval, one standard deviation. [Planck 2020](#planck-2020)

### (ln(10¹⁰As)) constant

Power spectrum amplitude

Measured amplitude of the primordial power spectrum. The logarithm
of the scalar power spectrum amplitude, normalized at a pivot scale
of `0.05 Mpc⁻¹`.
Planck 2018, base-ΛCDM, TT,TE,EE+lowE+lensing; the uncertainty is the 68 %
interval, one standard deviation. [Planck 2020](#planck-2020)

### MG constant

Milky Way total mass

Measured total mass of the Milky Way galaxy, including baryonic
and dark matter components, estimated from stellar kinematics and
satellite galaxy dynamics.
The value is an estimate across several studies, which do not all agree;
its uncertainty is the spread of these estimates, not a measured standard
deviation. [Reference 8](#reference-8) [Reference 9](#reference-9) [Reference 10](#reference-10)

### fDMG constant

Milky Way dark matter fraction

Measured fraction of dark matter in the Milky Way galaxy. Estimated
from rotation curves, satellite dynamics, and gravitational lensing.
The value is an estimate across several studies, which do not all agree;
its uncertainty is the spread of these estimates, not a measured standard
deviation. [Reference 9](#reference-9) [Reference 32](#reference-32)

### RG constant

Milky Way disk radius

Measure of the equatorial radius of the Milky Way galaxy's disk,
estimated from star count surveys and kinematic models.
The value is an estimate across several studies, which do not all agree;
its uncertainty is the spread of these estimates, not a measured standard
deviation. [Reference 8](#reference-8) [Reference 9](#reference-9)

### D●SgrA* constant

Distance to Sgr A*

Distance from the Sun to the black hole Sagittarius A* at the Galactic
centre, 8277 pc, from the orbits of the stars around it measured with the
GRAVITY instrument. The uncertainty combines the statistical (9 pc) and
systematic (30 pc) ones. [Reference 6](#reference-6)


### R●SgrA* constant

Sgr A* Schwarzschild radius

Schwarzschild radius of the black hole Sagittarius A*, 2GM/c², computed from
its mass `M●SgrA*`. It agrees with the size of the shadow imaged by the Event
Horizon Telescope. [Reference 6](#reference-6) [Reference 7](#reference-7)


### M●SgrA* constant

Sgr A* black hole mass

Mass of the supermassive black hole Sagittarius A* at the Galactic centre,
from the orbits of the stars in its immediate vicinity, in the same analysis as
its distance `D●SgrA*`. The uncertainty combines the statistical
(0.012×10⁶ M☉) and systematic (0.040×10⁶ M☉) ones. [Reference 6](#reference-6)


### MNGC224 constant

Andromeda galaxy total mass

Measure of the total mass of the Andromeda galaxy (M31, NGC 224), including
dark matter, estimated from satellite galaxy kinematics and gravitational
timing arguments.
The value is an estimate across several studies, which do not all agree;
its uncertainty is the spread of these estimates, not a measured standard
deviation. [Reference 35](#reference-35) [Reference 36](#reference-36)

### fDMNGC224 constant

Andromeda dark matter fraction

Measured fraction of dark matter in the Andromeda galaxy (M31), estimated
from dynamical modelling of its halo.
The value is an estimate across several studies, which do not all agree;
its uncertainty is the spread of these estimates, not a measured standard
deviation. [Reference 31](#reference-31) [Reference 35](#reference-35)

### RNGC224 constant

Andromeda galaxy disk radius

Measurement of the mean equatorial radius of the Andromeda galaxy (M31),
estimated from stellar population surveys.
The value is an estimate across several studies, which do not all agree;
its uncertainty is the spread of these estimates, not a measured standard
deviation. [Reference 34](#reference-34)

### DNGC224 constant

Distance to Andromeda galaxy

Measurement of the mean distance from the Milky Way to the Andromeda
galaxy (M31), measured using Cepheid variable stars and tip of the red
giant branch. [Reference 29](#reference-29)

### GM★Vega constant

Vega gravitational parameter

Gravitational parameter of the star Vega, its mass times the gravitational
constant `G`. The mass, 2.135 ± 0.074 solar masses, comes from a model of the
rapidly rotating star fitted to its spectrum and to interferometry; it is
multiplied by the nominal solar value `GM☉`.
[Reference 13](#reference-13) [IAU 2015 Resolution B3](#iau-2015-resolution-b3)


### L★Vega constant

Vega luminosity

Luminosity of the star Vega, used as a photometric reference standard in
stellar astronomy: log L = 1.6034 ± 0.0049 in solar units, that is 40.12 ± 0.45
times the nominal solar luminosity `L☉`.
[Reference 13](#reference-13) [IAU 2015 Resolution B3](#iau-2015-resolution-b3)


## Materials constants

## A. GASES (at `StdT = 273.15 K = 0°C`, `StdP = 101.325 kPa`)
  Parameters: `ρv`, `n*`, `cp`, `cv`, `γ`, `R`, `ε`, `μ`, `ρ`, `Ed`
   *: where relevant
  `γ = cp/cv` and `R = cp − cv` apply to gases only.
  `γ` is given as a calculation `cp/cv` for diatomic gases.
  `R` is given as a calculation `cp-cv` for all gases.

## Dry Air constants

Gas

### ρvAir constant

Dry air density

Measured. Volumetric density of dry air at standard temperature (0°C)
and pressure (101.325 kPa).
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 1](#materials-1)
[Materials 2](#materials-2)

### nAir constant

Refractive index of dry air

Measured. Refractive index of dry air at 589 nm (sodium D line), 0°C,
1 atm. Varies slightly with humidity and CO2 content.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 2](#materials-2)

### cpAir constant

Specific heat cp of dry air

Measured. Specific heat of dry air at constant pressure at 300 K.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 1](#materials-1)
[Materials 2](#materials-2)

### cvAir constant

Specific heat cv of dry air

Specific heat of dry air at constant volume, calculated as
`cpAir − RAir`.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 1](#materials-1)
[Materials 2](#materials-2)

### γAir constant

Adiabatic index of dry air

Calculated from measurement. Adiabatic index (heat capacity ratio) of
dry air, `γ=cp/cv`, at 300 K.
[Materials 1](#materials-1)
[Materials 2](#materials-2)

### RAir constant

Specific gas constant of dry air

Exact calculation: `R/M_Air`. Specific gas constant of dry air,
`RAir=R/M_Air`, where `M_Air=28.9647 g/mol`. [Materials 1](#materials-1)

### εAir constant

Electric permittivity of dry air

Measured. Electric permittivity of dry air (free of CO2) at 20 °C and 1 atm, ε₀·(1 + (ε−1)),
with ε − 1 = 536.4×10⁻⁶. This is the mean of the best measurements
(radio frequency, microwave and optical); their average deviation,
0.3×10⁻⁶, is taken as the standard uncertainty. At other temperatures
and pressures, ε − 1 is proportional to the density of the gas, p/T.
[Materials 29](#materials-29)


### μAir constant

Magnetic permeability of dry air

Measured. Magnetic permeability of dry air at STP. The relative
permeability `μr≈1.0000004`, essentially identical to `μ₀`. It
quantifies the strength of the magnetic field induced by an electric
current.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 1](#materials-1)
[Materials 2](#materials-2)

### ρAir constant

Resistivity of dry air

Measured. Electrical resistivity of dry air at STP. Dry air is an
excellent insulator; resistivity ranges from 10¹³ to 10¹⁶ Ω·m
depending on ionisation level. It quantifies how strongly a material
opposes the flow of electric current.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 1](#materials-1)
[Materials 2](#materials-2)

### EdAir constant

Dielectric rigidity of dry air

Measured. Dielectric breakdown field strength of dry air at STP.
Above this threshold, dry air undergoes avalanche ionisation
(lightning, spark discharge).
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 1](#materials-1)
[Materials 2](#materials-2)

## N2 constants

Gas

### ρvN2 constant

Dinitrogen N2 density

Measured. Volumetric density of dinitrogen (N2) at `0°C`,
`101.325 kPa`.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 2](#materials-2)
[Materials 3](#materials-3)


### cpN2 constant

Dinitrogen N2 specific heat cp

Measured. Specific heat of N2 at constant pressure.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 2](#materials-2)
[Materials 3](#materials-3)


### cvN2 constant

Dinitrogen N2 specific heat cv

Measured. Specific heat of N2 at constant volume.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 2](#materials-2)
[Materials 3](#materials-3)


### γN2 constant

Dinitrogen N2 adiabatic index

Measured. Adiabatic index of N2, γ=cp/cv.
[Materials 2](#materials-2)
[Materials 3](#materials-3)


### RN2 constant

Dinitrogen N2 specific gas constant

Exact calculation: `R/M_N2`. Specific gas constant of N2, `RN2=R/M_N2`,
where `M_N2=28.014 g/mol`. [Materials 2](#materials-2)

### εN2 constant

Electric permittivity of N2

Measured. Electric permittivity of nitrogen at 20 °C and 1 atm, ε₀·(1 + (ε−1)),
with ε − 1 = 548×10⁻⁶. This is the mean of the best measurements
(radio frequency, microwave and optical); their average deviation,
0.5×10⁻⁶, is taken as the standard uncertainty. At other temperatures
and pressures, ε − 1 is proportional to the density of the gas, p/T.
[Materials 29](#materials-29)


### μN2 constant

Magnetic permeability of N2

Measured. Magnetic permeability of N2 at STP. Diamagnetic with `μr≈1.0000000`,
essentially equal to `μ₀`. It quantifies the strength of the magnetic field
induced by an electric current.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 2](#materials-2)

### ρN2 constant

Resistivity of N2

Measured. Electrical resistivity of dry N2 at STP. Excellent insulator
used in purged electrical enclosures. It quantifies how strongly a
material opposes the flow of electric current.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 2](#materials-2)

### EdN2 constant

Dielectric rigidity of N2

Measured. Dielectric breakdown field of N2 at STP. Slightly higher
than dry air; preferred for high-voltage insulation. It is the electric
field threshold above which an avalanche ionisation occurs.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 2](#materials-2)

## O2 constants

Gas

### ρvO2 constant

Dioxygen O2 density

Measured. Volumetric density of dioxygen (O2) at `0°C`,
`101.325 kPa`.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 2](#materials-2)
[Materials 3](#materials-3)


### cpO2 constant

Dioxygen O2 specific heat cp

Measured. Specific heat of O2 at constant pressure.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 2](#materials-2)
[Materials 3](#materials-3)


### cvO2 constant

Dioxygen O2 specific heat cv

Measured. Specific heat of O2 at constant volume.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 2](#materials-2)
[Materials 3](#materials-3)


### γO2 constant

Dioxygen O2 adiabatic index

Measured. Adiabatic index of O2, `γ=cp/cv`, at `300 K`.
[Materials 2](#materials-2)
[Materials 3](#materials-3)


### RO2 constant

Dioxygen O2 specific gas constant

Exact calculation: `R/M_O2`. Specific gas constant of O2, `RO2=R/M_O2`,
where `M_O2=31.999 g/mol`. [Materials 2](#materials-2)

### εO2 constant

Electric permittivity of O2

Measured. Electric permittivity of oxygen at 20 °C and 1 atm, ε₀·(1 + (ε−1)),
with ε − 1 = 494.7×10⁻⁶. This is the mean of the best measurements
(radio frequency, microwave and optical); their average deviation,
0.2×10⁻⁶, is taken as the standard uncertainty. At other temperatures
and pressures, ε − 1 is proportional to the density of the gas, p/T.
[Materials 29](#materials-29)


### μO2 constant

Magnetic permeability of O2

Measured. Magnetic permeability of O2 at STP. Paramagnetic with
`μr≈1.0000019` due to its unpaired electrons. It quantifies the strength
of the magnetic field induced by an electric current.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 2](#materials-2)

### ρO2 constant

Resistivity of O2

Measured. Electrical resistivity of dry O2 at STP. Good insulator
under standard conditions. It quantifies how strongly a material
opposes the flow of electric current.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 2](#materials-2)

### EdO2 constant

Dielectric rigidity of O2

Measured. Dielectric breakdown electric field of O2 at STP.
Slightly lower than N2.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 2](#materials-2)

## Argon constants

Gas

### ρvAr constant

Argon density

Measured. Volumetric density of argon (Ar) at `0°C`,
`101.325 kPa`.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 2](#materials-2)

### cpAr constant

Argon specific heat cp

Exact calculation: `(5/2)·R/M_Ar` (monatomic ideal gas). Specific
heat of argon at constant pressure.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 2](#materials-2)

### cvAr constant

Argon specific heat cv

Specific heat of argon at constant volume. Exactly `(3/2)·R/M_Ar` for
a monatomic ideal gas.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 2](#materials-2)

### γAr constant

Argon adiabatic index

Adiabatic index of argon. Exactly `5/3` for any monatomic ideal gas. [Materials 2](#materials-2)

### RAr constant

Argon specific gas constant

Exact calculation. Specific gas constant of argon, `RAr=R/M_Ar`, where
`M_Ar=39.948 g/mol`. [Materials 2](#materials-2)

### εAr constant

Electric permittivity of Ar

Measured. Electric permittivity of argon at 20 °C and 1 atm, ε₀·(1 + (ε−1)),
with ε − 1 = 517.2×10⁻⁶. This is the mean of the best measurements
(radio frequency, microwave and optical); their average deviation,
0.4×10⁻⁶, is taken as the standard uncertainty. At other temperatures
and pressures, ε − 1 is proportional to the density of the gas, p/T.
[Materials 29](#materials-29)


### μAr constant

Magnetic permeability of Ar

Measured. Magnetic permeability of Ar at STP. Diamagnetic with `μr≈1.0000000`,
essentially equal to `μ₀`. It quantifies the strength of the magnetic field
induced by an electric current.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 2](#materials-2)

### ρAr constant

Resistivity of Ar

Measured. Electrical resistivity of argon at STP. Excellent insulator; used
in plasma physics and dielectric studies. It quantifies how strongly a
material opposes the flow of electric current.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 2](#materials-2)

### EdAr constant

Dielectric rigidity of Ar

Measured. Dielectric breakdown electric field of argon at STP. Lower than
air due to absence of polar molecules.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 2](#materials-2)

## CO2 constants

Gas

### ρvCO2 constant

Carbon dioxide CO2 density

Measured. Volumetric density of carbon dioxide (CO2) at `0°C`,
`101.325 kPa`.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 2](#materials-2)
[Materials 3](#materials-3)


### cpCO2 constant

Carbon dioxide CO2 specific heat cp

Measured. Specific heat of CO2 at constant pressure at `300 K`.
Strongly temperature-dependent.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 2](#materials-2)
[Materials 3](#materials-3)


### cvCO2 constant

Carbon dioxide CO2 specific heat cv

Measured. Specific heat of CO2 at constant volume at `300 K`.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 2](#materials-2)
[Materials 3](#materials-3)


### γCO2 constant

Carbon dioxide CO2 adiabatic index

Measured. Adiabatic index of CO2 at `300 K`. Lower than diatomic gases
due to its additional vibrational modes.
[Materials 2](#materials-2)
[Materials 3](#materials-3)


### RCO2 constant

Carbon dioxide CO2 specific gas constant

Exact calculation. Specific gas constant of CO2, `RCO2=R/M_CO2`,
where `M_CO2=44.010 g/mol`. [Materials 2](#materials-2)

### εCO2 constant

Electric permittivity of CO2

Measured. Electric permittivity of carbon dioxide at 20 °C and 1 atm, ε₀·(1 + (ε−1)),
with ε − 1 = 922×10⁻⁶. This is the mean of the best measurements
(radio frequency, microwave and optical); their average deviation,
1×10⁻⁶, is taken as the standard uncertainty. At other temperatures
and pressures, ε − 1 is proportional to the density of the gas, p/T.
[Materials 29](#materials-29)


### μCO2 constant

Magnetic permeability of CO2

Measured. Magnetic permeability of CO2 at STP. Diamagnetic with `μr≈1.0000000`,
essentially equal to `μ₀`. It quantifies the strength of the magnetic field
induced by an electric current.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 2](#materials-2)

### ρCO2 constant

Resistivity of CO2

Measured. Electrical resistivity of CO2 at STP. Lower than N2 and Ar; sometimes
used as arc-quenching medium in circuit breakers. It quantifies how strongly
a material opposes the flow of electric current.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 2](#materials-2)

### EdCO2 constant

Dielectric rigidity of CO2

Measured. Dielectric breakdown electric field of CO2 at STP. Comparable to dry
air.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 2](#materials-2)


## B. LIQUIDS (at `T = 293.15 K = 0°C`, `StdP = 101.325 kPa`)
  Parameters: `ρv`, `n`, `cp`, `ρ`
  For liquids: `cv ≈ `cp (difference < 1%), `γ ≈ 1`, `R = cp - cv ≈ 0`.
  These parameters are therefore not listed for liquids.

## H2O constants

Liquid

### ρvH2O constant

Liquid water density

Measured (IAPWS-IF97). Volumetric density of liquid water at `20°C`,
`101.325 kPa`.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 4](#materials-4)
[Materials 2](#materials-2)

### nH2O constant

Refractive index of liquid water

Measured. Refractive index of liquid water at `589 nm` (sodium D line), `20°C`.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 4](#materials-4)

### cpH2O constant

Specific heat cp of liquid water

Measured (IAPWS-IF97). Specific heat of liquid water at constant pressure
at `20°C`. Near its minimum value in the `0–100°C` range.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 4](#materials-4)
[Materials 2](#materials-2)

### ρH2O constant

Resistivity of liquid water

Measured. Electrical resistivity of ultra-pure water at `25°C` . The value
`1.8×10⁵ Ω·m (18 MΩ·cm)` is the theoretical maximum for pure water. It
quantifies how strongly a material opposes the flow of electric current.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 4](#materials-4) [Materials 2](#materials-2)



### pKwH2O constant

Ionization constant of water

Calculation. `pKw = −log₁₀ Kw` of liquid water at `25 °C` and `0.1 MPa`,
`13.994`, from equations (2) to (4) of the source with the density
`0.997047 g/cm³` (IAPWS-95); the calculation reproduces the test values of its
table 2 to `1E-7`. Its table 3 gives `13.99`, and the former formulation of
2007 gave `13.995`. The source states that measured values do not generally
deviate from the formulation by more than `0.05` in the liquid at moderate
temperature: that bound is taken as a rectangular distribution, whose standard
uncertainty is `0.05/√3`. In pure water at `25 °C`, `pH = pKw/2 ≈ 7.00`.
[Materials 27](#materials-27), section 5 and table 3

### KbH2O constant

Ebullioscopic constant of water

Calculation. The elevation of the boiling point of water per unit of molality
of a dilute solute, `Kb = R·Tb²/Δh_vap`, with the normal boiling point
`Tb = 373.1243 K` and the specific enthalpy of vaporization there,
`Δh_vap = 2256.47 kJ/kg`, of IAPWS-95: `0.51299 K·kg/mol`. The textbooks give
`0.512` or `0.513`. IAPWS-95 states no uncertainty for an enthalpy of
vaporization, only that the relative uncertainty of an enthalpy difference is
below that of `cp`, `0.1 %` here: that bound is taken as a rectangular
distribution, whose standard uncertainty is `0.1 %/√3` of `Kb`.
[Materials 32](#materials-32)

### KfH2O constant

Cryoscopic constant of water

Calculation. The depression of the freezing point of water per unit of
molality of a dilute solute, `Kf = R·Tf²/Δh_melt`, with the melting
temperature of ice at normal pressure `Tf = 273.152519 K` and the specific
melting enthalpy there, `Δh_melt = 333.4265 kJ/kg`: the enthalpy of liquid
water, of IAPWS-95, less that of ice, of table 6 of the release on ice Ih.
This gives `1.8606 K·kg/mol`; the textbooks give `1.86`. The release gives a
combined standard uncertainty of `200 J/kg` for the melting enthalpy, `0.06 %`
of `Kf`.
[Materials 31](#materials-31), tables 5 and 6
[Materials 32](#materials-32)

## C. SOLIDS (at `T = 293.15 K = 20°C`, `StdP = 101.325 kPa`)
  Parameters: `ρv`, `n`, `cp`, `ε`, `ρ*`, `Ed*`  * when relevant

## C1. Materials for optical fibers and waveguides

## Acetic Acid constants

Acetic acid, CH₃COOH, the weak acid of vinegar.

### pKaAcetic constant

Acidity constant of acetic acid

Measured. `pKa` of acetic acid at `25 °C` and zero ionic strength, `4.756`,
the value selected by the source with its best evaluation code, A, an
estimated uncertainty of `±0.003`: that bound is taken as a rectangular
distribution, whose standard uncertainty is `0.003/√3`. In a solution of
concentration `C`, it gives `[H⁺]` with `Ka = 10^-pKa`; see `WeakAcid` in the
Uncertainty library. [Materials 28](#materials-28), table 7.2, p. 238

## Silicon constants

Dielectric

### ρvSi constant

Crystalline silicon density

Measured. Volumetric density of crystalline silicon, the foundation
of modern microelectronics and an important infrared photonic
material.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 10](#materials-10) [Materials 11](#materials-11)

### nSi constant

Refractive index of crystalline silicon

Measured (Silicon is transparent only for `λ > 1.1 µm`). Refractive
index of crystalline silicon at `1550 nm`, the wavelength of optical
telecommunications and silicon photonics, `20°C`.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 30](#materials-30)

### cpSi constant

Specific heat of silicon

Measured. Specific heat of crystalline silicon at `300 K`.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 10](#materials-10)

### εsi constant

Dielectric constant of silicon

Exact convention. Dielectric constant of silicon. The relative permittivity
measures how well an applied electric field penetrates the material
compared to vacuum. Has an exact value by convention. [HP50g Manual]

### ρSi constant

Resistivity of crystalline silicon

Measured. Electrical resistivity of intrinsic crystalline silicon at `300 K`.
Semiconductor; resistivity varies over many orders of magnitude with doping.
It quantifies how strongly a material opposes the flow of electric current.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 10](#materials-10) [Materials 11](#materials-11)

## SiO2 constants

Dielectric

### ρvSiO2 constant

Fused silica density

Measured. Volumetric density of amorphous fused silica (vitreous SiO2),
the primary material for standard optical fibers.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 7](#materials-7)

### nSiO2 constant

Refractive index of fused silica

Measured (Malitson 1965 Sellmeier fit). Refractive index of fused silica
at `589.3 nm` (sodium D line), `20°C`. The Sellmeier-calibrated value
from Malitson (1965) is the standard reference for fiber optic design.
The value is computed with the Sellmeier dispersion formula of Malitson 1965.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 5](#materials-5)

### cpSiO2 constant

Specific heat of fused silica

Measured. Specific heat of fused silica at `20°C`.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 7](#materials-7)

### εox constant

Dielectric constant of SiO2

Exact convention. Dielectric constant of SiO2 (silicon dioxide). The relative
permittivity of thermally grown or deposited silicon dioxide, used in MOS
device modelling. Has an exact value by convention. It measures how well
an applied electric field penetrates the material compared to vacuum. [HP50g Manual]

### ρSiO2 constant

Resistivity of fused silica

Measured. Electrical resistivity of fused silica at `20°C`. Among the best
solid insulators; used in high-voltage isolation and MEMS. It quantifies
how strongly a material opposes the flow of electric current.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 7](#materials-7)

### EdSiO2 constant

Dielectric rigidity of fused silica

Measured. Dielectric breakdown electric field of fused silica. Very high;
SiO2 is the standard gate dielectric in MOSFET technology.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 7](#materials-7)

## GeO2 constants

Dielectric

### ρvGeO2 constant

Germanate glass density

Measured. Volumetric density of germanate glass (GeO2), used as a dopant
in the core of standard single-mode optical fibers to raise the refractive
index.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 8](#materials-8) [Materials 9](#materials-9)

### nGeO2 constant

Refractive index of germanate glass

Measured. Refractive index of pure GeO2 glass at `589 nm`, `20°C`. The
actual core index of a doped fiber is interpolated between nSiO2
and nGeO2.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 8](#materials-8)

### cpGeO2 constant

Specific heat of germanate glass

Measured. Specific heat of germanate glass.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 9](#materials-9)

### ρGeO2 constant

Resistivity of germanate glass

Measured. Electrical resistivity of pure GeO2 glass at `20°C`. Lower
than fused silica but still an excellent insulator. It quantifies how
strongly a material opposes the flow of electric current.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 9](#materials-9)

### EdGeO2 constant

Dielectric rigidity of germanate glass

Measured. Dielectric breakdown electric field of GeO2 glass. Similar
order of magnitude to SiO2; varies with purity.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 9](#materials-9)

## Si3N4 constants

Dielectric

### ρvSi3N4 constant

Silicon nitride density

Measured. Volumetric density of silicon nitride (Si3N4) deposited by
LPCVD, the standard platform for integrated photonic waveguides.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 18](#materials-18) [Materials 19](#materials-19)

### nSi3N4 constant

Refractive index of LPCVD Si3N4

Measured; depends on deposition conditions. Refractive index of LPCVD Si3N4
at `633 nm` (He-Ne laser), `20°C`. The value depends on deposition conditions
and stoichiometry.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 18](#materials-18)

### cpSi3N4 constant

Specific heat of Si3N4

Measured. Specific heat of silicon nitride.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 19](#materials-19)

### ρSi3N4 constant

Resistivity of Si3N4

Measured. Electrical resistivity of LPCVD Si3N4 at `20°C`. Excellent insulator
used for passivation and etch-stop layers in integrated circuits. It quantifies
how strongly a material opposes the flow of electric current.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 19](#materials-19)

### EdSi3N4 constant

Dielectric rigidity of Si3N4

Measured. Dielectric breakdown electric field of Si3N4 thin films. Higher than
SiO2; used as storage dielectric in SONOS flash memory.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 19](#materials-19)


## C2. Reference optical glasses

## BK7 Glass constants

Dielectric

### ρvBK7 constant

Schott BK7 glass density

Measured. Volumetric density of Schott BK7 borosilicate glass, the
most widely used optical glass for visible-range optics.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 15](#materials-15)

### nBK7 constant

Refractive index of Schott BK7 glass

Measured (Schott catalogue nominal nd). Refractive index of Schott BK7 at
`587.6 nm` (helium d line), `20°C`. This is the nominal nd value used in
optical design.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 15](#materials-15)

### cpBK7 constant

Specific heat of BK7 glass

Measured. Specific heat of BK7 glass.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 15](#materials-15)

### ρBK7 constant

Resistivity of BK7 glass

Measured. Electrical resistivity of BK7 borosilicate glass at `20°C`. Used
in high-voltage optical isolators. It quantifies how strongly a material
opposes the flow of electric current.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 15](#materials-15)

### EdBK7 constant

Dielectric rigidity of BK7 glass

Measured. Dielectric breakdown electric field of BK7 glass. Lower than
crystalline dielectrics due to its amorphous microstructure.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 15](#materials-15)


## C3. Optical crystals (UV & IR)

## Al2O3 Sapphire constants

Dielectric

### ρvAl2O3 constant

Sapphire density

Measured. Volumetric density of single-crystal sapphire (alpha-Al2O3),
used for UV-to-IR windows, substrates, and high-power laser rods.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 16](#materials-16)

### nAl2O3 constant

Ordinary refractive index of sapphire

Measured (ordinary axis; birefringent material). Ordinary refractive index
of sapphire at `589 nm`, `20°C`. Sapphire is birefringent; the extraordinary
index is slightly higher.
The value is computed with the Sellmeier dispersion formula of Malitson & Dodge 1972.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 16](#materials-16)

### cpAl2O3 constant

Specific heat of sapphire

Measured. Specific heat of sapphire at `300 K`.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 16](#materials-16) [Materials 2](#materials-2)

### ρAl2O3 constant

Resistivity of sapphire

Measured. Electrical resistivity of single-crystal sapphire at `20°C`. One
of the best insulating substrates; used in power electronics and RF
substrates. It quantifies how strongly a material opposes the flow of electric
current.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 16](#materials-16)

### EdAl2O3 constant

Dielectric rigidity of sapphire

Measured. Dielectric breakdown electric field of sapphire. High strength;
enables use in high-field capacitors and microwave devices.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 16](#materials-16)

## CaF2 constants

Dielectric

### ρvCaF2 constant

Calcium fluoride density

Measured. Volumetric density of calcium fluoride (CaF2), a key material
for deep ultraviolet optics (`193` nm excimer lithography) and infrared
windows.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 17](#materials-17) [Materials 15](#materials-15)

### nCaF2 constant

Refractive index of CaF2

Measured. Refractive index of CaF2 at `589 nm`, `20°C`. CaF2 is transparent
from `130 nm` to `10 µm`, making it useful across a very wide spectral range.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 17](#materials-17)

### cpCaF2 constant

Specific heat of CaF2

Measured. Specific heat of calcium fluoride.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 15](#materials-15)

### ρCaF2 constant

Resistivity of CaF2

Measured. Electrical resistivity of single-crystal CaF2 at `20°C` . Excellent
insulator; ionic crystal structure provides high purity. It quantifies
how strongly a material opposes the flow of electric current.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 17](#materials-17)

### EdCaF2 constant

Dielectric rigidity of CaF2

Measured. Dielectric breakdown electric field of CaF2 crystal. Very high;
consistent with use in high-power UV laser optics.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 17](#materials-17)

## C Diamond constants

Dielectric

### ρvC constant

Diamond density

Measured. Volumetric density of cubic (type IIa) diamond. Diamond has
the highest known thermal conductivity of any material at room
temperature.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 13](#materials-13) [Materials 14](#materials-14)

### nC constant

Refractive index of diamond

Measured (type IIa diamond). Refractive index of diamond at `589 nm`,
`20°C`.
The value is computed with the Sellmeier dispersion formula of Peter 1923.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 14](#materials-14)

### cpC constant

Specific heat of diamond

Measured. Specific heat of diamond at `300 K`.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 13](#materials-13)

### ρC constant

Resistivity of diamond

Measured (type IIa natural diamond). Electrical resistivity of type IIa diamond
at `20°C`. Resistivity varies strongly with crystal purity. It quantifies how
strongly a material opposes the flow of electric current.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 13](#materials-13) [Materials 14](#materials-14)

### EdC constant

Dielectric rigidity of diamond

Measured (type IIa diamond). Dielectric breakdown electric field of diamond.
Highest of any known solid; enables use in next-generation high-power
electronics.
This is an order of magnitude: the value depends on the purity of the material
(and, for a gas, on its ionization, the gap and the pressure). Its uncertainty is
the range of usual values, taken as the bound of a uniform distribution and
divided by √3.
[Materials 13](#materials-13) [Materials 14](#materials-14)


## C4. Reference metals (thermal and mechanical engineering)
    Parameters: `ρv`, `cp`
    For metals: `n` not listed (complex `n`, strongly wavelength-dependent).
    `cv ≈ cp` for all metals at room temperature (difference < 0.5%).

## Al Metal constants

Metal

### ρvAl constant

Aluminium density

Measured. Volumetric density of pure aluminium, a standard reference
material in mechanical and thermal engineering.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 12](#materials-12) [Materials 2](#materials-2)

### cpAl constant

Specific heat of aluminium

Measured. Specific heat of pure aluminium at `20°C`.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 12](#materials-12) [Materials 2](#materials-2)

### kAl constant

Thermal conductivity of aluminium

Measured. Recommended value for well-annealed, high-purity aluminium at
`300 K`, `237 W/(m·K)`, given by the source to within ±3 % near room
temperature: that bound is taken as a rectangular distribution, whose standard
uncertainty is ±3 %/√3. Alloys conduct markedly less.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 12](#materials-12), p. 302


### ρAl constant

Electrical resistivity of aluminium

Measured. Recommended value for well-annealed aluminium of purity 99.99 % or
higher at `300 K`, `2.733E-8 Ω·m` (`2.650E-8 Ω·m` at `293 K`), corrected for
thermal expansion. The source gives it to within ±1 % below `400 K`: that bound
is taken as a rectangular distribution, whose standard uncertainty is
±1 %/√3. [Materials 22](#materials-22), table 1, p. 1133


### αρAl constant

Temperature coefficient of the electrical resistivity of aluminium

Calculation. `α = (1/ρ)·dρ/dT` at `300 K`, `0.004213 K⁻¹`, from the slope at
`300 K` of the parabola through the recommended resistivities at `250`, `300` and `400 K` of
the source. Its standard uncertainty, `0.000074 K⁻¹` (1.8 %), propagates those of
the three values, taken as independent: a prudent figure, since the errors of a
compilation are rather correlated, which lowers the error of a slope. With it,
the resistivity at a temperature `T` near `300 K` is `ρ·(1+α·(T-300 K))`.
[Materials 22](#materials-22), table 1, p. 1133

### αLAl constant

Linear thermal expansion of aluminium

Measured. Mean coefficient of linear expansion of the pure metal from `20` to `100 °C`,
`23.8E-6 K⁻¹`, the usual form for engineering. The source gives no uncertainty:
±1 %, the spread between the studies of aluminium compared by
[Materials 26](#materials-26), is our estimate, taken as the bounds of a
rectangular distribution (divided by √3). [Materials 26](#materials-26), table 3, p. 25

## Cu Metal constants

Metal

### ρvCu constant

Copper density

Measured. Volumetric density of copper, the reference material for
thermal and electrical conductivity in engineering.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 12](#materials-12) [Materials 2](#materials-2)

### cpCu constant

Specific heat of copper

Measured. Specific heat of copper at `20°C`.
The source gives no uncertainty: the value is taken as exact to ± one unit of
its last digit, a bound of a uniform distribution, whose standard uncertainty is
that bound divided by √3.
[Materials 12](#materials-12) [Materials 2](#materials-2)


### ECu constant

Young modulus of copper

Measured. Average of the room-temperature measurements on annealed
polycrystalline copper, `123.5 GPa`; its uncertainty is the standard error of
that average, as given by the source: the spread from one specimen to another
is larger. [Materials 20](#materials-20), table 10, p. 923

### νCu constant

Poisson ratio of copper

Measured. Average for annealed polycrystalline copper at room temperature,
`0.350`, with the standard error of that average. [Materials 20](#materials-20), table 10, p. 923

### kCu constant

Thermal conductivity of copper

Measured. Recommended value for well-annealed, high-purity copper at
`300 K`, `401 W/(m·K)`, given by the source to within ±2 % near room
temperature: that bound is taken as a rectangular distribution, whose standard
uncertainty is ±2 %/√3. Alloys conduct markedly less.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 12](#materials-12), p. 332


### ρCu constant

Electrical resistivity of copper

Measured. Recommended total resistivity of annealed copper of purity 99.999 %
or higher at `300 K`, `1.725E-8 Ω·m` (`1.678E-8 Ω·m` at `293 K`), corrected
for thermal expansion. The source gives it to within ±0.5 % from `250 K` to
`350 K`: that bound is taken as a rectangular distribution, whose standard
uncertainty is ±0.5 %/√3. Commercial annealed copper (the IACS standard) is
slightly more resistive, `1.7241E-8 Ω·m` at `20 °C`. [Materials 23](#materials-23), table 2, p. 1161


### αρCu constant

Temperature coefficient of the electrical resistivity of copper

Calculation. `α = (1/ρ)·dρ/dT` at `300 K`, `0.003919 K⁻¹`, from the slope at
`300 K` of the parabola through the recommended resistivities at `250`, `300` and `350 K` of
the source. Its standard uncertainty, `0.000043 K⁻¹` (1.1 %), propagates those of
the three values, taken as independent: a prudent figure, since the errors of a
compilation are rather correlated, which lowers the error of a slope. With it,
the resistivity at a temperature `T` near `300 K` is `ρ·(1+α·(T-300 K))`.
[Materials 23](#materials-23), table 2, p. 1161

### αLCu constant

Linear thermal expansion of copper

Measured. Mean coefficient of linear expansion of the pure metal from `25` to `100 °C`,
`16.8E-6 K⁻¹`, the usual form for engineering. The source gives no uncertainty:
±1 %, the spread between the studies of aluminium compared by
[Materials 26](#materials-26), is our estimate, taken as the bounds of a
rectangular distribution (divided by √3). [Materials 26](#materials-26), table 3, p. 25

## Fe Metal constants

Metal

### ρvFe constant

Iron density (alpha phase)

Measured (alpha phase, BCC). Volumetric density of iron in its alpha
phase (body-centred cubic), stable below `912°C`.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 12](#materials-12) [Materials 2](#materials-2)

### cpFe constant

Specific heat of iron (alpha phase, BCC)

Measured (alpha phase). Specific heat of iron (alpha phase) at `20°C`.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 12](#materials-12) [Materials 2](#materials-2)



### EFe constant

Young modulus of iron

Measured. Best value for polycrystalline iron, `205 GPa`; its uncertainty is
the standard deviation given by the source, which includes the variations
between specimens and methods: cold work lowers E, and annealed iron is nearer
`212 GPa`. [Materials 21](#materials-21), table 8, p. 569

### νFe constant

Poisson ratio of iron

Measured. Best value for polycrystalline iron, `0.282`, with the standard
deviation given by the source, which includes irons and steels of various
compositions. [Materials 21](#materials-21), table 17, p. 582

### kFe constant

Thermal conductivity of iron

Measured. Recommended value for well-annealed, high-purity iron at
`300 K`, `80.2 W/(m·K)`, given by the source to within ±3 % near room
temperature: that bound is taken as a rectangular distribution, whose standard
uncertainty is ±3 %/√3. Alloys conduct markedly less.
The source gives no standard uncertainty: the uncertainty shown is our estimate
of the spread between sources and samples, taken as the bound of a uniform
distribution and divided by √3.
[Materials 12](#materials-12), p. 354


### ρFe constant

Electrical resistivity of iron

Measured. Recommended value for the NBS electrolytic iron reference material
at `300 K`, `10.50E-8 Ω·m` for a residual resistivity ratio of 22.5 (`10.46E-8`
to `10.56E-8 Ω·m` from the purest to the least pure specimens), corrected for
thermal expansion. The source states its high-temperature data accurate to
about 1 to 2 %: ±2 % is taken as the bounds of a rectangular distribution,
whose standard uncertainty is ±2 %/√3. [Materials 24](#materials-24), table 4.1, p. 55



### αρFe constant

Temperature coefficient of the electrical resistivity of iron

Calculation. `α = (1/ρ)·dρ/dT` at `300 K`, `0.005241 K⁻¹`, from the slope at
`300 K` of the parabola through the recommended resistivities at `250`, `300` and `400 K` of
the source. Its standard uncertainty, `0.000142 K⁻¹` (2.7 %), propagates those of
the three values, taken as independent: a prudent figure, since the errors of a
compilation are rather correlated, which lowers the error of a slope. With it,
the resistivity at a temperature `T` near `300 K` is `ρ·(1+α·(T-300 K))`.
[Materials 24](#materials-24), table 4.1, p. 55

### αLFe constant

Linear thermal expansion of iron

Measured. Mean coefficient of linear expansion of the pure metal from `20` to `100 °C`,
`12.2E-6 K⁻¹`, the usual form for engineering. The source gives no uncertainty:
±1 %, the spread between the studies of aluminium compared by
[Materials 26](#materials-26), is our estimate, taken as the bounds of a
rectangular distribution (divided by √3). [Materials 26](#materials-26), table 3, p. 25

## Al Alloy constants

Aluminium alloy 6061, the most common general-purpose aluminium alloy for bars,
tubes and profiles; 6061 is its standard designation (Aluminum Association).

### EAlAlloy constant

Young modulus of aluminium alloy 6061

Typical value for rolled, drawn or extruded 6061, `68.3 GPa` (`9.9×10³ ksi`).
The source gives a typical value for design, without uncertainty. Its
uncertainty is our estimate of the spread between handbooks and between
batches, ±2 % for the modulus and ±0.01 for the Poisson ratio, taken as
the bounds of a rectangular distribution (divided by √3). [Materials 25](#materials-25), table 3.6.2.0, p. 3-269

### νAlAlloy constant

Poisson ratio of aluminium alloy 6061

Typical value for 6061, `0.33`. The source gives a typical value for design, without uncertainty. Its
uncertainty is our estimate of the spread between handbooks and between
batches, ±2 % for the modulus and ±0.01 for the Poisson ratio, taken as
the bounds of a rectangular distribution (divided by √3). [Materials 25](#materials-25), table 3.6.2.0, p. 3-269


### ρvAlAlloy constant

Density of aluminium alloy 6061

Typical value, `2713 kg/m³` (`0.098 lb/in³`). The source gives a typical value without uncertainty: ±0.5 % is our
estimate, taken as the bounds of a rectangular distribution (divided by √3). [Materials 25](#materials-25), table 3.6.2.0, p. 3-269

### cpAlAlloy constant

Specific heat of aluminium alloy 6061

`900 J/(kg·K)` (`0.215 Btu/(lb·°F)`) at `21 °C`. Read on a figure of the source, which gives no uncertainty: ±3 %, for the
reading and the spread between batches, is our estimate, taken as the bounds
of a rectangular distribution (divided by √3). [Materials 25](#materials-25), figure 3.6.2.0, p. 3-273

### kAlAlloy constant

Thermal conductivity of aluminium alloy 6061

`156 W/(m·K)` (`90 Btu/(h·ft·°F)`) for the T6 temper at `21 °C`, well below the
`237 W/(m·K)` of pure aluminium. Read on a figure of the source, which gives no uncertainty: ±3 %, for the
reading and the spread between batches, is our estimate, taken as the bounds
of a rectangular distribution (divided by √3). [Materials 25](#materials-25), figure 3.6.2.0, p. 3-273

### αLAlAlloy constant

Linear thermal expansion of aluminium alloy 6061

`22.7E-6 K⁻¹` (`12.6E-6 /°F`) near `21 °C`. Read on a figure of the source, which gives no uncertainty: ±3 %, for the
reading and the spread between batches, is our estimate, taken as the bounds
of a rectangular distribution (divided by √3). [Materials 25](#materials-25), figure 3.6.2.0, p. 3-273

## Carbon Steel constants

Carbon steel AISI 1025, a mild steel for sheet, tubing and bar; AISI 1025 is its
standard designation (AISI-SAE), about 0.25 % carbon.

### ESteel constant

Young modulus of carbon steel

Typical value for annealed or normalized AISI 1025 carbon steel, `200 GPa`
(`29.0×10³ ksi`). The source gives a typical value for design, without uncertainty. Its
uncertainty is our estimate of the spread between handbooks and between
batches, ±2 % for the modulus and ±0.01 for the Poisson ratio, taken as
the bounds of a rectangular distribution (divided by √3). [Materials 25](#materials-25), table 2.2.1.0(b), p. 2-8

### νSteel constant

Poisson ratio of carbon steel

Typical value for AISI 1025 carbon steel, `0.32`. The source gives a typical value for design, without uncertainty. Its
uncertainty is our estimate of the spread between handbooks and between
batches, ±2 % for the modulus and ±0.01 for the Poisson ratio, taken as
the bounds of a rectangular distribution (divided by √3). [Materials 25](#materials-25), table 2.2.1.0(b), p. 2-8


### ρvSteel constant

Density of carbon steel

Typical value for AISI 1025, `7861 kg/m³` (`0.284 lb/in³`). The source gives a typical value without uncertainty: ±0.5 % is our
estimate, taken as the bounds of a rectangular distribution (divided by √3). [Materials 25](#materials-25), table 2.2.1.0(b), p. 2-8

### cpSteel constant

Specific heat of carbon steel

Mean value for AISI 1025 from `50` to `100 °C`, `486 J/(kg·K)`
(`0.116 Btu/(lb·°F)`). The source gives a typical value without uncertainty: ±2 % is our estimate,
taken as the bounds of a rectangular distribution (divided by √3). [Materials 25](#materials-25), table 2.2.1.0(b), p. 2-8

### kSteel constant

Thermal conductivity of carbon steel

Value for AISI 1025 at `0 °C`, `51.9 W/(m·K)` (`30.0 Btu/(h·ft·°F)`). The source gives a typical value without uncertainty: ±2 % is our estimate,
taken as the bounds of a rectangular distribution (divided by √3). [Materials 25](#materials-25), table 2.2.1.0(b), p. 2-8

### αLSteel constant

Linear thermal expansion of carbon steel

Mean value for AISI 1025 from `21` to `66 °C`, `10.8E-6 K⁻¹` (`6.0E-6 /°F`).
Read on a figure of the source, which gives no uncertainty: ±3 %, for the
reading and the spread between batches, is our estimate, taken as the bounds
of a rectangular distribution (divided by √3). [Materials 25](#materials-25), figure 2.2.1.0, p. 2-9

## Dates constants

### America constants

[IndigenousPeoplesDay](#indigenouspeoplesday-constant).

### IndigenousPeoplesDay constant

Indigenous Peoples' Day recalls the arrival of Christopher Columbus in the
Americas on October 12, 1492, and honours the peoples who lived there.

### Australia constants

[AustraliaDay](#australiaday-constant).

### AustraliaDay constant

Australia Day commemorates the arrival of the First Fleet at Sydney Cove on
January 26, 1788.

### France constants

[BastilleDay](#bastilleday-constant).

### USA constants

[IndependenceDay](#independenceday-constant) and
[MartinLutherKingDeath](#martinlutherkingdeath-constant).

### BastilleDay constant

French national day

### MartinLutherKingDeath constant

Martin Luther King Jr., an African-American clergyman and civil rights movement
leader, was fatally shot at the Lorraine Motel in Memphis, Tennessee, on April
4, 1968, at 6:01 p.m.

### IndependenceDay constant

Independence Day, known colloquially as the Fourth of July, is a federal holiday
in the United States which commemorates the ratification of the Declaration of
Independence by the Second Continental Congress on July 4, 1776, establishing
the United States of America.


## Computing constants

### No constant

The value of "No" is false

### Yes constant

The value of "Yes" is true

### UnixEpoch constant

Date from which all dates are counted in Unix computer systems.

### SinclairZX81RAM constant

Amount of memory in the Sinclair ZX81 personal computer.
This is also the amount of memory used in the video memory for the mouse cursor
at its smallest size on modern computers.

### PageSize constant

Base page size in the virtual memory system of most modern computers. Note that
for performance reason, many modern computers now support multiple page sizes.

### HelloWorld constant

A constant often used in computer programs to denote joy, happiness and the
emergence into the world of some new computer language.


## Primary physics data reference

### CODATA

CODATA 2022: Fundamental Physical Constants. National Institute of Standards and Technology (NIST). [Table](https://physics.nist.gov/cuu/pdf/wall_2022.pdf)

Applies to all unspecified sources for fundamental physical constants.

### Planck 2020

Planck Collaboration (2020). "Planck 2018 results. VI. Cosmological parameters". Astronomy & Astrophysics, 641, A6. arXiv:1807.06209 — DOI: 10.1051/0004-6361/201833910

### Particle Data Group 2024

Particle Data Group (2024). "Review of Particle Physics — Astrophysical Constants". Physical Review D, 110, 030001. DOI: 10.1103/PhysRevD.110.030001

### IAU 2015 Resolution B3

Prša, A., et al. (2016). "Nominal values for selected solar and planetary quantities: IAU 2015 Resolution B3". The Astronomical Journal, 152(2), 41. arXiv:1605.09788 — DOI: 10.3847/0004-6256/152/2/41

### WGS-84

National Geospatial-Intelligence Agency (2014). Department of Defense World Geodetic System 1984: Its Definition and Relationships with Local Geodetic Systems, NGA.STND.0036_1.0.0_WGS84, 3rd ed. (Defining parameters of the WGS-84 reference ellipsoid used by GPS.)

### Reference 4

Park, R.S., et al. (2021). "The JPL Planetary and Lunar Ephemerides DE440 and DE441". The Astronomical Journal, 161(3), 105. DOI: 10.3847/1538-3881/abd414

### Reference 5

Tiesinga, E., et al. (2021). "CODATA recommended values of the fundamental physical constants: 2018". Reviews of Modern Physics, 93(2), 025010. DOI: 10.1103/RevModPhys.93.025010

## Galactic and extragalactic data

### Reference 6

GRAVITY Collaboration (2022). "The mass distribution in the Galactic Centre from interferometric astrometry of multiple stellar orbits". Astronomy & Astrophysics. arXiv:2112.07478 — DOI: 10.1051/0004-6361/202142465 — Mass and distance of Sgr A*, source for `M●SgrA*`, `D●SgrA*` and `R●SgrA*`.

### Reference 7

Event Horizon Telescope Collaboration (2022). "First Sagittarius A* Event Horizon Telescope Results. I. The Shadow of the Supermassive Black Hole in the Center of the Milky Way". The Astrophysical Journal Letters, 930(2), L12. arXiv:2311.08680 — DOI: 10.3847/2041-8213/ac6674

### Reference 8

Eilers, A.-C., et al. (2019). "The Circular Velocity Curve of the Milky Way from 5 to 25 kpc". The Astrophysical Journal, 871(1), 120. arXiv:1810.09466 — DOI: 10.3847/1538-4357/aaf648

### Reference 9

Watkins, L.L., et al. (2019). "Evidence for an Intermediate-Mass Milky Way from Gaia DR2 Halo Globular Cluster Motions". The Astrophysical Journal, 873(2), 118. arXiv:1804.11348 — DOI: 10.3847/1538-4357/ab089f

### Reference 10

Posti, L., & Helmi, A. (2019). "Mass and shape of the Milky Way's dark matter halo with globular clusters from Gaia and Hubble". Astronomy & Astrophysics, 621, A56. arXiv:1805.01408 — DOI: 10.1051/0004-6361/201833355

### Reference 13

Yoon, J., et al. (2010). "A New View of Vega's Composition, Mass, and Age". The Astrophysical Journal, 708(1), 71–79. DOI: 10.1088/0004-637X/708/1/71

### Reference 14

Aufdenberg, J.P., et al. (2006). "First Results from the CHARA Array. VII. Long-Baseline Interferometric Measurements of Vega Consistent with a Pole-On, Rapidly Rotating Star". The Astrophysical Journal, 645(1), 664–675. arXiv:astro-ph/0603327 — DOI: 10.1086/504149

### Reference 29

Li, S., Riess, A.G., & Yuan, W. (2021). The Astrophysical Journal, 920, 84. DOI: 10.3847/1538-4357/ac1597 — Cepheid distance to M31 (761 ± 11 kpc), source for the distance to the Andromeda galaxy `DNGC224`.

### Reference 31

Sick, J., Courteau, S., Cuillandre, J.-C., et al. (2015). IAU Symposium 311, 82 (arXiv:1410.0017) — M31 stellar mass and mass-to-light modelling, source for the Andromeda dark matter fraction `fDMNGC224`.

### Reference 32

Licquia, T.C., & Newman, J.A. (2015). The Astrophysical Journal, 806, 96. DOI: 10.1088/0004-637X/806/1/96 — Milky Way stellar mass, source for the Milky Way dark matter fraction `fDMG`.

### Reference 34

Nieten, C., Neininger, N., Guélin, M., et al. (2006). Astronomy & Astrophysics, 453, 459. DOI: 10.1051/0004-6361:20035672 — M31 disk extent from CO and HI surveys, source for the Andromeda galaxy disk radius `RNGC224`.

### Reference 35

Watkins, L.L., Evans, N.W., & An, J.H. (2010). Monthly Notices of the Royal Astronomical Society, 406, 264. DOI: 10.1111/j.1365-2966.2010.16708.x — Tracer mass estimators applied to the Andromeda satellite system, source for the Andromeda galaxy total mass `MNGC224` and the dynamical mass in `fDMNGC224`.

### Reference 36

Zhang, X., Chen, B., Chen, P., Sun, J., & Tian, Z. (2024). Monthly Notices of the Royal Astronomical Society, 528, 2653. DOI: 10.1093/mnras/stae025 — Updated dynamical mass of the Andromeda galaxy, corroborating `MNGC224`.

### Reference 37

Jacobson, R.A., et al. JPL Solar System Dynamics — Planetary Satellite Physical Parameters, GM of the planets alone from the satellite ephemerides MAR097, JUP365, SAT441, URA111, NEP097 and PLU060. [Source](https://ssd.jpl.nasa.gov/sats/phys_par/) Accessed: October 2026.

### Reference 38

Kuhn, J.R., Bush, R., Emilio, M., & Scholl, I.F. (2012). "The Precise Solar Shape and Its Variability". Science, 337(6102), 1638–1640. DOI: 10.1126/science.1223231 — Equator-to-pole difference of the solar radius, 7.2 ± 0.5 mas, source for `Rp☉` and `f☉`.

### Reference 39

NASA Planetary Data System, Geosciences Node. Header records of the gravity fields JGMESS_160A (Konopliv et al. 2020, MESSENGER: GM☿ = 22031.86869 ± 0.00120 km³/s²) and SHGJ180U (Konopliv et al. 1999, Magellan: GM♀ = 324858.59208 ± 0.00638 km³/s²). [Source](https://pds-geosciences.wustl.edu/) Accessed: October 2026.

### Reference 40

Mankovich, C., Marley, M.S., Fortney, J.J., & Movshovitz, N. (2019). "Cassini Ring Seismology as a Probe of Saturn's Interior. I. Rigid Rotation". The Astrophysical Journal, 871(1), 1. arXiv:1805.10286 — DOI: 10.3847/1538-4357/aaf798 — Rotation period of Saturn's interior, source for `Prot♄`.

### Reference 41

Lamy, L., Prangé, R., Berthier, J., et al. (2025). "A new rotation period and longitude system for Uranus". Nature Astronomy, 9(5). DOI: 10.1038/s41550-025-02492-z — Source for `Prot⛢`.

### Reference 42

Warwick, J.W., et al. (1989). "Voyager Planetary Radio Astronomy at Neptune". Science, 246(4936), 1498–1501. DOI: 10.1126/science.246.4936.1498 — Radio rotation period of Neptune, 16.11 ± 0.05 h, source for `Prot♆`.

### Reference 43

Capitaine, N., Wallace, P.T., & Chapront, J. (2003). "Expressions for IAU 2000 precession quantities". Astronomy & Astrophysics, 412, 567–586. DOI: 10.1051/0004-6361:20031539 — Obliquity of the ecliptic at J2000, ε₀ = 84381.406″, adopted by IAU 2006 Resolution B1; source for `ϵ♁`.

### Reference 44

Petit, G., & Luzum, B. (eds.) (2010). IERS Conventions (2010). IERS Technical Note No. 36. Verlag des Bundesamts für Kartographie und Geodäsie, Frankfurt am Main. — Earth rotation angle, 1.00273781191135448 turns per UT1 day; source for `Prot♁` and `ωrot♁`.

### Reference 45

Wieczorek, M.A., Jolliff, B.L., Khan, A., et al. (2006). "The constitution and structure of the lunar interior". Reviews in Mineralogy and Geochemistry, 60(1), 221–364. DOI: 10.2138/rmg.2006.60.3 — Mean semi-major axis and eccentricity of the lunar orbit, source for `a☽` and `e☽`.

### Particle physics data

### Reference 15

ATLAS-CONF-2023-037: "ATLAS sets record precision on Higgs boson's mass" (CERN, July 21, 2023).

### Reference 16

CMS Collaboration (2026): "High-precision measurement of the W boson mass with the CMS experiment", Nature (published online April 8, 2026).

### Reference 17

LEP Electroweak Working Group, "A Combination of Preliminary Electroweak Measurements and Constraints on the Standard Model," arXiv:hep-ex/0605011, often summarized in Physics Reports 427 (2006) 257–454.
Solar data

### Reference 18

Haberreiter, M., Schmutz, W., & Kosovichev, A.G. (2008). "Solving the Discrepancy between the Seismic and Photospheric Solar Radius". The Astrophysical Journal Letters, 675(1), L53–L56. DOI: 10.1086/529492

### Reference 19

Mamajek, E.E., et al. (2015). "On the Age and Binarity of Fomalhaut". The Astrophysical Journal, 800(2), L17. arXiv:1412.5018 — DOI: 10.1088/2041-8205/800/2/L17

### Reference 20

Snodgrass, H.B., & Ulrich, R.K. (1990). "Rotation of Doppler features in the solar photosphere". The Astrophysical Journal, 351, 309–316. DOI: 10.1086/168467

### Reference 21

Beck, J.G. (2000). "A comparison of differential rotation measurements". Solar Physics, 191(1), 47–70. DOI: 10.1023/A:1005226402796

## Planetary and lunar data

### Reference 22

Archinal, B.A., et al. (2018). "Report of the IAU Working Group on Cartographic Coordinates and Rotational Elements: 2015". Celestial Mechanics and Dynamical Astronomy, 130(3), 22. DOI: 10.1007/s10569-017-9805-5

### Reference 23

NASA JPL Solar System Dynamics — Horizons On-Line Ephemeris System. URL: https://ssd.jpl.nasa.gov/horizons/ Accessed: February 2026. Epoch: J2000.0 (JD 2451545.0)

### Reference 24

McCarthy, D.D., & Seidelmann, P.K. (2009). Time: From Earth Rotation to Atomic Physics. Wiley-VCH, Weinheim. ISBN: 978-3-527-40780-4 — Julian, Gregorian and tropical years; the mean tropical year at J2000, 365.2421896698 days, follows the planetary theory of Laskar (1986), Astronomy & Astrophysics, 157, 59–70.

### Reference 25

Williams, J.G., et al. (2014). "Lunar interior properties from the GRAIL mission". Journal of Geophysical Research: Planets, 119(7), 1546–1578. DOI: 10.1002/2013JE004559

### Reference 26


Nimmo, F., et al. (2017). "Mean radius and shape of Pluto and Charon from New Horizons images". Icarus, 287, 12–29. arXiv:1603.00821 — DOI: 10.1016/j.icarus.2016.06.027

### Reference 27

Meeus, J. (1998). Astronomical Algorithms, 2nd ed. Willmann-Bell Inc., Richmond, Virginia. ISBN: 978-0-943396-61-3. Chapter 38: Perihelion and Aphelion of the Planets; Chapter 50: Perigee and Apogee of the Moon, pp. 355–358. (Planetary orbital periods derived from the Chapter 38 elements; lunar perigee formula from Chapter 50.)

### Reference 28

Williams, D.R. NASA Planetary Fact Sheet. NASA Space Science Data Coordinated Archive (NSSDCA), Goddard Space Flight Center. [Source](https://nssdc.gsfc.nasa.gov/planetary/factsheet/) Accessed: June 2026. (Sidereal orbital periods of the giant planets, used as an approximation of the anomalistic period.)

## Materials & Fluids data

### Materials 1

Lemmon, E.W., Jacobsen, R.T., Penoncello, S.G., & Friend, D.G. (2000). "Thermodynamic Properties of Air and Mixtures of Nitrogen, Argon, and Oxygen from 60 to 2000 K at Pressures to 2000 MPa". J. Phys. Chem. Ref. Data, 29(3), 331–385. DOI: 10.1063/1.1285884

### Materials 2

NIST WebBook of Chemistry (2024). National Institute of Standards and Technology. [Source](https://webbook.nist.gov/chemistry) — Accessed: March 2026

### Materials 3

Chase, M.W. (1998). NIST-JANAF Thermochemical Tables, 4th ed. J. Phys. Chem. Ref. Data, Monograph 9. American Chemical Society / AIP.

### Materials 4

Wagner, W., & Pruss, A. (2002). "The IAPWS Formulation 1995 for the Thermodynamic Properties of Ordinary Water Substance for General and Scientific Use". J. Phys. Chem. Ref. Data, 31(2), 387–535. DOI: 10.1063/1.1461829

### Materials 5

Malitson, I.H. (1965). "Interspecimen Comparison of the Refractive Index of Fused Silica". J. Opt. Soc. Am., 55(10), 1205–1209. DOI: 10.1364/JOSA.55.001205

### Materials 7

Corning Incorporated (2023). Corning HPFS Fused Silica — Standard Grade Optical Properties. Product datasheet. [Source](https://www.corning.com)

### Materials 8

Fleming, J.W. (1984). "Dispersion in GeO2-SiO2 glasses". Applied Optics, 23(24), 4486–4493. DOI: 10.1364/AO.23.004486

### Materials 9

Dianov, E.M., & Guryanov, A.N. (2010). "High-power Raman fiber lasers". Quantum Electronics, 40(7), 579–599. DOI: 10.1070/QE2010v040n07ABEH014211

### Materials 10

Glassbrenner, C.J., & Slack, G.A. (1964). "Thermal Conductivity of Silicon and Germanium from 3°K to the Melting Point". Physical Review, 134(4A), A1058–A1069. DOI: 10.1103/PhysRev.134.A1058

### Materials 11

Hull, R. (Ed.) (1999). Properties of Crystalline Silicon. EMIS Datareviews Series No. 20. IEE, London. ISBN: 0-85296-933-3

### Materials 12

Ho, C.Y., Powell, R.W., & Liley, P.E. (1972). "Thermal Conductivity of the Elements". J. Phys. Chem. Ref. Data, 1(2), 279–421. DOI: 10.1063/1.3253100

### Materials 13

Slack, G.A. (1973). "Nonmetallic crystals with high thermal conductivity". J. Phys. Chem. Solids, 34(2), 321–335. DOI: 10.1016/0022-3697(73)90092-9

### Materials 14

Zaitsev, A.M. (2001). Optical Properties of Diamond: A Data Handbook. Springer, Berlin. ISBN: 3-540-66603-8

### Materials 15

Schott AG (2023). Optical Glass Data Sheets. [Source](https://www.schott.com/en-gb/products/optical-glass) — Accessed: March 2026

### Materials 16
 Dobrovinskaya, E.R., Lytvynov, L.A., & Pishchik, V. (2009). Sapphire: Material, Manufacturing, Applications. Springer, Boston. ISBN: 978-0-387-85694-0

### Materials 17

Burnett, J.H., Levine, Z.H., & Shirley, E.L. (2001). "Intrinsic birefringence in calcium fluoride and barium fluoride". Physical Review B, 64(24), 241102. DOI: 10.1103/PhysRevB.64.241102

### Materials 18

Luke, K., Okawachi, Y., Lamont, M.R.E., Gaeta, A.L., & Lipson, M. (2015). "Broadband mid-infrared frequency comb generation in a Si3N4 microresonator". Optics Letters, 40(21), 4823–4826. DOI: 10.1364/OL.40.004823

### Materials 19

NIST Materials Measurement Laboratory (2024). Materials Properties Database. [Source](https://trc.nist.gov) — Accessed: March 2026

### Materials 20

Ledbetter, H.M., & Naimon, E.R. (1974). "Elastic Properties of Metals and Alloys. II. Copper". J. Phys. Chem. Ref. Data, 3(4), 897–935. DOI: 10.1063/1.3253150

### Materials 21

Ledbetter, H.M., & Reed, R.P. (1973). "Elastic Properties of Metals and Alloys, I. Iron, Nickel, and Iron-Nickel Alloys". J. Phys. Chem. Ref. Data, 2(3), 531–618. DOI: 10.1063/1.3253127

### Materials 22

Desai, P.D., James, H.M., & Ho, C.Y. (1984). "Electrical Resistivity of Aluminum and Manganese". J. Phys. Chem. Ref. Data, 13(4), 1131–1172. DOI: 10.1063/1.555725

### Materials 23

Matula, R.A. (1979). "Electrical resistivity of copper, gold, palladium, and silver". J. Phys. Chem. Ref. Data, 8(4), 1147–1298. DOI: 10.1063/1.555614

### Materials 24

Hust, J.G., & Lankford, A.B. (1984). "Update of Thermal Conductivity and Electrical Resistivity of Electrolytic Iron, Tungsten, and Stainless Steel". NBS Special Publication 260-90, National Bureau of Standards, Boulder. [Source](https://www.nist.gov/system/files/documents/2016/10/06/SP260-90.PDF)

### Materials 25

Department of Defense (2003). MIL-HDBK-5J, "Metallic Materials and Elements for Aerospace Vehicle Structures", 31 January 2003 (equivalent to MMPDS-01). [Source](https://everyspec.com/MIL-HDBK/MIL-HDBK-0001-0099/MIL_HDBK_5J_139/)

### Materials 26

Hidnert, P., & Souder, W. (1950). "Thermal Expansion of Solids". Circular of the National Bureau of Standards 486, Washington. [Source](https://nvlpubs.nist.gov/nistpubs/Legacy/circ/nbscircular486.pdf)

### Materials 27

IAPWS (2024). R11-24, "Revised Release on the Ionization Constant of H₂O". International Association for the Properties of Water and Steam, 29 June 2024. [Source](https://iapws.org/relguide/Ionization.html)

### Materials 28

Goldberg, R.N., Kishore, N., & Lennen, R.M. (2002). "Thermodynamic Quantities for the Ionization Reactions of Buffers". J. Phys. Chem. Ref. Data, 31(2), 231–370. DOI: 10.1063/1.1416902

### Materials 29

Maryott, A.A., & Buckley, F. (1953). Table of Dielectric Constants and Electric Dipole Moments of Substances in the Gaseous State. National Bureau of Standards Circular 537, Washington, D.C. [Source](https://nvlpubs.nist.gov/nistpubs/Legacy/circ/nbscircular537.pdf) — Table 2.2, recommended values of ε − 1 for the reference gases at 20 °C and 1 atm.

### Materials 30

Li, H.H. (1980). "Refractive index of silicon and germanium and its wavelength and temperature derivatives". Journal of Physical and Chemical Reference Data, 9(3), 561–658. DOI: 10.1063/1.555624 — Refractive index of silicon at 293 K, 3.4757 at 1.55 µm, source for `nSi`.

### Materials 31

IAPWS (2009). R10-06(2009), "Revised Release on the Equation of State 2006 for H₂O Ice Ih". International Association for the Properties of Water and Steam, Doorwerth, September 2009. [Source](https://iapws.org/documents/release/Ice-2009.download) — table 5, uncertainty of the melting enthalpy; table 6, enthalpy of ice at the normal pressure melting point, source for `KfH2O`.

### Materials 32

Lemmon, E.W., Bell, I.H., Huber, M.L., & McLinden, M.O. "Thermophysical Properties of Fluid Systems". NIST Chemistry WebBook, NIST Standard Reference Database 69, computed from the IAPWS-95 formulation of Wagner & Pruss (2002). [Source](https://webbook.nist.gov/chemistry/fluid/) — saturation properties of water around 373.12 K, and liquid water at 273.16 K and 101.325 kPa, sources for `KbH2O` and `KfH2O`.
