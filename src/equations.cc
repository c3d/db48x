// ****************************************************************************
//  equations.cc                                                  DB48X project
// ****************************************************************************
//
//   File Description:
//
//      Implementation of the equations library
//
//
//
//
//
//
//
//
// ****************************************************************************
//   (C) 2024 Christophe de Dinechin <christophe@dinechin.org>
//   This software is licensed under the terms outlined in LICENSE.txt
// ****************************************************************************
//   This file is part of DB48X.
//
//   DB48X is free software: you can redistribute it and/or modify
//   it under the terms outlined in the LICENSE.txt file
//
//   DB48X is distributed in the hope that it will be useful,
//   but WITHOUT ANY WARRANTY; without even the implied warranty of
//   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
// ****************************************************************************

#include "equations.h"

#include "expression.h"
#include "grob.h"
#include "parser.h"
#include "renderer.h"
#include "solve.h"
#include "tag.h"
#include "variables.h"

#include <algorithm>

RECORDER(equations,         16, "Equation objects");
RECORDER(equations_error,   16, "Error on equation objects");


// ============================================================================
//
//   Equation definitions
//
// ============================================================================

static const cstring basic_equations[] =
// ----------------------------------------------------------------------------
//   List of basic equations
// ----------------------------------------------------------------------------
//   clang-format off
{

    // ------------------------------------------------------------------------
    "Columns and Beams", nullptr,
    // ------------------------------------------------------------------------
    //T#*: 21 vars 14 eqns 10 sims 10 secs
    "Elastic Buckling",  "{ "
    "  '(Pcr_kN)=(Ⓒπ²*(E_kPa)*(A_cm²))/sq((K*(L_m))/(r_cm))' "
    "  '(Pcr_kN)=(Ⓒπ²*(E_kPa)*(I_mm^4))/sq(K*(L_m))' "
    "  '(σcr_kPa)=(Pcr_kN)/(A_cm²)' "
    "  '(r_cm)²=(I_mm^4)/(A_cm²)' "
    "}",

    "Eccentric Columns", "{"
    "  '(σmax_kPa)=((P_kN)/(A_cm²))*(1+((ε_cm)*(c_cm))/sq(r_cm)*inv(cos(K/2*((L_m)/(r_cm))*sqrt((P_kN)/((E_kPa)*(A_cm²)))*1_r)))'"
    "  '(r_cm)²=(I_mm^4)/(A_cm²)'"
    "}",

    "Simple Deflection", "{"
    "  '(y_cm)=((P_kN)*((L_m)-(a_m)))*(x_m)/(6*(L_m)*(E_kPa)*(I_mm^4))*(x²+(L-a)²-L²)-((M_N*m)*x)/(E*I)*((c_m)-x²/(6*L)-L/3-c²/(2*L))-((w_N/m)*x)/(24*E*I)*(L³+x²*(x-2*L))'"
    "}",

    "Simple Slope", "{"
    "  '(θ_°)=(1_r)*(((P_N)*((L_m)-(a_m)))/(6*L*(E_kPa)*(I_mm^4))*(3*(x_m)²+(L-a)²-L²)-(M_N*m)/(E*I)*(c-(x²+c²)/(2*L)-L/3)-(w_N/m)/(24*E*I)*(L³+x²*(4*x-6*L)))'"
    "}",

    "Simple Moment", "{"
    "  '(Mx_N*m)=(P_N)*IFTE((x_m)≤(a_m);((L_m)-(a_m))*(x_m);(L-x)*a)/L+(M_N*m)*IFTE(x≤(c_m);x;x-L)/L+((w_N/m)*x*(L-x))/2'"
    "}",

    "Simple Shear", "{"
    "  '(V_N)=((P_N)*((L_m)-(a_m)))/L+(M_N*m)/L+((w_N/m)*(L-2*(x_m)))/2'"
    "}",

    "Cantilever Deflection", "{"
    "  '(y_m)=((P_N)*IFTE((x_m)≤(a_m);x;a)²)/(6*(E_kPa)*(I_mm^4))*IFTE(x≤a;x-3*a;a-3*x)+(M_N*m)*IFTE(x≤(c_m);x²;c*(2*x-c))/(2*E*I)-((w_N/m)*x²)/(24*E*I)*(6*L²-4*L*x+x²)'"
    "}",

    "Cantilever Slope", "{"
    "  '(θ_°)=(1_r)*((P_N)*IFTE((x_m)≤(a_m);x*(x-2*a);-a²)/(2*(E_kPa)*(I_mm^4))+(M_N*m)*IFTE(x≤(c_m);x;c)/(E*I)-((w_N/m)*x)/(6*E*I)*(3*L²-3*L*x+x²))'"
    "}",

    "Cantilever Moment", "{"
    "  '(Mx_N*m)=IFTE((x_m)≤(a_m);1;0)*(P_N)*((x_m)-(a_m))+IFTE(x≤(c_m);1;0)*(M_N*m)-(w_N/m)/2*(L²-2*L*x+x²)'"
    "}",


    "Cantilever Shear", "{"
    "  '(V_N)=IFTE((x_m)≤(a_m);1;0)*(P_N)+(w_N/m)*((L_m)-(x_m))'"
    "}",



    // ------------------------------------------------------------------------
    "Electricity", nullptr,
    // ------------------------------------------------------------------------
    //T#*: 78 vars 67 eqns 32 sims 30 secs

    "Coulomb’s Law & E Field",  "{ "
    "  '(F_N)=1/(4*Ⓒπ*Ⓒε₀*εr)*((q1_C)*(q2_C)/(r_m)²)' "
    "  '(Er_(N/C))=(F_N)/(qtest_C)' "
    "}",

    "E Field Infinite Line",  "{ "
    "  '(Er_(N/C))=1/(2*Ⓒπ*Ⓒε₀*εr)*((λ_(C/m))/(r_m))' "
    "  '(λ_(C/m))=(Q_C)/(L_m)' "
    "}",

    "E Field Finite Line",  "{ "
    "  '(Er_(N/C))=1/(4*Ⓒπ*Ⓒε₀*εr)*((λ_(C/m))/(r_m)*(SIN(θ₁_r)-SIN(θ₂_r)))' "
    "  '(λ_(C/m))=(Q_C)/(L_m)' "
    "}",

    "E Field Infinite Plate",  "{ "
    "  '(Ep_(N/C))=(σ_(μC/cm²))/(2*Ⓒε₀*εr)' "
    "  '(σ_(μC/cm²))=(Q_μC)/(A_(cm²))' "
    "}",

    "Ohm’s Law & Power",  "{ "
    "  '(V_V)=(I_A)*(R_Ω)' "
    "  '(P_W)=(V_V)*(I_A)' "
    "  '(P_W)=(I_A)²*(R_Ω)' "
    "  '(P_W)=(V_V)²/(R_Ω)' "
    "}",

    "Volt Divider",  "{ "
    "  '(V1_V)=(V_V)*((R1_Ω)/((R1_Ω)+(R2_Ω)))' "
    "}",

    "Current Divider",  "{ "
    "  '(I1_A)=(I_A)*((R2_Ω)/((R1_Ω)+(R2_Ω)))' "
    "}",

    "Wire Resistance",  "{ "
    "  '(R_Ω)=(ρ_(Ω*m))*(L_m)/(A_(m²))' "
    "}",

    "Resistivity & Conductivity",  "{ "
    "  '(ρ_(Ω*m))=(ρ0_(Ω*m))*(1+UBASE(αT_K^-1)*(UBASE(T_K)-UBASE(T0_K)))' "
    "  '(σ_(S/m))=1/(ρ_(Ω*m))' "
    "}",

    "Series & Parallel R",  "{ "
    "  '(Rs_Ω)=(R1_Ω)+(R2_Ω)'"
    "  '1/(Rp_Ω)=1/(R1_Ω)+1/(R2_Ω)' "
    "}",

    "Series & Parallel C",  "{ "
    "  '1/(Cs_μF)=1/(C1_μF)+1/(C2_μF)' "
    "  '(Cp_μF)=(C1_μF)+(C2_μF)' "
    "}",

    "Series & Parallel L",  "{ "
    "  '(Ls_mH)=(L1_mH)+(L2_mH)' "
    "  '1/(Lp_mH)=1/(L1_mH)+1/(L2_mH)' "
    "}",

    "Capacitive Energy",  "{ "
    "  '(E_J)=(1/2)*(C_μF)*(V_V)²' "
    "  '(E_J)=(1/2)*(q_μC)*(V_V)' "
    "  '(E_J)=(q_μC)²/(2*(C_μF))' "
    "}",

    "Volumic Density Electric Energy",  "{ "
    "  '(uE_(J/m^3))=(1/2)*Ⓒε₀*εr*(E_(V/m))²' "
    "}",

    "Inductive Energy",  "{ "
    "  '(E_J)=(1/2)*(L_mH)*(I_A)²' "
    "}",

    "RLC Current Delay",  "{ "
    "  'TAN(φs_°)=((XL_Ω)-(XC_Ω))/(R_Ω)' "
    "  'TAN(φp_°)=(1/(XC_Ω)-1/(XL_Ω))*(R_Ω)' "
    "  '(XC_Ω)=1/(((ω_(r/s))/(1_r))*(C_μF))' "
    "  '(XL_Ω)=(ω_(r/s))/(1_r)*(L_mH)' "
    "  '(ω_(r/s))=2*(Ⓒπ_r)*(f_Hz)' "
    "}",

    "DC Capacitor Current",  "{ "
    "  '(I_A)=(C_μF)*((ΔV_V)/(Δt_s))' "
    "  '(ΔV_V)=(Vf_V)-(Vi_V)' "
    "  '(Δt_μs)=(tf_μs)-(ti_μs)' "
    "}",

    "Capacitor Charge",  "{ "
    "  '(q_C)=(C_μF)*(V_V)' "
    "}",

    "DC Inductor Voltage",  "{ "
    "  '(V_V)=-(L_mH)*((ΔIL_A)/(Δt_μs))' "
    "  '(ΔIL_A)=(ILf_A)-(ILi_A)' "
    "  '(Δt_μs)=(tf_μs)-(ti_μs)' "
    "}",

    "RC Transient",  "{ "
    "  '(V_V)=(Vf_V)-((Vf_V)-(Vi_V))*EXP((-(t_ms))/((R_Ω)*(C_F)))' "
    "}",
// Error in the placing of (R_Ω) that should be in the numerator
    "RL Transient",  "{ "
//    "  '(I_A)=1/(R_Ω)*((Vf_V)-((Vf_V)-(Vi_V))*EXP((-(t_μs))/((R_Ω)*(L_mH))))' "
    "  '(I_A)=1/(R_Ω)*((Vf_V)-((Vf_V)-(Vi_V))*EXP((-(t_μs)*(R_Ω))/(L_mH)))' "

    "}",
    // Modif of radian in eqn (4)
    "Resonant Frequency",  "{ "
    "  'Qs=1/(R_Ω)*√((L_mH)/(C_μF))' "
    "  'Qp=(R_Ω)*√((C_μF)/(L_mH))' "
    "  '(ω₀_(r/s))=2*(Ⓒπ_r)*(f0_Hz)' "
    "  '(ω₀_(r/s))=(1_r)/√((L_mH)*(C_μF))' "
    "}",

    "Plate Capacitor",  "{ "
    "  '(C_μF)=Ⓒε₀*εr*(A_(cm²))/(d_cm)' "
    "  '(ΔV_V)=(Ein_(V/m))*(d_cm)' "
    "  '(Ein_(N/C))=(σ_(μC/cm²))/(Ⓒε₀*εr)' "
    "  '(σ_(μC/m²))=(Q_μC)/(A_(cm²))' "
    "}",

    "Cylindrical Capacitor",  "{ "
    "  '(C_μF)=2*Ⓒπ*Ⓒε₀*εr*(L_cm)/(LN((ro_cm)/(ri_cm)))' "
    "  '(ΔV_V)=(Q_μC)*(LN((ro_cm)/(ri_cm)))/(2*Ⓒπ*Ⓒε₀*εr*(L_cm))' "
    "}",

    "Solenoid Inductance",  "{ "
    "  '(L_mH)=Ⓒμ₀*μr*(n_cm^-1)²*(A_(cm²))*(h_cm)' "
    "}",

    "Toroid Inductance",  "{ "
    "  '(L_mH)=Ⓒμ₀*μr*N²*(h_cm)/(2*Ⓒπ)*LN((ro_cm)/(ri_cm))' "
    "}",

    "Sinusoidal Voltage",  "{ "
    "  '(V_V)=(Vmax_V)*SIN((ω_(r/s))*(t_μs)+(φ_°))' "
    "  '(ω_(r/s))=2*(Ⓒπ_r)*(f_Hz)' "
    "}",

    "Sinusoidal Current",  "{ "
    "  '(I_A)=(Imax_A)*SIN((ω_(r/s))*(t_s)+(φ_°))' "
    "  '(ω_(r/s))=2*(Ⓒπ_r)*(f_Hz)' "
    "}",

    // Example of the following in
    // https://en.wikipedia.org/wiki/Drift_velocity#Numerical_example
    "Drift Speed & Current Density",  "{ "
    "  '(vd_(m/s))=(I_A)/((n_(m^-3))*Ⓒqe*(A_(cm²)))' "
    "  '(J_(A/m²))=(vd_(m/s))*(ρ_(C/m^3))' "
    "  '(J_(A/m²))=(σ_(S/m))*(E_(V/m))' "
    "}",

    // Example of the following in
    // https://en.wikipedia.org/wiki/Electron_mobility#Examples
    // In Ge typical values can be μe=500_(cm²/(V*s)) μh=200_(cm²/(V*s)) meeff_kg='0.12*Ⓒme'
    // mheff_kg='0.5*Ⓒme'  ne=1.04e19_(cm^-3)  nh=6.0e18_(m^-3) E=6.0e-9_V/m
    "Electron & Hole Mobilities",  "{ "
    "  '(J_(A/m²))=(Je_(A/m²))+(Jh_(A/m²))' "
    "  '(Je_(A/m²))=Ⓒqe*(ne_(m^-3))*(μe_(cm²/(V*s)))*(E_(V/m))' "
    "  '(Jh_(A/m²))=Ⓒqe*(nh_(m^-3))*(μh_(cm²/(V*s)))*(E_(V/m))' "
    "  '(μe_(cm²/(V*s)))=Ⓒqe*(τc_s)/(meeff_kg)' "
    "  '(μh_(cm²/(V*s)))=Ⓒqe*(τc_s)/(mheff_kg)' "
    "  '(σ_(S/m))=Ⓒqe*((μe_(cm²/(V*s)))*(ne_(m^-3))+(μh_(cm²/(V*s)))*(nh_(m^-3)))' "
    "}",

    // ------------------------------------------------------------------------
    "Fluids", nullptr,
    // ------------------------------------------------------------------------
    //T#*: 30 vars 30 eqns 4 sims 4 secs in Fluids
    "Pressure at Depth",  "{ "
    "  '(P_kPa)=(P0_atm)+(ρ_(kg/m^3))*Ⓒg*(h_m)' "
    "}",

    // WARNING Errors in HP50G_AUR.pdf for eqns 7 & 8
    // ("*" instead of"-") but not in HP50G
    // WARNING doesn't work on the native HP50G
    "Bernoulli Equation",  "{ "
    "  '(ΔP_Pa)/(ρ_(kg/m^3))+((v2_(m/s))²-(v1_(m/s))²)/2+Ⓒg*(Δy_m)' "
    "  '(ΔP_Pa)/(ρ_(kg/m^3))+((v2_(m/s))²)*(1-((A2_(m²))/(A1_(m²)))²)/2+Ⓒg*(Δy_m)' "
    "  '(ΔP_Pa)/(ρ_(kg/m^3))+((v1_(m/s))²)*(((A1_(m²))/(A2_(m²)))²-1)/2+Ⓒg*(Δy_m)' "
    "  '(ΔP_Pa)=(P2_Pa)-(P1_Pa)' "
    "  '(Δy_m)=(y2_m)-(y1_m)' "
    "  '(M_(kg/s))=(ρ_(kg/m^3))*(Q_(m^3/s))' "
    "  '(Q_(m^3/s))=(A2_(m²))*(v2_(m/s))' "
    "  '(Q_(m^3/s))=(A1_(m²))*(v1_(m/s))' "
    "  '(A1_(m²))=(Ⓒπ*(D1_m)²)/4' "
    "  '(A2_(m²))=(Ⓒπ*(D2_m)²)/4' "
    "}",

    // WARNING doesn't work on the native HP50G
    "Flow with Losses",  "{ "
    "  '(M_(kg/s))*((ΔP_Pa)/(ρ_(kg/m^3))+((v2_(m/s))²-(v1_(m/s))²)/2+Ⓒg*(Δy_m)+(hL_((m/s)²)))=(W_W)' "
    "  '(M_(kg/s))*((ΔP_Pa)/(ρ_(kg/m^3))+(((v2_(m/s))²)*(1-((A2_(m²))/(A1_(m²)))²))/2+Ⓒg*(Δy_m)+(hL_((m/s)²)))=(W_W)' "
    "  '(M_(kg/s))*((ΔP_Pa)/(ρ_(kg/m^3))+(((v1_(m/s))²)*(((A1_(m²))/(A2_(m²)))²-1))/2+Ⓒg*(Δy_m)+(hL_((m/s)²)))=(W_W)' "
    "  '(ΔP_Pa)=(P2_Pa)-(P1_Pa)' "
    "  '(Δy_m)=(y2_m)-(y1_m)' "
    "  '(M_(kg/s))=(ρ_(kg/m^3))*(Q_(m^3/s))' "
    "  '(Q_(m^3/s))=(A2_(m²))*(v2_(m/s))' "
    "  '(Q_(m^3/s))=(A1_(m²))*(v1_(m/s))' "
    "  '(A1_(m²))=(Ⓒπ*(D1_m)²)/4' "
    "  '(A2_(m²))=(Ⓒπ*(D2_m)²)/4' "
    "}",

    // WARNING: Missing or undefined parameter "f" in eqn 1
    // WARNING doesn't work on the native HP50G
   // f represents probably the Fanning friction factor which is near 0 with
   // the high RE number of the example the absolute roughness coefficient ϵ_in
   // is defined as a variable in both the HP50G and the manual but here it is
   // absent of all actual eqns
   //24-11-12 I replace the call for FANNING by the corresponding calculation in eqn (2). Error in last eqn
    "Flow In Full Pipes",  "{ "
    "  '(ρ_(kg/m^3))*((Ⓒπ*(D_m)²)/4)*(vavg_(m/s))*((ΔP_Pa)/(ρ_(kg/m^3))+Ⓒg*(Δy_m)+(vavg_(m/s))²*(2*f*((L_m)/(D_m))+ΣK/2))=(W_W)' "
  //"  'f=FANNING((ε_m)/(D_m);Reynolds)' "
    // Fanning factor: 16/Re in laminar flow; in turbulent flow, Serghides'
    // explicit form of Colebrook gives the Darcy factor, four times larger
    "  'f=IFTE(Reynolds ≤ 2100;16/Reynolds;((4.781-((-2*log(((ϵ_m)/(D_m))/3.7+12/Reynolds)-4.781)²/((-2*log(((ϵ_m)/(D_m))/3.7+2.51*(-2*log(((ϵ_m)/(D_m))/3.7+12/Reynolds))/Reynolds))-2*(-2*log(((ϵ_m)/(D_m))/3.7+12/Reynolds))+4.781)))^-2)/4)' "
    "  '(ΔP_Pa)=(P2_Pa)-(P1_Pa)' "
    "  '(Δy_m)=(y2_m)-(y1_m)' "
    "  '(M_(kg/s))=(ρ_(kg/m^3))*(Q_(m^3/s))' "
    "  '(Q_(m^3/s))=(A_(m²))*(vavg_(m/s))' "
    "  '(A_(m²))=Ⓒπ*(D_m)²/4' "
    "  'Reynolds=(D_m)*(vavg_(m/s))*(ρ_(kg/m^3))/(μ_(kg/(m*s)))' "
    "  '(n_(m²/s))=(μ_(kg/(m*s)))/(ρ_(kg/m^3))' "
    "}",

    // ------------------------------------------------------------------------
    "Forces And Energy", nullptr,
    // ------------------------------------------------------------------------
    //T#*: 37 vars 34 eqs 8 sims 8 secs

    "Linear Mechanics",  "{ "
    "'(F_N)=(m_kg)*(a_(m/s²))' "
    "'(Ki_J)=1/2*(m_kg)*(vi_(m/s))²' "
    "'(Kf_J)=1/2*(m_kg)*(vf_(m/s))²' "
    "'(W_J)=(F_N)*(x_m)' "
    "'(W_J)=(Kf_J)-(Ki_J)' "
    "'(P_W)=(F_N)*(v_(m/s))' "
    "'(Pavg_W)=(W_J)/(t_s)' "
    "'(vf_(m/s))=(vi_(m/s))+(a_(m/s²))*(t_s)' "
    "}",
// Problems of radians units in eqns (2), (3) & (4) and remove radians from eqns (10), (11) & (12)
// And in eqns (10), (11) & (12 change units of N from HZ to rpm)
    "Angular Mechanics",  "{ "
    "'(τ_(N*m))=(I_(kg*m²))*(α_(r/s²))/(1_r)' "
    "'(Ki_J)=1/2*(I_(kg*m²))*((ωi_(r/s))²)/(1_r)²' "
    "'(Kf_J)=1/2*(I_(kg*m²))*((ωf_(r/s))²)/(1_r)²' "
    "'(W_J)=(τ_(N*m))*(θ_r)/(1_r)' "
    "'(W_J)=(Kf_J)-(KI_J)' "
    "'(P_W)=(τ_(N*m))*(ω_(r/s))/(1_r)' "
    "'(Pavg_W)=(W_J)/(t_s)' "
    "'(ωf_(r/s))=(ωi_(r/s))+(α_(r/s²))*(t_s)' "
    "'(at_(m/s²))=(α_(r/s²))/(1_r)*(r_m)' "
    "'(ω_(r/s))=2*(Ⓒπ)*(N_rpm)' "
    "'(ωi_(r/s))=2*(Ⓒπ)*(Ni_rpm)' "
    "'(ωf_(r/s))=2*(Ⓒπ)*(Nf_rpm)' "
    "}",

    "Centripetal Force",  "{ "
    "'(F_N)=(m_kg)*((ω_(r/s))/(1_r))²*(r_m)' "
    "'(ω_(r/s))=(v_(m/s))*(1_r)/(r_m)' "
    "'(ar_(m/s²))=(v_(m/s))²/(r_m)' "
    "'(ω_(r/s))=2*(Ⓒπ_r)*(N_Hz)' "
    "}",

    "Hooke’s Law",  "{ "
    "'(F_N)=-(k_(N/m))*(x_m)' "
    "'(W_J)=-1/2*(k_(N/m))*(x_m)²' "
    "}",

    "1D Elastic Collisions",  "{ "
    "'(v1f_(m/s))=(((m1_kg)-(m2_kg))/((m1_kg)+(m2_kg)))*(v1i_(m/s))' "
    "'(v2f_(m/s))=((2*(m1_kg))/((m1_kg)+(m2_kg)))*(v1i_(m/s))' "
    "}",
    // The following sub-section was missing from v8.2
    "Drag Force",  "{ "
    "'(F_N)=Cd*((ρ_kg/m^3)*(v_m/s)²/2)*(A_cm²)' "
    "}",
    // Formulas 3 & 4 corrected: (m1_kg)*(m2_kg) in the numerator instead of (m_kg) alone in the gravitational potential
    "Gravitation Law",  "{ "
    "'(F_N)=ⒸG*((m1_kg)*(m2_kg))/(r_m)²' "
    "'(W_J)=(UGf_J)-(UGi_J)' "
    "'(UGf_J)=-ⒸG*((m1_kg)*(m2_kg))/(rf_m)' "
    "'(UGi_J)=-ⒸG*((m1_kg)*(m2_kg))/(ri_m)' "
    "}",

    "Relativity Mass Energy",  "{ "
    "'(E_J)=(m_kg)*Ⓒc²' "
    "}",


    // ------------------------------------------------------------------------
    "Gases", nullptr,
    // ------------------------------------------------------------------------
    //t#*: 38 vars 21 eqns 8 sims 8 secs
    // Change all occurrences of gmol by mol
    // In eq (1) units of T should be K instead of °C
    "Ideal Gas",  "{ "
    "'(P_atm)*(V_l)=(n_mol)*ⒸR*UBASE(T_K)' "
    "'(m_kg)=(n_mol)*(MW_(g/mol))' "
    "}",

    "Ideal Gas Law Change",  "{ "
    "'((Pf_Pa)*(Vf_l))/UBASE(Tf_K)=((Pin_Pa)*(Vi_l))/UBASE(Ti_K)' "
    "}",
    // Change all occurrences of gmol by mol
    "Isothermal Expansion",  "{ "
    "'(W_J)=(n_mol)*ⒸR*(T_°C)*LN((Vf_l)/(Vi_l))' "
    "'(m_kg)=(n_mol)*(MW_(g/mol))' "
    "}",

    "Polytropic Processes",  "{ "
    "'(Pf_atm)/(Pin_atm)=((Vf_(ft^3))/(Vi_(ft^3)))^(-n)' "
    "'(Tf_°C)/(Ti_°C)=((Pf_atm)/(Pin_atm))^((n-1)/n)' "
    "}",

    "Isentropic Flow",  "{ "
    "'UBASE(T_K)/UBASE(T0_K)=2/(2+(k-1)*M²)' "
    "'(P_kPa)/(P0_kPa)=((T_°C)/(T0_°C))^(k/(k-1))' "
    "'(ρ_(kg/m^3))/(ρ0_(kg/m^3))=(UBASE(T_K)/UBASE(T0_K))^(1/(k-1))' "
    "'(A_(cm²))/(At_(cm²))=(1/M)*(2/(k+1)*(1+(k-1)/2*M²))^((k+1)/(2*(k-1)))' "
    "}",
    // Change all occurrences of gmol by mol : Change °C for K in eqn 1
    "Real Gas Law",  "{ "
    "'(P_atm)*(V_l)=(n_mol)*Z*ⒸR*UBASE(T_K)' "
    "'(m_kg)=(n_mol)*(MW_(g/mol))' "
    //"'Tr=UBASE(T_K)/UBASE(Tc_K)' " These 3 eqns will be substitute in a closed form for Z
    //"'Pr=(P_Pa)/(Pc_Pa)' "
    //"'ρr=0.27*(Pr/(Z*Tr))' "
    //"'Z=1+(0.31506237-1.04670990/Tr-0.57832729/Tr^3)*ρr+(0.53530771-0.61232032/Tr)*ρr²+0.61232032*0.10488813*ρr^5/Tr+0.68157001*ρr²/Tr^3*(1+0.68446549*ρr²)*exp(-0.68446549*ρr²)' "
    // change Ti for T and Pin for P in the following
      "'Z=1+(0.31506237-1.04670990/(UBASE(T_K)/UBASE(Tc_K))-0.57832729/(UBASE(T_K)/UBASE(Tc_K))^3)*(0.27*(((P_Pa)/(Pc_Pa))/(Z*(UBASE(T_K)/UBASE(Tc_K)))))+(0.53530771-0.61232032/(UBASE(T_K)/UBASE(Tc_K)))*(0.27*(((P_Pa)/(Pc_Pa))/(Z*(UBASE(T_K)/UBASE(Tc_K)))))²+0.61232032*0.10488813*(0.27*(((P_Pa)/(Pc_Pa))/(Z*(UBASE(T_K)/UBASE(Tc_K)))))^5/(UBASE(T_K)/UBASE(Tc_K))+0.68157001*(0.27*(((P_Pa)/(Pc_Pa))/(Z*(UBASE(T_K)/UBASE(Tc_K)))))²/(UBASE(T_K)/UBASE(Tc_K))^3*(1+0.68446549*(0.27*(((P_Pa)/(Pc_Pa))/(Z*(UBASE(T_K)/UBASE(Tc_K)))))²)*exp(-0.68446549*(0.27*(((P_Pa)/(Pc_Pa))/(Z*(UBASE(T_K)/UBASE(Tc_K)))))²)' "
    "}",
    // Change all °C for K in eqn 1
    "Real Gas State Change",  "{ "
    "'((Pf_atm)*(Vf_l))/(Zf*UBASE(Tf_K))=((Pin_atm)*(Vi_l))/(Zi*UBASE(Ti_K))' "
    //"'Tri=UBASE(Ti_K)/UBASE(Tc_K)' " These 3 eqns will be substitute in a closed form for Zi
    //"'Pri=(Pin_Pa)/(Pc_Pa)' "
    //"'ρri=0.27*(Pri/(Zi*Tri))' "
    //"'Zi=1+(0.31506237-1.04670990/Tri-0.57832729/Tri^3)*ρri+(0.53530771-0.61232032/Tri)*ρri²+0.61232032*0.10488813*ρri^5/Tri+0.68157001*ρri²/Tri^3*(1+0.68446549*ρri²)*exp(-0.68446549*ρri²)' "
    "'Zi=1+(0.31506237-1.04670990/(UBASE(Ti_K)/UBASE(Tc_K))-0.57832729/(UBASE(Ti_K)/UBASE(Tc_K))^3)*(0.27*(((Pin_Pa)/(Pc_Pa))/(Zi*(UBASE(Ti_K)/UBASE(Tc_K)))))+(0.53530771-0.61232032/(UBASE(Ti_K)/UBASE(Tc_K)))*(0.27*(((Pin_Pa)/(Pc_Pa))/(Zi*(UBASE(Ti_K)/UBASE(Tc_K)))))²+0.61232032*0.10488813*(0.27*(((Pin_Pa)/(Pc_Pa))/(Zi*(UBASE(Ti_K)/UBASE(Tc_K)))))^5/(UBASE(Ti_K)/UBASE(Tc_K))+0.68157001*(0.27*(((Pin_Pa)/(Pc_Pa))/(Zi*(UBASE(Ti_K)/UBASE(Tc_K)))))²/(UBASE(Ti_K)/UBASE(Tc_K))^3*(1+0.68446549*(0.27*(((Pin_Pa)/(Pc_Pa))/(Zi*(UBASE(Ti_K)/UBASE(Tc_K)))))²)*exp(-0.68446549*(0.27*(((Pin_Pa)/(Pc_Pa))/(Zi*(UBASE(Ti_K)/UBASE(Tc_K)))))²)' "
    //"'Trf=UBASE(Tf_K)/UBASE(Tc_K)' " These 3 eqns will be substitute in a closed form for Zf
    //"'Prf=(Pf_Pa)/(Pc_Pa)' "
    //"'ρrf= 0.27*(Prf/(Zf*Trf))' "
    //"'Zf=1+(0.31506237-1.04670990/Trf-0.57832729/Trf^3)*ρrf+(0.53530771-0.61232032/Trf)*ρrf²+0.61232032*0.10488813*ρrf^5/Trf+0.68157001*ρrf²/Trf^3*(1+0.68446549*ρrf²)*exp(-0.68446549*ρrf²)' "
    "'Zf=1+(0.31506237-1.04670990/(UBASE(Tf_K)/UBASE(Tc_K))-0.57832729/(UBASE(Tf_K)/UBASE(Tc_K))^3)*(0.27*(((Pf_Pa)/(Pc_Pa))/(Zf*(UBASE(Tf_K)/UBASE(Tc_K)))))+(0.53530771-0.61232032/(UBASE(Tf_K)/UBASE(Tc_K)))*(0.27*(((Pf_Pa)/(Pc_Pa))/(Zf*(UBASE(Tf_K)/UBASE(Tc_K)))))²+0.61232032*0.10488813*(0.27*(((Pf_Pa)/(Pc_Pa))/(Zf*(UBASE(Tf_K)/UBASE(Tc_K)))))^5/(UBASE(Tf_K)/UBASE(Tc_K))+0.68157001*(0.27*(((Pf_Pa)/(Pc_Pa))/(Zf*(UBASE(Tf_K)/UBASE(Tc_K)))))²/(UBASE(Tf_K)/UBASE(Tc_K))^3*(1+0.68446549*(0.27*(((Pf_Pa)/(Pc_Pa))/(Zf*(UBASE(Tf_K)/UBASE(Tc_K)))))²)*exp(-0.68446549*(0.27*(((Pf_Pa)/(Pc_Pa))/(Zf*(UBASE(Tf_K)/UBASE(Tc_K)))))²)' "
    "}",
    // Change all occurrences of gmol by mol
    "Kinetic Theory",  "{ "
    "'(P_kPa)=((n_mol)*(MW_(g/mol))*(vrms_(m/s))²)/(3*(V_l))' "
    "'(vrms_(m/s))=√((3*ⒸR*(T_°C))/(MW_(g/mol)))' "
    "'(λ_nm)=1/(√(2)*Ⓒπ*((n_mol)*ⒸNA)/(V_l)*(d_nm)²)' "
    "'(m_kg)=(n_mol)*(MW_(g/mol))' "
    "}",

    // ------------------------------------------------------------------------
    "Heat Transfer", nullptr,
    // ------------------------------------------------------------------------
    //T#*: 31 vars 17 eqns 6 sims 6 secs
    "Heat Capacity",  "{ "
    "'(Q_kJ)=(m_kg)*(c_(kJ/(kg*K)))*(UBASE(Tf_°C)-UBASE(Ti_°C))' "
    "'(ΔT_°C)=(Tf_°C)-(Ti_°C)' "
    "}",

    "Thermal Expansion",  "{ "
    "'(δ_cm)=(α_(1/K))*(L_m)*(UBASE(Tf_°C)-UBASE(Ti_°C))' "
    "'(ΔT_°C)=(Tf_°C)-(Ti_°C)' "
    "}",

    "Conduction",  "{ "
    "'(qr_W)=((k_(W/(m*K)))*(A_(m²))/(L_m))*(UBASE(Th_°C)-UBASE(Tc_°C))' "
    "'(ΔT_°C)=(Th_°C)-(Tc_°C)' "
    "}",

    "Convection",  "{ "
    "'(qr_W)=(h_(W/(m²*K)))*(A_(m²))*(UBASE(Th_°C)-UBASE(Tc_°C))' "
    "'(ΔT_°C)=(Th_°C)-(Tc_°C)' "
    "}",

    "Conduction & Convection",  "{ "
    "'(qr_W)=(A_(m²))*(UBASE(Th_°C)-UBASE(Tc_°C))/(1/(h1_(W/(m²*K)))+(L1_cm)/(k1_(W/(m*K)))+(L2_cm)/(k2_(W/(m*K)))+(L3_cm)/(k3_(W/(m*K)))+1/(h3_(W/(m²*K))))' "
    "'(qr_W)=(A_(m²))*((Th_°C)-(Tc_°C))/(1/(h1_(W/(m²*K)))+(L1_cm)/(k1_(W/(m*K)))+(L2_cm)/(k2_(W/(m*K)))+(L3_cm)/(k3_(W/(m*K)))+1/(h3_(W/(m²*K))))' "
    "'(U_(W/(m²*K)))=(qr_W)/((A_(m²))*(UBASE(Th_°C)-UBASE(Tc_°C)))' "
    "'(ΔT_°C)=(Th_°C)-(Tc_°C)' "
    "}",
//
    // WARNING The db48x needs the Black-Body Integral function F0λ(T_K,λ_nm)
    // defined in the HP50G (SP50G_AUR 3-82, 5-31)
    // In eqn 1, change °C for K
    // In eqn 2, change the calls for F0λ to explicit integral where the integration limits are from x1 to x2 with xi,j=Ⓒh*Ⓒc/((λi,j_nm)*Ⓒk*UBASE(T_K))
    "Black Body Radiation",  "{ "
    "'(eb_(W/m²))=Ⓒσ*UBASE(T_K)^4' "
    //"'f=F0λ((λ2_nm);(T_°C))-F0λ((λ1_nm);(T_°C))' "
    "'f=15/Ⓒπ^4*∫(UBASE(Ⓒh*Ⓒc/((λ1_nm)*Ⓒk*UBASE(T_K)));UBASE(Ⓒh*Ⓒc/((λ2_nm)*Ⓒk*(T_K)));X^3/expm1(X);X)' "
    "'(eb12_(W/m²))=f*(eb_(W/m²))' "
    "'(λmax_nm)*UBASE(Tmax_°C)=Ⓒc3' "
    "'(q_W)=(eb_(W/m²))*(A_(cm²))' "
    "}",

    // ------------------------------------------------------------------------
    "Magnetism", nullptr,
    // ------------------------------------------------------------------------
    //T#*: 28 vars 14 eqns 13 sims 10 secs
    // WARNING both HP50G & HP50G_AUR.pdf used a variables rw absent from all
    // equations
    "Straight Wire Infinite",  "{ "
    "'(B_T)=Ⓒμ₀*IFTE((r_m)≤(rw_m);μr*(r_m)*(I_A)/(2*Ⓒπ*(rw_cm)²);(I_A)/(2*Ⓒπ*(r_cm)))' "
    "}",
    // Correction factor 1/4 replace factor 1/2
    "Straight Wire Finite",  "{ "
    "'(B_T)=Ⓒμ₀*IFTE((r_m)≤(rw_m);μr*(r_m)*(I_A)/(4*Ⓒπ*(rw_cm)²);(I_A)/(4*Ⓒπ*(r_cm)))*(COS(θ₁_r)-COS(θ₂_r))' "
    "}",

    "Force Between Wires",  "{ "
    "'(Fba_N)=(Ⓒμ₀*μr*(Ib_A)*(Ia_A)*(L_cm))/(2*Ⓒπ*(d_m))' "
    "}",

    "B Field In Infinite Solenoid",  "{ "
    "'(B_T)=Ⓒμ₀*μr*(I_A)*nl' "
    "}",

    "B Field In Finite Solenoid",  "{ "
    "'(B_T)=(1/2)*Ⓒμ₀*μr*(I_A)*nl*(COS(α2_°)-COS(α1_°))' "
    "}",

    "B Field In Toroid",  "{ "
    "'(B_T)=(Ⓒμ₀*μr*(I_A)*N)/(2*Ⓒπ)*(2/((ro_cm)+(ri_cm)))' "
    "}",

    "Hall Effect",  "{ "
    // Correction (24-10-05): (L_m) needs to be in the denominator and not in the numerator
    "'(VH_V)=((I_A)*(B_T))/((n_(1/m^3))*ABS(q_C)*(L_m))' "
    "}",

    "Cyclotron Motion",  "{ "
    "'(Rc_m)=((m_kg)*(v_(m/s)))/(ABS(q_C)*(B_T))' "
    "'(fc_Hz)=(ABS(q_C)*(B_T))/(2*Ⓒπ*(m_kg))' "
    "'(T_s)=1/(fc_Hz)' "
    "}",

    "Helicoidal Motion",  "{ "
    "'(Rc_m)=((m_kg)*(v_(m/s))*SIN(θ_°))/(ABS(q_C)*(B_T))' "
    "'(T_s)=(2*Ⓒπ*(Rc_m))/((v_(m/s))*ABS(SIN(θ_°)))' "
    "'(Dpitch_m)=(v_(m/s))*COS(θ_°)*(T_s)' "
    "}",

    "Volumic Density Magnetic Energy",  "{ "
    "'(uB_(J/m^3))=(1/(2*Ⓒμ₀*μr))*(B_T)²' "
    "}",

    // ------------------------------------------------------------------------
    "Motion", nullptr,
    // ------------------------------------------------------------------------
    //T#: 38 vars 34 eqns 10 sims 7 secs
    "Linear Motion",  "{ "
    "'(x_m)=(x0_m)+(v0_(m/s))*(t_s)+1/2*(a_(m/s²))*(t_s)²' "
    "'(x_m)=(x0_m)+(v_(m/s))*(t_s)-1/2*(a_(m/s²))*(t_s)²' "
    "'(x_m)=(x0_m)+1/2*((v0_(m/s))+v_(m/s))*(t_s)' "
    "'(v_(m/s))=(v0_(m/s))+(a_(m/s²))*(t_s)' "
    "}",

//Ref.: https://fr.wikipedia.org/wiki/Pesanteur#cite_ref-10:~:text=sur%20les%20plantes.-,Variation%20en%20fonction%20du%20lieu,-%5Bmodifier%20%7C
// Reference: Commissions romandes de mathématique, de physique et de chimie, Formulaires et tables : Mathématiques, Physique, Chimie, Tricorne, 2000, 278
    // Replacing φ by φ_° in eqn (6) AND rearranging units in eqn (6)
    "Object In Free Fall",  "{ "
    "'(y_m)=(y0_m)+(v0_(m/s))*(t_s)-1/2*(gloc_(m/s²))*(t_s)²' "
    "'(y_m)=(y0_m)+(v_(m/s))*(t_s)+1/2*(gloc_(m/s²))*(t_s)²' "
    "'(v_(m/s))=(v0_(m/s))-(gloc_(m/s²))*(t_s)' "
    "'(v_(m/s))²=(v0_(m/s))²-2*(gloc_(m/s²))*((y_m)-(y0_m))' "
    "'gloc_(m/s²)=ⒸG*(Mp_kg)/(r_m)²' "
    //"'gearth_(m/s²)=9.780327*(1+5.3024E-3*(SIN(φ_°))²-5.8E-6*(SIN(φ_°))²-3.086E-7*(h_m))' "
    "'gearth_(m/s²)=(9.780327_(m/s²))*(1+5.3024E-3*(SIN(φ_°))²-5.8E-6*(SIN(φ_°))²-3.086E-7*(h_m)/(1_m))' "
    "}",

    "Projectile Motion",  "{ "
    "'(x_m)=(x0_m)+(v0_(m/s))*COS(θ0_°)*(t_s)' "
    "'(y_m)=(y0_m)+(v0_(m/s))*SIN(θ0_°)*(t_s)-1/2*Ⓒg*(t_s)²' "
    "'(vcx_(m/s))=(v0_(m/s))*COS(θ0_°)' "
    "'(vcy_(m/s))=(v0_(m/s))*SIN(θ0_°)-Ⓒg*(t_s)' "
    "'(R_m)=((v0_(m/s))²)/Ⓒg*SIN(2*(θ0_°))' "
    "'(hmax_m)=((v0_(m/s))²)/(2*Ⓒg)*(SIN(θ0_r))²' "
    "'(tf_s)=(2*(v0_(m/s)))/Ⓒg*SIN(θ0_r)' "
    "}",

    "Angular Motion",  "{ "
// Due to "Inconsistent units" I had to rewrite all angular units of ω & α
//    "'(θ_°)=(θ0_°)+(ω₀_rpm)*(t_s)+1/2*(α_(rpm²))*(t_s)²' "
//    "'(θ_°)=(θ0_°)+(ω_rpm)*(t_s)-1/2*(α_(rpm²))*(t_s)²' "
//    "'(θ_°)=(θ0_°)+1/2*((ω₀_rpm)+(ω_rpm))*(t_s)' "
//    "'(ω_rpm)=(ω₀_rpm)+(α_(rpm²))/(1_turn)*(t_s)' "
    "'(θ_°)=(θ0_°)+(ω₀_r/min)*(t_s)+1/2*(α_r/min²)*(t_s)²' "
    "'(θ_°)=(θ0_°)+(ω_r/min)*(t_s)-1/2*(α_r/min²)*(t_s)²' "
    "'(θ_°)=(θ0_°)+1/2*((ω₀_r/min)+(ω_r/min))*(t_s)' "
    "'(ω_r/min)=(ω₀_r/min)+(α_r/min²)*(t_s)' "

    "}",
    // I rewrote the angular units in eqns (1) & (3)
    "Uniform Circular Motion",  "{ "
    //"'(ω_rpm)=(v_(m/s))*(1_r)/(rc_cm)' "
    "'(ω_r/min)=(v_(m/s))*(1_r)/(rc_cm)' "
    "'(ar_(m/s²))=(v_(m/s))²/(rc_cm)' "
    //"'(ω_rpm)=2*(Ⓒπ_r)*(N_rpm)' "
    "'(ω_r/min)=2*(Ⓒπ_r/turn)*(N_rpm)' "
    "}",
// 2 new eqns added (3) & (4),
    "Terminal Velocity",  "{ "
    "'(vt_(m/s))=√((2*(m_kg)*Ⓒg)/(Cd*(ρ_(kg/m^3))*(Ah_cm²)))' "
    "'v_(m/s)=(vt_(m/s))*TANH((t_s)*Ⓒg/ABS(vt_(m/s)))' "
    "'tfr_s=ATANH(fr)/(Ⓒg/ABS(vt_(m/s)))' "
    "'xfr_ft=(vt_(m/s))*∫(0_s;tfr_s;TANH(t*Ⓒg/ABS(vt_(m/s)));t)' "
    "}",

// New section added with new eqns (1), (3) & (4),
//W=Fb+D <=> Vol*(ρ-ρf)*g=1/2*Cd*Ah*ρf*vt²  => vt=IFTE('ρ<ρf';-1;1)*√(2*Vol/Ah*ABS(ρ/ρf-1)*g/Cd)
    "Buoyancy & Terminal Velocity",  "{ "
    "'(vt_(m/s))=IFTE((ρ_(kg/m^3))<(ρf_(kg/m^3));-1;1)*√(2*(Vol_m^3)/(Ah_m²)*ABS((ρ_(kg/m^3))/(ρf_(kg/m^3))-1)*Ⓒg/Cd)' "
    "'v_(m/s)=(vt_(m/s))*TANH((t_s)*Ⓒg/ABS(vt_(m/s)))' "
    "'tfr_s=ATANH(fr)/(Ⓒg/ABS(vt_(m/s)))' "
    "'xfr_m=(vt_(m/s))*∫(0_s;tfr_s;TANH(t*Ⓒg/ABS(vt_(m/s)));t)' "
    "}",

    "Escape & Orbital Velocity",  "{ "
    "'(ve_(m/s))=√((2*ⒸG*(Mp_kg))/(R_m))' "
    "'(vo_(m/s))=√((ⒸG*(Mp_kg))/(R_m))' "
    "}",


    // ------------------------------------------------------------------------
    "Optics", nullptr,
    // ------------------------------------------------------------------------
    //T#*: 40 vars 38 eqns 11 sims 11 secs

    "Refraction Law",  "{ "
    "'n1*SIN(θ₁_°)=n2*SIN(θ₂_°)' "
    "'n1=Ⓒc/(v1_(m/s))' "
    "'n2=Ⓒc/(v2_(m/s))' "
    "}",

    "Critical Angle",  "{ "
    "'SIN(θc_°)=n1/n2' "
    "'n1=Ⓒc/(v1_(m/s))' "
    "'n2=Ⓒc/(v2_(m/s))' "
    "}",

//Ref.: https://mppolytechnic.ac.in/mp-staff/notes_upload_photo/AS273fiberoptics.pdf
    "Fiber Optic",  "{ "
//    "'SIN(θc_°)=n2/n1' "
	"'nf0=Ⓒc/(vf0_(m/s))' "
	"'nf1=Ⓒc/(vf1_(m/s))' "
	"'nf2=Ⓒc/(vf2_(m/s))' "
	"'SIN(θ0_°)=(√(nf1²-nf2²))/nf0' "
	"'NA=(√(nf1²-nf2²))/nf0'"
    "}",

    "Brewster’s Law",  "{ "
       "'TAN(θB_°)=n2/n1' "
       "'(θB_°)+(θ₂_°)=90_°' "
       "'n1=Ⓒc/(v1_(m/s))' "
       "'n2=Ⓒc/(v2_(m/s))' "
    "}",
// Third equn missing for magnification
    "Spherical Reflection",  "{ "
    "'1/(u_cm)+1/(v_cm)=1/(f_cm)' "
    "'(f_cm)=(r_cm)/2' "
    "'m=-(v_cm)/(u_cm)' "
    "}",

    "Spherical Refraction",  "{ "
    "'n1/(u_cm)+n2/(v_cm)=(n2-n1)/(r_cm)' "
    "'n1=Ⓒc/(v1_(m/s))' "
    "'n2=Ⓒc/(v2_(m/s))' "
    "}",

    "Thin Lens",  "{ "
    "'1/(u_cm)+1/(v_cm)=1/(f_cm)' "
    "'1/(f_cm)=(n-1)*(1/(r1_cm)-1/(r2_cm))' "
    "'m=-(v_cm)/(u_cm)' "
    "'n=Ⓒc/(vn_(m/s))' "
    "}",

    "Rayleigh’s Criterion",  "{ "
    "'SIN(θr_°)=UBASE(1.21966989*(λ_nm)/(d_m))' "
    "'TAN(θr_°)=UBASE((y_m)/(L_m))' "
    "}",
// Error in second eqn last "+" to be replaced by "*"
    "Malus Law",  "{ "
    "'(I_(W/m²))/(I₀_(W/m²))=(COS(θ_°))²' "
    //"'(Ix_(W/m²))/I₀x_(W/m²)=((fx_Hz)/(fx₀_Hz))*(1+Ⓒλc/Ⓒc*((fx₀_Hz)-(fx_Hz)))+(COS(θ_°))²' "
    "'(Ix_(W/m²))/I₀x_(W/m²)=((fx_Hz)/(fx₀_Hz))*(1+Ⓒλc/Ⓒc*((fx₀_Hz)-(fx_Hz)))*(COS(θ_°))²' "
    "'(I₀_(W/m²))=(1/(2*Ⓒμ₀*Ⓒc))*(E₀_(V/m))²' "
    "}",

    "2 Slits Young Interference",  "{ "
    "'(I_(W/m²))/(Imax_(W/m²))=4*(COS(Δφ_°)/2)²' "
    "'(Δφ_r)=(2*(Ⓒπ_r)*(d_μm)*SIN(θ_°))/(λ_nm)' "
    "'TAN(θ_°)=(y_m)/(L_m)' "
    "'(Δyint_m)=(λ_nm)*(L_m)/(d_μm)' "
    "}",
// Impose explicit radians units to Δα_° => Δα_r & Remove radians with *(1_r²)
    "One Slit Diffraction",  "{ "
    //"'(I_(W/m²))/(Imax_(W/m²))=(IFTE(Δα_°;SIN(Δα/2)/(Δα/2);1))²' "
    "'(I_(W/m²))/(Imax_(W/m²))=(1_r²)*(IFTE(Δα_r;SIN((Δα_r)/2)/((Δα_r)/2);1))²' "
    "'(Δα_r)=(2*(Ⓒπ_r)*(a_μm)*SIN(θ_°))/(λ_nm)' "
    "'TAN(θ_°)=(y_m)/(L_m)' "
    "'(Δydiff_m)=2*(λ_nm)*(L_m)/(a_μm)' "
    "}",

    // ------------------------------------------------------------------------
    "Oscillations", nullptr,
    // ------------------------------------------------------------------------
    //T#*: 25 vars 37 equs 7 sims 7 secs
    "Mass‐Spring System",  "{ "
    "'(ω_(r/s))=(1_r)*√((k_(N/m))/(m_kg))' "
    "'(T_s)=2*(Ⓒπ_r)/(ω_(r/s))' "
    "'(ω_(r/s))=2*(Ⓒπ_r)*(f_Hz)' "
    "}",
// Add radians units explicitely to θmax => (θmax_°)
    "Simple Pendulum",  "{ "
    "'(ω_(r/s))=(1_r)*√(Ⓒg/(L_cm))' "
    "'(Treal_s)=2*Ⓒπ*√((L_cm)/Ⓒg)*(Σ(x;0;5;((2·x)!÷((2↑x)·x!)²)²·sin((θmax_°)÷2)↑(2·x)))' "
    "'(T_s)=2*(Ⓒπ_r)/(ω_(r/s))' "
    "'(ω_(r/s))=2*(Ⓒπ_r)*(f_Hz)' "
    "}",

    "Conical Pendulum",  "{ "
    "'(ω_(r/s))=(1_r)*√(Ⓒg/(h_cm))' "
    "'(h_m)=(L_m)*COS(θ_°)' "
    "'(T_s)=2*(Ⓒπ_r)/(ω_(r/s))' "
    "'(ω_(r/s))=2*(Ⓒπ_r)*(f_Hz)' "
    "}",

    "Torsional Pendulum",  "{ "
    "'(ω_(r/s))=(1_r)*√(((G_kPa)*(J_(cm^4)))/((L_cm)*(I_(kg*m²))))' "
    "'(T_s)=2*(Ⓒπ_r)/(ω_(r/s))' "
    "'(ω_(r/s))=2*(Ⓒπ_r)*(f_Hz)' "
    "}",
    // Modif of radian in eqns 2, 3, 4 & 5
    "Simple Harmonic",  "{ "
    "'(x_cm)=(xm_cm)*COS((ω₀_(r/s))*(t_s)+(φ_°))' "
    "'(v_(m/s))=-(ω₀_(r/s))/(1_r)*(xm_m)*SIN((ω₀_(r/s))*(t_s)+(φ_°))' "
    "'(a_(m/s²))=-(ω₀_(r/s))²/(1_r)²*(xm_m)*COS((ω₀_(r/s))*(t_s)+(φ_°))' "
    "'(ω₀_(r/s))²=(1_r)²*((k_(N/m))/(m_kg))' "
    "'(E_J)=(1/2)*(m_kg)*((ω₀_(r/s))/(1_r)*(xm_m))²' "
    "}",
    // Modif of radian in eqns (3) & (6)
    // Add radians to eqn (2); Eliminate radians in eqn (1) & 2 times in eqn (5) & in eqn (6)
    // Ref.: https://scholar.harvard.edu/files/david-morin/files/waves_oscillations.pdf
    "Underdamped Oscillations",  "{ "
    "'(x_m)=(xm_m)*EXP(-(γ_(r/s))*(t_s)/2/(1_r))*COS((ωu_(r/s))*(t_s)+(φ_°))' "
    "'(γ_(r/s))=(1_r)*(b_(kg/s))/(m_kg)' "
    "'(ω₀_(r/s))²=(1_r)²*((k_(N/m))/(m_kg))' "
    "'(ωu_(r/s))²=(ω₀_(r/s))²*(1-((γ_(r/s))/(2*(ω₀_(r/s))))²)' "
    "'(v_(m/s))=(xm_m)/(1_r)*EXP(-(γ_(r/s))*(t_s)/2/(1_r))*(-((γ_(r/s))/2)*COS((ωu_(r/s))*(t_s)+(φ_°))-(ωu_(r/s))*SIN((ωu_(r/s))*(t_s)+(φ_°)))' "
    "'(a_(m²/s))=-((ω₀_(r/s))²/(1_r)²*(x_m)+(γ_(r/s))*(v_m/s)/(1_r))' "
    "'(E_J)=(1/2)*(k_(N/m))*(x_m)²+(1/2)*(m_kg)*(v_(m/s))²' "
    "'Q=(ω₀_(r/s))/(γ_(r/s))' "
    "}",
    // Ref.: https://scholar.harvard.edu/files/david-morin/files/waves_oscillations.pdf
    "Driven Damped Oscillations",  "{ "
    "'(x_m)=(xp_m)*COS((ω_(r/s))*(t_s)+(φ_°))+(xh_m)*EXP(-(γ_(r/s))/(1_r)*(t_s)/2)*COS((ωu_(r/s))*(t_s)+(θ_°))' "
    "'(γ_(r/s))=(1_r)*(b_(kg/s))/(m_kg)' "
    "'(ω₀_(r/s))²=(1_r)²*((k_(N/m))/(m_kg))' "
    "'(ωu_(r/s))²=(ω₀_(r/s))²*(1-((γ_(r/s))/(2*(ω₀_(r/s))))²)' "
    "'(xp_m)²=((1_r)²*((Fd_N)/(m_kg)))²/(((ω₀_(r/s))²-(ω_(r/s))²)²+((γ_(r/s))*(ω_(r/s)))²)' "
    "'TAN(φ_°)=-((γ_(r/s))*(ω_(r/s)))/((ω₀_(r/s))²-(ω_(r/s))²)' "
    // The next 7th eqn doesn't fit on the screen, but it goes on the stack with Eq
    "'(v_(m/s))=-(xp_m)*(ω_(r/s))/(1_r)*SIN((ω_(r/s))*(t_s)+(φ_°))+(xh_m)*EXP(-(γ_(r/s))/(1_r)*(t_s)/2)*(-((γ_(r/s))/(1_r)/2)*COS((ωu_(r/s))*(t_s)+(θ_°))-(ωu_(r/s))/(1_r)*SIN((ωu_(r/s))*(t_s)+(θ_°)))' "
    "'(a_(m²/s))=-(((ω₀_(r/s))/(1_r))²*(x_m)+(γ_(r/s))/(1_r)*(v_m/s))+((Fd_N)/(m_kg))*COS((ω_(r/s))*(t_s))' "
    "'(E_J)=(1/2)*(k_(N/m))*(x_m)²+(1/2)*(m_kg)*(v_(m/s))²' "
    "'Q=(ω₀_(r/s))/(γ_(r/s))' "
    "}",

    // ------------------------------------------------------------------------
    "Plane Geometry", nullptr,
    // ------------------------------------------------------------------------
    //T#*: 21 vars 31 eqns 6 sims 6 secs
    "Circle",  "{ "
    "'(A_(cm²))=Ⓒπ*(r_cm)²' "
    "'(C_cm)=2*Ⓒπ*(r_cm)' "
    "'(I_(cm^4))=1/4*Ⓒπ*(r_cm)^4' "
    "'(J_(cm^4))=1/2*Ⓒπ*(r_cm)^4' "
    "'(Id_(cm^4))=(I_(cm^4))+(A_(cm²))*(d_cm)²' "
    "}",

    "Ellipse",  "{ "
    "'(A_(cm²))=Ⓒπ*(b_cm)*(h_cm)' "
    "'(C_cm)²=(2*Ⓒπ)²*(((b_cm)²+(h_cm)²)/2)' "
    "'(I_(cm^4))=1/4*Ⓒπ*(b_cm)*(h_cm)^3' "
    "'(J_(cm^4))=1/4*Ⓒπ*(b_cm)*(h_cm)*((b_cm)²+(h_cm)²)' "
    "'(Id_(cm^4))=(I_(cm^4))+(A_(cm²))*(d_cm)²' "
    "}",

    "Rectangle",  "{ "
    "'(A_(cm²))=(b_cm)*(h_cm)' "
    "'(P_cm)=2*((b_cm)+(h_cm))' "
    "'(I_(m^4))=1/12*(b_cm)*(h_cm)^3' "
    "'(J_(cm^4))=1/12*(b_cm)*(h_cm)*((b_cm)²+(h_cm)²)' "
    "'(Id_(cm^4))=(I_(cm^4))+(A_(cm²))*(d_cm)²' "
    "}",

    "Regular Polygon",  "{ "
    "'(A_(cm²))=(1/4*n*(L_yd)²)/TAN((180_°)/n)' "
    "'(P_cm)=n*(L_cm)' "
    "'(rs_cm)=((L_cm)/2)/TAN((180_°)/n)' "
    "'(rv_cm)=((L_cm)/2)/SIN((180_°)/n)' "
    "'(θ_°)=(n-2)/n*(180_°)' "
    "'(β_°)=(360_°)/n' "
    "}",

    "Circular Ring",  "{ "
    "'(A_(cm²))=Ⓒπ*((ro_cm)²-(ri_cm)²)' "
    "'(I_(cm^4))=Ⓒπ/4*((ro_cm)^4-(ri_cm)^4)' "
    "'(J_(cm^4))=Ⓒπ/2*((ro_cm)^4-(ri_cm)^4)' "
    "'(Id_(cm^4))=(I_(m^4))+(A_(m²))*(d_cm)²' "
    "}",
// Error correction: change I_(cm^4) for Ix_(cm^4) in eqn (6)
    "Triangle",  "{ "
    "'(A_(in²))=(b_cm)*(h_cm)/2' "
    "'(P_cm)=(b_cm)+√((v_cm)²+(h_cm)²)+√(((b_cm)-(v_cm))²+(h_cm)²)' "
    "'(Ix_(cm^4))=1/36*(b_cm)*(h_cm)^3' "
    "'(Iy_(cm^4))=1/36*(b_cm)*(h_cm)*((b_cm)²+(v_cm)²-(b_cm)*(v_cm))' "
    "'(J_(cm^4))=1/36*(b_cm)*(h_cm)*((b_cm)²+(v_cm)²+(h_cm)²-(b_cm)*(v_cm))' "
    "'(Id_(cm^4))=(Ix_(cm^4))+(A_(in²))*(d_cm)²' "
    "}",

    // ------------------------------------------------------------------------
    "Solid Geometry", nullptr,
    // ------------------------------------------------------------------------
    //T#*: 12 vars 18 eqns 4 sims 4 secs
    "Cone",  "{ "
    "'(V_(cm^3))=(Ⓒπ/3)*(r_cm)²*(h_cm)' "
    "'(A_(cm²))=Ⓒπ*(r_cm)²+Ⓒπ*(r_cm)*√((r_cm)²+(h_cm)²)' "
    "'(Ixx_(kg*m²))=(3/20)*(m_kg)*(r_cm)²+(3/80)*(m_kg)*(h_cm)²' "
    "'(Izz_(kg*m²))=(3/10)*(m_kg)*(r_cm)²' "
    "'(Id_(kg*m²))=(Ixx_(kg*m²))+(m_kg)*(d_cm)²' "
    "}",

    //WARNING mass units in the example of HP50G_AUR (12.2) is lbs...
    // is it lbf or lb (lb probably)
    "Cylinder",  "{ "
    "'(V_(cm^3))=Ⓒπ*(r_cm)²*(h_cm)' "
    "'(A_(cm²))=2*Ⓒπ*(r_cm)²+2*Ⓒπ*(r_cm)*(h_cm)' "
    "'(Ixx_(kg*cm²))=(1/4)*(m_kg)*(r_cm)²+(1/12)*(m_kg)*(h_cm)²' "
    "'(Izz_(kg*cm²))=(1/2)*(m_kg)*(r_cm)²' "
    "'(Id_(kg*m²))=(Ixx_(kg*m²))+(m_kg)*(d_m)²' "
    "}",

    "Parallelepiped",  "{ "
    "'(V_(cm^3))=(b_cm)*(h_cm)*(t_cm)' "
    "'(A_(cm²))=2*((b_cm)*(h_cm)+(b_m)*(t_cm)+(h_cm)*(t_cm))' "
    "'(I_(kg*cm²))=(1/12)*(m_kg)*((h_cm)²+(t_cm)²)' "
    "'(Id_(kg*cm²))=(I_(kg*cm²))+(m_kg)*(d_cm)²' "
    "}",

    "Sphere",  "{ "
    "'(V_(cm^3))=(4/3)*Ⓒπ*(r_cm)^3' "
    "'(A_(cm²))=4*Ⓒπ*(r_cm)²' "
    "'(I_(kg*m²))=(2/5)*(m_kg)*(r_cm)²' "
    "'(Id_(kg*cm²))=(I_(kg*m²))+(m_kg)*(d_cm)²' "
    "}",

    // ------------------------------------------------------------------------
    "Solid State Device", nullptr,
    // ------------------------------------------------------------------------
    //T#*: 54 vars 36 eqns 4 sims 4 secs
    // **WARNING: Required function for the parameter ni_(cm^-3)=SIDENS(T_K)
    // And Here q = Ⓒqe.
    // ERROR in gm formula in HP50G_AUR.pdf: μm=μn (OK)
    // ERROR in 4th formula of HP50G_AUR.pdf αR=>αF
    //24-11-12 Replace the call for SIDENS by its explicit calculation in eqn (2)
    "PN Step Junctions",  "{ "
    "'(Vbi_V)=(Ⓒk*(T_°C))/Ⓒqe*LN((NA_(cm^-3))*(ND_(cm^-3))/((ni_(cm^-3))²))' "
    "'(ni_(cm^-3))=ⓁSiDensity(T_K)' "
    //"'(ni_(cm^-3))=(8.35123e20_cm^-3)*exp(-(7555.17_K)/(T_K))' "
    "'(xd_μ)²=((2*Ⓒεsi*Ⓒε₀)/Ⓒqe*((Vbi_V)-(Va_V))*(1/(NA_(cm^-3))+1/(ND_(cm^-3))))' "
    "'(Cj_(pF/cm²))=(Ⓒεsi*Ⓒε₀)/(xd_μ)' "
    "'(Emax_(V/m))=2*((Vbi_V)-(Va_V))/(xd_μ)' "
    "'(BV_V)=(Ⓒεsi*Ⓒε₀*(E1_(V/m))²)/(2*Ⓒqe)*(1/(NA_(cm^-3))+1/(ND_(cm^-3)))' "
    "'(J_(A/cm²))=(Js_(μA/cm²))*(EXP((Ⓒqe*(Va_V))/(Ⓒk*UBASE(T_K)))-1)' "
    "'(Aj_(cm²))=((W_μ)+2*(ΔW_μ))*((L_μ)+2*(ΔL_μ))+Ⓒπ*((W_μ)+2*(ΔW_μ)+2*(ΔL_μ))*(xj_μ)+2*Ⓒπ*(xj_m)²' "
    "'(I_mA)=(J_(A/cm²))*(Aj_(cm²))' "
    "}",

    // WARNING: In the 9th formula of HP50G it is μn and not μm as described in
    // HP50G_AUR
    //24-11-12 Replace the call for SIDENS by its explicit calculation in eqn (8) not anymore
    //Error correction negative sign missing in the calculation of (φp_V)=-...
    "NMOS Transistor",  "{ "
    "'(We_μ)=(W_μ)-2*(ΔW_μ)' "
    "'(Le_μ)=(L_m)-2*(ΔL_μ)' "
    "'(Cox_(pF/cm²))=(Ⓒεox*Ⓒε₀)/(tox_nm)' "
    "'(IDS_mA)=(Cox_(pF/cm²))*(μn_((cm²)/(V*s)))*((We_μ)/(Le_μ))*(((VGS_V)-(Vt_V))*(VDS_V)-(VDS_V)²/2)*(1+(λ_(1/V))*(VDS_V))' "
    "'(γ_(V^(1/2)))²=((2*Ⓒεsi*Ⓒε₀)*Ⓒqe*(NA_(cm^-3)))/(Cox_(pF/cm²))²' "
    "'(Vt_V)=(Vt0_V)+(γ_(V^(1/2)))*(√(2*ABS(φp_V)-ABS(VBS_V))-√(2*ABS(φp_V)))' "
    //"'(φp_V)=Ⓒk*UBASE(T_K)/Ⓒqe*LN((NA_(cm^-3))/(ni_(cm^-3)))' "
    "'(φp_V)=-Ⓒk*UBASE(T_K)/Ⓒqe*LN((NA_(cm^-3))/(ni_(cm^-3)))' "
    "'(ni_(cm^-3))=ⓁSiDensity(T_K)' "
    //"'(ni_(cm^-3))=(8.35123e20_cm^-3)*exp(-(7555.17_K)/UBASE(T_K))' "
    "'(gds_S)=(IDS_mA)*(λ_(V^-1))' "
    "'(gm_(mA/V))²=((Cox_(pF/cm²))*(μn_((cm²)/(V*s)))*((We_m)/(Le_m))*(1+(λ_(V^-1))*(VDS_V))*2*(IDS_mA))' "
    "'(VDsat_V)=(VGS_V)-(Vt_V)' "
    "}",

    // WARNING HP50G has precedence here for the presence of VBC in 2nd exp of
    // 1st eqn (contrary to HP50G_AUR)
    // WARNING HP50G has precedence here for the presence of αF instead of αR in
    // 3rd eqn (contrary to HP50G_AUR)
    "Bipolar Transistors",  "{ "
    "'(IE_mA)=-(IES_nA)*(exp((Ⓒqe*(VBE_V))/(Ⓒk*UBASE(T_K)))-1)+αR*(IES_nA)*(EXP((Ⓒqe*(VBC_V))/(Ⓒk*UBASE(T_K)))-1)' "
    "'(IC_mA)=-(ICS_nA)*(exp((Ⓒqe*(VBC_V))/(Ⓒk*UBASE(T_K)))-1)+αF*(ICS_nA)*(EXP((Ⓒqe*(VBE_V))/(Ⓒk*UBASE(T_K)))-1)' "
    "'(IS_nA)=αF*(IES_nA)' "
    "'(IS_nA)=αR*(ICS_nA)' "
    "'(IB_nA)+(IE_nA)+(IC_nA)=0_nA' "
    "'(ICO_nA)=(ICS_nA)*(1-αF*αR)' "
    "'(ICEO_nA)=(ICO_nA)/(1-αF)' "
    "'(VCEsat_V)=((Ⓒk*UBASE(T_K)))/Ⓒqe*LN(MAX(((1+(IC_mA)/(IB_mA)*(1-αR)))/(αR*(1-(IC_mA)/(IB_mA)*((1-αF)/αF)));1E-100))' "
    "}",

    //24-11-12 Replace the call for SIDENS by its explicit calculation in eqn (2)
    "JFETs",  "{ "
    "'(Vbi_V)=(Ⓒk*UBASE(T_K))/Ⓒqe*LN((ND_(cm^-3))/(ni_(cm^-3)))' "
    "'(ni_(cm^-3))=ⓁSiDensity(T_K)' "
    //"'(ni_(cm^-3))=(8.35123e20_cm^-3)*exp(-(7555.17_K)/UBASE(T_K))' "
    "'(xdmax_μ)²=((2*Ⓒεsi*Ⓒε₀)/(Ⓒqe*(ND_(cm^-3)))*((Vbi_V)-(VGS_V)+(VDS_V)))' "
    "'(G0_S)=Ⓒqe*(ND_(cm^-3))*(μn_((cm²)/(V*s)))*(((a_μ)*(W_μ))/(L_μ))' "
    "'(ID_mA)=(G0_S)*((VDS_V)-((2/3)*√((2*Ⓒεsi*Ⓒε₀)/(Ⓒqe*(ND_(cm^-3))*(a_μ)²)))*(((Vbi_V)-(VGS_V)+(VDS_V))^(3/2)-((Vbi_V)-(VGS_V))^(3/2)))' "
    "'(VDsat_V)=(Ⓒqe*(ND_(cm^-3))*(a_μ)²)/(2*Ⓒεsi*Ⓒε₀)-((Vbi_V)-(VGS_V))' "
    "'(Vt_V)=(Vbi_V)-(Ⓒqe*(ND_(cm^-3))*(a_μ)²)/(2*Ⓒεsi*Ⓒε₀)' "
    "'(gm_(mA/V))=(G0_S)*(1-√(((2*Ⓒεsi*Ⓒε₀)/(Ⓒqe*(ND_(cm^-3))*(a_μ)²))*((Vbi_V)-(VGS_V))))' "
    "}",

    // ------------------------------------------------------------------------
    "Stress Analysis", nullptr,
    // ------------------------------------------------------------------------
    //T#*: 28 vars 16 eqns 4 sims 4 secs
    //"Inconsistent units" in eqn (2), New trial with UBASE
    "Normal Stress",  "{ "
    "'(σ_atm)=(E_atm)*ε' "
    //"'ε=(δ_cm)/(L_m)' "
    "'ε=UBASE((δ_cm)/(L_m))' "
    "'(σ_Pa)=(P_N)/(A_cm²)' "
    "}",
    // ALL angles should be in radians in eqns 1 & 2, with a correction in eqn 1
    "Shear Stress",  "{ "
    "'(τ_atm)=(G_atm)*(γ_r)/(1_r)' "
    "'(γ_r)=((r_cm)*(φ_r))/(L_m)' "
    "'(τ_atm)=((T_(cm*N))*(r_cm))/(J_(cm^4))' "
    "}",

    "Stress On An Element",  "{ "
    //Error in eqn (3) of HP50g_AUR
    "'(σx1_kPa)=((σx_kPa)+(σy_kPa))/2+((σx_kPa)-(σy_kPa))/2*COS(2*(θ_°))+(τxy_kPa)*SIN(2*(θ_°))' "
    "'(σx1_kPa)+(σy1_kPa)=(σx_kPa)+(σy_kPa)' "
    //"'(τx1y1_kPa)=-(((σx_kPa)-(σy_kPa))/2)*SIN(2*(θ_°))+(τxy_kPa)*(σy_kPa)' "
    "'(τx1y1_kPa)=-(((σx_kPa)-(σy_kPa))/2)*SIN(2*(θ_°))+(τxy_kPa)*COS(2*(θ_°))' "
    "}",

    // WARNING Error in formula 1 of HP50G_AUR square missing HP50G takes
    // precedence
    "Mohr’s Circle",  "{ "
    "'(σ1_atm)=((σx_atm)+(σy_atm))/2+√((((σx_atm)-(σy_atm))²)/2+(τxy_atm)²)' "
    "'(σ1_atm)+(σ2_atm)=(σx_atm)+(σy_atm)' "
    "'(SIN(2*(θp1_°)))²=(τxy_atm)²/((((σx_atm)-(σy_atm))/2)²+(τxy_atm)²)' "
    "'(θp2_°)=(θp1_°)+(90_°)' "
    "'(τmax_atm)=((σ1_atm)-(σ2_atm))/2' "
    "'(θs_°)=(θp1_°)-(45_°)' "
    "'(σavg_atm)=((σx_atm)+(σy_atm))/2' "
    "}",

    // ------------------------------------------------------------------------
    "Waves", nullptr,
    // ------------------------------------------------------------------------
    //T#*: 39 vars 49 eqns 11 sims 9 secs
    "Transverse Waves",  "{ "
    "'(y_cm)=(ym_cm)*SIN((k_(r/cm))*(x_cm)-(ω_(r/s))*(t_s)+(φ_r))' "
    "'(v_(cm/s))=(λ_cm)*(f_Hz)' "
    "'(k_(r/cm))=2*(Ⓒπ_r)/(λ_cm)' "
    "'(ω_(r/s))=2*(Ⓒπ_r)*(f_Hz)' "
    "'(vy_(cm/s))=-(ym_cm)*(ω_(r/s))/(1_r)*COS((k_(r/cm))*(x_cm)-(ω_(r/s))*(t_s)+(φ_r))' "
    "'(ay_(cm/(s²)))=-((ω_(r/s))/(1_r))²*(ym_cm)' "
    "}",

    "Longitudinal Waves",  "{ "
    "'(s_cm)=(sm_cm)*COS((k_(r/cm))*(x_cm)-(ω_(r/s))*(t_s)+(φ_r))' "
    "'(v_(m/s))=(λ_cm)*(f_Hz)' "
    "'(k_(r/cm))=2*(Ⓒπ_r)/(λ_cm)' "
    "'(ω_(r/s))=2*(Ⓒπ_r)*(f_Hz)' "
    "'(vs_(cm/s))=(sm_cm)*(ω_(r/s))/(1_r)*SIN((k_(r/cm))*(x_cm)-(ω_(r/s))*(t_s)+(φ_r))' "
    "'(as_(cm/(s²)))=-((ω_(r/s))/(1_r))²*(s_cm)' "
    "}",
    // Rewrite the last eqn to have explicit LOG in base 10 and with the fact that I₀ has 1_(W/m²) units
    "Sound Waves",  "{ "
    "'(s_cm)=(sm_cm)*SIN((k_(r/cm))*(x_cm)-(ω_(r/s))*(t_s)+(φ_r))' "
    "'(vs_(cm/s))=(sm_cm)*(ω_(r/s))/(1_r)*COS((k_(r/cm))*(x_cm)-(ω_(r/s))*(t_s)+(φ_r))' "
    "'(as_(cm/(s²)))=-((ω_(r/s))/(1_r))²*(s_cm)' "
    "'(Δp_Pa)=-(Δpm_Pa)*COS((k_(r/cm))*(x_cm)-(ω_(r/s))*(t_s)+(φ_r))' "
    "'(ω_(r/s))=2*(Ⓒπ_r)*(f_Hz)' "
    "'(v_(m/s))²=((B_kPa)/(ρ_(kg/(m^3))))' "
    "'(Δpm_Pa)=(ρ_(kg/(m^3)))*(ω_(r/s))/(1_r)*(v_(m/s))*(sm_cm)' "
    "'(I_(W/(m²)))=1/2*(ρ_(kg/(m^3)))*(v_(m/s))*((ω_(r/s))/(1_r))²*(sm_cm)²' "
    "'(I_(W/m²))=(Ps_W)/(4*Ⓒπ*(r_m)²)' "
    //"'(β_dB)=10*LOG((I_(W/(m²)))/(ⒸI₀_(W/(m²))))' "
    "'(β_dB)=(10_dB)*LOG10((I_(W/(m²)))/(ⒸI₀))' "
    "}",
    // Error in  eqn 1 cair => vsair
    "Doppler Effect",  "{ "
    "'(f_Hz)=(f0_Hz)*(((vsair_(m/s))+(vr_(m/s)))/((vsair_(m/s))-(vs_(m/s))))' "
    "'(vsair_(m/s))²=(1.4*((8.314462618153_(J/(mol*K)))/(0.0289645_(kg/mol))*UBASE(Tair_K)))' "
    "}",

    "Mach Number",  "{ "
    "'M=(u_(m/s))/(vsair_(m/s))' "
    "'SIN(θcone_°)=(vsair_(m/s))/(u_(m/s))' "
    "'(vsair_(m/s))²=(1.4*((8.314462618153_(J/(mol*K)))/(0.0289645_(kg/mol))*UBASE(Tair_K)))' "
    "}",

    "String Standing Waves",  "{ "
    "'(y_m)=(ym_m)*SIN((k_(r/m))*(x_m))*COS((ω_(r/s))*(t_s))' "
    "'(v_(m/s))=(λ_m)*(f_Hz)' "
    "'(k_(r/m))=2*(Ⓒπ_r)/(λ_m)' "
    "'(ω_(r/s))=2*(Ⓒπ_r)*(f_Hz)' "
    "'(v_(m/s))²=((Ts_N)/(μ_(kg/m)))' "
    "'(ffixedfixed_Hz)=(ninteger*(v_(m/s)))/(2*(L_m))' "
    "'(ffixedfree_Hz)=(nodd*(v_(m/s)))/(4*(L_m))' "
    "}",

    "Sound Wave Harmonics",  "{ "
    "'(s_m)=(sm_m)*SIN((k_(r/m))*(x_m))*COS((ω_(r/s))*(t_s))' "
    "'(vsair_(m/s))=(λ_m)*(f_Hz)' "
    "'(k_(r/m))=2*(Ⓒπ_r)/(λ_m)' "
    "'(ω_(r/s))=2*(Ⓒπ_r)*(f_Hz)' "
    "'(vsair_(m/s))²=(1.4*((8.314462618153_(J/(mol*K)))/(0.0289645_(kg/mol))*UBASE(Tair_K)))' "
    "'(fopenopen_Hz)=(ninteger*(vsair_(m/s)))/(2*(L_m))' "
    "'(fopenclose_Hz)=(nodd*(vsair_(m/s)))/(4*(L_m))' "
    "}",

    "Beat Acoustics",  "{ "
    "'(s_m)=(sm_m)*COS(2*(Ⓒπ_r)*(favg_Hz)*(t_s))*COS(2*(Ⓒπ_r)*(fbeat_Hz)/2*(t_s))' "
    "'(favg_Hz)=((f1_Hz)+(f2_Hz))/2' "
    "'(fbeat_Hz)=ABS((f1_Hz)-(f2_Hz))' "
    "}",

    "Electromagnetic Waves",  "{ "
    "'(E_(N/C))=(Em_(N/C))*SIN((k_(r/m))*(x_m)-(ω_(r/s))*(t_s)+(φ_r))' "
    "'(E_(N/C))/(B_T)=Ⓒc' "
    "'Ⓒc=(λ_m)*(f_Hz)' "
    "'(k_(r/m))=2*(Ⓒπ_r)/(λ_m)' "
    "'(ω_(r/s))=2*(Ⓒπ_r)*(f_Hz)' "
    "}",

    // ------------------------------------------------------------------------
    "Relativity", nullptr,
    // ------------------------------------------------------------------------
    //T#*: 110 vars 110 eqns 29 sims 17 secs
    //The primed frame is travelling with speed v in the positive x direction
    // ref.: https://en.wikipedia.org/wiki/Special_relativity
    // https://galileo-unbound.blog/2021/06/03/the-transverse-doppler-effect-and-relativistic-time-dilation/
    // For circumnavigation : https://www.mathpages.com/rr/s6-06/6-06.htm
    // for time dilation at height : http://ws680.nist.gov/publication/get_pdf.cfm?pub_id=905055 & Note de cours PhyN03 J. Wilson
    "Lorentz Transformation",  "{ "
    "'(xp_m)=γ*((x_m)-β*Ⓒc*(t_s))' "
    "'Ⓒc*(tp_s)=γ*((Ⓒc*(t_s))-β*(x_m))' "
    "'(yp_m)=(y_m)' "
    "'(zp_m)=(z_m)' "
    "'β=(v_(m/s))/Ⓒc' "
    "'γ²=1/(1-β²)' "
    "}",

    "Time Dilation",  "{ "
    "'(Δtp_s)=γ*(Δt_s)' "
    "'β=(v_(m/s))/Ⓒc' "
    "'γ²=1/(1-β²)' "
    "}",

    "Space Contraction",  "{ "
    "'(Δxp_m)=(Δx_m)/γ' "
    "'β=(v_(m/s))/Ⓒc' "
    "'γ²=1/(1-β²)' "
    "}",

    "Velocity Superposition",  "{ "
    "'(upx_(m/s))=((ux_(m/s))-(v_(m/s)))/(1-((((v_(m/s))*(ux_(m/s))))/Ⓒc²))' "
    "'(upy_(m/s))=((uy_(m/s))/γ)/(1-((v_(m/s))*(ux_(m/s))/Ⓒc²))' "
    "'(upz_(m/s))=((uz_(m/s))/γ)/(1-((v_(m/s))*(ux_(m/s))/Ⓒc²))' "
    "'β=(v_(m/s))/Ⓒc' "
    "'γ²=1/(1-β²)' "
    "}",
    //Error in the expression of apx the exponent 3 is misplaced. Other expressions: OK
    "Acceleration Superposition",  "{ "
    //"'(apx_(m/s²))=(ax_(m/s²))/(γ^3*(1-((((v_(m/s))*(ux_(m/s))))/Ⓒc²)^3))' "
      "'(apx_(m/s²))=(ax_(m/s²))/(γ^3*(1-((((v_(m/s))*(ux_(m/s))))/Ⓒc²))^3)' "
    "'(apy_(m/s))=(ay_(m/s))/(γ²*(1-((v_(m/s))*(ux_(m/s))/Ⓒc²))²)+((ax_(m/s))*((v_(m/s))*(uy_(m/s)))/Ⓒc²)/(γ²*(1-((v_(m/s))*(ux_(m/s))/Ⓒc²))^3)' "
    "'(apz_(m/s))=(az_(m/s))/(γ²*(1-((v_(m/s))*(ux_(m/s))/Ⓒc²))²)+((ax_(m/s))*((v_(m/s))*(uz_(m/s)))/Ⓒc²)/(γ²*(1-((v_(m/s))*(ux_(m/s))/Ⓒc²))^3)' "
    "'β=(v_(m/s))/Ⓒc' "
    "'γ²=1/(1-β²)' "
    "}",
// Reference: https://farside.ph.utexas.edu/teaching/355/Surveyhtml/node156.html
// Errors in eqns 2, 3, 5 & 6. Now corrected, to be checked. Algebraics: "Inconsistent units"
    "E & B Fields Transformation",  "{ "
    "'(Epx_(N/C))=(Ex_(N/C))' "
    //"'(Epy_(N/C))=γ*((Ey_(N/C))-β*(Bz_T))' "
    //"'(Epz_(N/C))=γ*((Ez_(N/C))+β*(By_T))' "
    "'(Epy_(N/C))=γ*((Ey_(N/C))-v*(Bz_T))' "
    "'(Epz_(N/C))=γ*((Ez_(N/C))+v*(By_T))' "
    "'(Bpx_T)=(Bx_T)'"
    //"'(Bpy_T)=γ*((By_T)+β*(Ez_(N/C)))' "
    //"'(Bpz_T)=γ*((Bz_T)-β*(Ey_(N/C)))' "
    "'(Bpy_T)=γ*((By_T)+β/Ⓒc*(Ez_(N/C)))' "
    "'(Bpz_T)=γ*((Bz_T)-β/Ⓒc*(Ey_(N/C)))' "
    "'β=(v_(m/s))/Ⓒc' "
    "'γ²=1/(1-β²)' "
    "'(E_(N/C))²=((Ex_(N/C))²+(Ey_(N/C))²+(Ez_(N/C))²)' "
    "'(Ep_(N/C))²=((Epx_(N/C))²+(Epy_(N/C))²+(Epz_(N/C))²)' "
    "'(B_(T))²=((Bx_(T))²+(By_(T))²+(Bz_(T))²)' "
    "'(Bp_(T))²=((Bpx_(T))²+(Bpy_(T))²+(Bpz_(T))²)' "
    "'EDB=convert((E_(N/C))/(B_(T));1_m/s)' "
    "'EpDBp=convert((Ep_(N/C))/(Bp_(T));1_m/s)' "
    "}",

    "Longitudinal Doppler Effect",  "{ "
    "'(frl_Hz)²=(fs_Hz)²*((1-β)/(1+β))' "
    "'β=(v_(m/s))/Ⓒc' "
    "}",

    "Transverse Doppler Effect",  "{ "
    "'(frt_Hz)=γ*(fs_Hz)' "
    "'β=(v_(m/s))/Ⓒc' "
    "'γ²=1/(1-β²)' "
    "}",
// Ref.: chrome-extension://efaidnbmnnnibpcajpcglclefindmkaj/https://www.fisica.net/formulas/The-Cambridge-Handbook-of-Physics-Formulas.pdf
// Name of var fp changed to fpr
    "Light Propagation",  "{ "
    "'(fpr_Hz)/(f_Hz)=γ*(1+β*COS(α_°))' "
    "'COS(θp_°)=(COS(θ_°)-β)/(1-β*COS(θ_°))' "
    "'Pθ=SIN(θ_°)/(2*γ²*(1-β*COS(θ_°))²)' "
    "'β=(v_(m/s))/Ⓒc' "
    "'γ²=1/(1-β²)' "
    "}",

    "Energy & Momentum",  "{ "
    "'(ppx_(kg*(m/s)))=γ*((px_(kg*(m/s)))-(v_(m/s))*(E_J)/Ⓒc²)' "
    "'(ppy_(kg*(m/s)))=(py_(kg*(m/s)))' "
    "'(ppz_(kg*(m/s)))=(pz_(kg*(m/s)))' "
    "'(Ep_J)=γ*((E_J)-(v_m/s)*(px_(kg*(m/s))))' "
    "'(p_(kg*(m/s)))=γ*(m0_kg)*(v_(m/s))' "
    "'(E_J)=γ*(E₀_J)' "
    "'(E₀_J)=(m0_kg)*Ⓒc²' "
    "'(E_J)²=(p_(kg*(m/s)))²*Ⓒc²+(m0_kg)²*Ⓒc^4' "
    "'(K_J)=(γ-1)*(E₀_J)' "
    "'β=(v_(m/s))/Ⓒc' "
    "'γ²=1/(1-β²)' "
    "}",

    "Ultrarelativistic Cases",  "{ "
    "'(E₀_J)=(m0_kg)*Ⓒc²' "
    "'(E_J)²=(p_(kg*(m/s)))²*Ⓒc²+(m0_kg)²*Ⓒc^4' "
    "'(K_J)=(γ-1)*(E₀_J)' "
    "'β=(v_(m/s))/Ⓒc' "
    "'γ²=1/(1-β²)' "
    "'(Δtp_s)=γ*(Δt_s)' "
    "'(Δxp_m)=(Δx_m)/γ' "
    "}",
// Error in eqn (3) r(m) => (r_m)
    "Gravitational Time Dilation",  "{ "
    "'(ΔtpG_s)=γG*(Δt_s)' "
    "'βe=(ve_(m/s))/Ⓒc' "
    "'γG²=1/(1-βe²)' "
    "'(ve_(m/s))²=(2*ⒸG*(M_kg)/(r_m))' "
    "}",
// Rename "Rem" to "Remp" in eqn 2 & 4
    "Gravitational Redshift",  "{ "
    "'z=(λ∞_nm)/(λe_nm)-1' "
    "'((λ∞_nm)/(λe_nm))²=1/(1-((rs_m)/(Remp_m)))' "
    "'((λ1_nm)/(λ2_nm))²=((1-(rs_m)/(R1_m))/(1-(rs_m)/(R2_m)))' "
    "'zNL=ⒸG*(M_kg)/((Ⓒc)²*(Remp_m))' "
    "'(rs_m)=2*ⒸG*(M_kg)/(Ⓒc)²' "
    "}",
// Ref https://mathpages.com/rr/s6-06/6-06.htm; Adding ' at the end of eqn 1; Modifs to euns 5 & 6
    "Circumnavigating Airplanes",  "{ "
    "'(Δt_s)=2*Ⓒπ*(R_km)*COS(φ_°)/(vp_m/s)' "
    "'(ΔτWE_ns)=(ΔτW_ns)-(ΔτE_ns)' "
    "'(ΔτE_ns)=(ΔτpE_ns)-(Δτg_ns)' "
    "'(ΔτW_ns)=(ΔτpW_ns)-(Δτg_ns)' "
    "'(ΔτpE_ns)=(1-(MGu_m)/((R_m)+(hp_m))-((βg+βp)²)/2)*(Δt_s)' "
    "'(ΔτpW_ns)=(1-(MGu_m)/((R_m)+(hp_m))-((βg-βp)²)/2)*(Δt_s)' "
    "'(Δτg_ns)=(1-(MGu_m)/(R_m)-βg²/2)*(Δt_s)' "
    "'(MGu_m)=ⒸG*(M_kg)/Ⓒc²' "
    "'βp=(vp_(m/s))/Ⓒc' "
    "'βg=(vg_(m/s))/Ⓒc' "
    "'(vg_m/s)=(2*Ⓒπ*(R_km))/(Tday_s)*COS(φ_°)' "
    "}",
// Ref: https://mathpages.com/rr/s6-06/6-06.htm
    "Clocks at different heights",  "{ "
    "'γ21=(γv1/γv2)*(γG1/γG2)' "
    "'γv1²=1/(1-((v1_(m/s))/Ⓒc)²)' "
    "'(v1_m/s)=(ω_(r/s))/(1_r)*((R_km)+(h1_m))*COS(φ_°)' "
    "'γv2²=1/(1-((v2_(m/s))/Ⓒc)²)' "
    "'(v2_m/s)=(ω_(r/s))/(1_r)*((R_km)+(h2_m))*COS(φ_°)' "
    "'γG1²=1/(1-(2*(MGu_m))/(R+h1))' "
    "'γG2²=1/(1-(2*(MGu_m))/(R+h2))' "
    "'(MGu_m)=ⒸG*(M_kg)/Ⓒc²' "
    "'(ω_(r/s))=(2*(Ⓒπ_r))/(Tday_s)' "
    "}",
// Error in eqn (2) "√" missing; Scientific notations corrected in eqns 4, 6 & 7
    "B H Schwarzschild Geometry",  "{ "
    "'(rs_m)=2*ⒸG*(M_kg)/(Ⓒc)²' "
    "'(ve_(m/s))²=(2*ⒸG*(M_kg)/(rs_m))' "
    "'(Vs_(m^3))=(4/3)*Ⓒπ*(rs_m)^3' "
    "'Vxsun=(V_(km^3))/(1.412e18_(km^3))' "
    "'rxearth=(r_km)/(6371_km)' "
    "'Mxsun=(M_kg)/(1.9885e30_kg)' "
    "'Mxearth=(M_kg)/(5.972168e24_kg)' "
    "}",
// ERROR: Scientific notations corrected in eqns 7, 8, 9 & 10
    "B H Thermodynamics",  "{ "
    "'UBASE(TH_K)=(Ⓒℏ*(Ⓒc)^3)/(8*Ⓒπ*ⒸG*Ⓒk*(M_kg))' "
    "'(PBH_W)=(Ⓒℏ*(Ⓒc)^6)/(15360*Ⓒπ*(ⒸG)²*(M_kg)²)' "
    "'(SBH_(J/K))=(Ⓒk*(As_(m²))*(Ⓒc)^3)/(4*ⒸG*Ⓒℏ)' "
    "'(As_(m²))=4*Ⓒπ*(rs_m)²' "
    "'(rs_m)=2*ⒸG*(M_kg)/(Ⓒc)²' "
    "'(tev_s)=(5120*Ⓒπ*(ⒸG)²*(M_kg)^3)/(Ⓒℏ*(Ⓒc)^4)' "
    "'Mxsun=(M_kg)/(1.9885e30_kg)' "
    "'MxSagA=(M_kg)/(8.54e36_kg)' "
    "'Mxearth=(M_kg)/(5.972168e24_kg)' "
    "'txyr=(t_s)/(3.15576e7_s)' "
    "}",

    // ------------------------------------------------------------------------
    "Modern Physics", nullptr,
    // ------------------------------------------------------------------------
    //T#*: 43 vars 56 eqns 7 sims 6 secs
    "Planck & Wien Comparison",  "{ "
    // Eqns order change. Modifications to eqns 5, 6, 9, 11 & 12
    "'(fpeak_THz)=UBASE(T_K)*Ⓒc3f' "
    "'(f1_THz)=Ⓒk*4*UBASE(T_K)/Ⓒh' "
    "'(f2_THz)=Ⓒk*9*UBASE(T_K)/Ⓒh' "
    "'FrPl12=15/Ⓒπ^4*∫(UBASE(Ⓒh*(f1_Hz)/(Ⓒk*UBASE(T_K)));UBASE(Ⓒh*(f2_Hz)/(Ⓒk*UBASE(T_K)));x^3/expm1(x);x)' "
    "'FrWn12=15/Ⓒπ^4*∫(UBASE(Ⓒh*(f1_Hz)/(Ⓒk*UBASE(T_K)));UBASE(Ⓒh*(f2_Hz)/(Ⓒk*UBASE(T_K)));x^3/exp(x);x)' "
    "'%rFr12=ABS(FrPl12-FrWn12)/FrPl12*100' "
    "'(f3_Hz)=Ⓒk*0.01*UBASE(T_K)/Ⓒh' "
    "'(f4_Hz)=Ⓒk*2.5*UBASE(T_K)/Ⓒh' "
    "'FrPl34=15/Ⓒπ^4*∫(UBASE(Ⓒh*(f3_Hz)/(Ⓒk*UBASE(T_K)));UBASE(Ⓒh*(f4_Hz)/(Ⓒk*UBASE(T_K)));x^3/expm1(x);x)' "
    "'FrWn34=15/Ⓒπ^4*∫(UBASE(Ⓒh*(f3_Hz)/(Ⓒk*UBASE(T_K)));UBASE(Ⓒh*(f4_Hz)/(Ⓒk*UBASE(T_K)));x^3/exp(x);x)' "
    "'%rFr34=ABS(FrPl34-FrWn34)/FrPl34*100' "
    "'FrPlab=15/Ⓒπ^4*∫(UBASE(Ⓒh*(fa_Hz)/(Ⓒk*UBASE(T_K)));UBASE(Ⓒh*(fb_Hz)/(Ⓒk*UBASE(T_K)));x^3/expm1(x);x)' "
    "'(eb_(W/m²))=Ⓒσ*(T_°K)^4' "
    "'(ebfafb_(W/m²))=Frfafb*(eb_(W/m²))' "
    "'(q_W)=(ebfafb_(W/m²))*(A_(cm²))' "
    "}",

    "Planck & Rayleigh‐Jeans Comparison",  "{ "
    // Eqns order change. Modifications to eqns 6, 9, 11 & 12
    "'(fpeak_THz)=UBASE(T_K)*Ⓒc3f' "
    "'(f1_THz)=Ⓒk*1.7*UBASE(T_K)/Ⓒh' "
    "'(f2_THz)=Ⓒk*3.7*UBASE(T_K)/Ⓒh' "
    "'FrPl12=15/Ⓒπ^4*∫(UBASE(Ⓒh*(f1_Hz)/(Ⓒk*UBASE(T_K)));UBASE(Ⓒh*(f2_Hz)/(Ⓒk*UBASE(T_K)));x^3/expm1(x);x)' "
    "'FrRJ12=15/Ⓒπ^4*∫(UBASE(Ⓒh*(f1_Hz)/(Ⓒk*UBASE(T_K)));UBASE(Ⓒh*(f2_Hz)/(Ⓒk*UBASE(T_K)));x²;x)' "
    "'%rFr12=ABS(FrPl12-FrRJ12)/FrPl12*100' "
    "'(f3_Hz)=Ⓒk*0.001*UBASE(T_K)/Ⓒh' "
    "'(f4_Hz)=Ⓒk*0.05*UBASE(T_K)/Ⓒh' "
    "'FrPl34=15/Ⓒπ^4*∫(UBASE(Ⓒh*(f3_Hz)/(Ⓒk*UBASE(T_K)));UBASE(Ⓒh*(f4_Hz)/(Ⓒk*UBASE(T_K)));x^3/expm1(x);x)' "
    "'FrRJ34=15/Ⓒπ^4*∫(UBASE(Ⓒh*(f3_Hz)/(Ⓒk*UBASE(T_K)));UBASE(Ⓒh*(f4_Hz)/(Ⓒk*UBASE(T_K)));x²;x)' "
    "'%rFr34=ABS(FrPl34-FrRJ34)/FrPl34*100' "
    "'FrPlab=15/Ⓒπ^4*∫(UBASE(Ⓒh*(fa_Hz)/(Ⓒk*UBASE(T_K)));UBASE(Ⓒh*(fb_Hz)/(Ⓒk*UBASE(T_K)));x^3/expm1(x);x)' "
    "'(eb_(W/m²))=Ⓒσ*(T_°K)^4' "
    "'(ebfafb_(W/m²))=Frfafb*(eb_(W/m²))' "
    "'(q_W)=(ebfafb_(W/m²))*(A_(cm²))' "
    "}",

    "Photoelectric Effect",  "{ "
    // All eqns modified INPUT: f_Hz;φ_eV
    "'f_Hz=Ⓒc/(λ_nm)' "
    "'Eph_eV=Ⓒh*(f_Hz)' "
    "'f0_Hz=(φ_eV)/Ⓒh' "
    "'λ0_nm=Ⓒc/(f0_Hz)' "
    "'Kmax_eV=IFTE(f_Hz>f0_Hz;Ⓒh*(f_Hz)-(φ_eV);0)' "
    "'Kmax_eV=Ⓒqe*(Vo_V)' "
    "'(vmax_m/s)²=((2*Kmax_J)/Ⓒme)' "
    "}",
    // All eqns modified INPUT: λp_nm;θ_° OUTPUT: K_J;γ;β;v_m/s;p_(kg*m/s);φ_°
    "Compton Scattering",  "{ "
    "'(λp_nm)-(λ_nm)=Ⓒλc*(1-COS(θ_°))' "
    "'K_eV=Ⓒh*Ⓒc/(λ_nm)-Ⓒh*Ⓒc/(λp_nm)' "
    "'K_eV=((γ-1))*Ⓒme*Ⓒc²' "
    "'γ²=1/(1-β²)' "
    "'β=(v_(m/s))/Ⓒc' "
    "'Eph_eV=Ⓒh*Ⓒc/(λ_nm)' "
    "'Epph_eV=Ⓒh*Ⓒc/(λp_nm)' "
    "'p_(kg*m/s)=γ*Ⓒme*(v_m/s)' "
    "'0=Ⓒh/(λp_nm)*SIN(θ_°)-(p_(kg*m/s))*SIN(φ_°)' "
    "}",

     //Ref to Bragg's law  https://en.wikipedia.org/wiki/Bragg%27s_law 	http://hyperphysics.phy-astr.gsu.edu/hbase/quantum/bragg.html
    "De Broglie Wave",  "{ "
    "'(λ_nm)=Ⓒh/(p_(kg*m/s))' "
    "'(K_eV)=(p_(kg*m/s))²/(2*(m_kg))' "
    "'(p_(kg*m/s))=(m_kg)*(v_(m/s))' "
    "'2*(d_nm)*SIN(θ_°)=n*(λ_nm)' "
    "}",
    // Modified Eph to Eph_eV; adding last eqn
    "Bohr Atomic Model",  "{ "
    "'(Eph_eV)=Ⓒh*(f_Hz)' "
    "'Ⓒh*(f_Hz)=(Enp_eV)-(En_eV)' "
    "'(En_eV)=-(Ⓒme*Ⓒqe^4*Z²)/(8*Ⓒε₀²*Ⓒh²)*(1/n²)' "
    "'(Enp_eV)=-(Ⓒme*Ⓒqe^4*Z²)/(8*Ⓒε₀²*Ⓒh²)*(1/np²)' "
    "'(r_m)=n²/Z*(Ⓒε₀*Ⓒh²)/(Ⓒπ*Ⓒme*Ⓒqe²)' "
    "'(λ_nm)=Ⓒc/(f_Hz)' "
    "}",

    // ------------------------------------------------------------------------
    "Nuclear Physics", nullptr,
    // ------------------------------------------------------------------------
    //T#:* 52 var 47 eqns 14 sims 7 secs
    // We need activity units : 1 Bq = 1 disintegration/s & 1 Ci = 3.7e10 Bq
    "Radioactivity",  "{ "
    "'(Thl_s)=ln(2)/(λ_s^-1)' "
    "'abtot=abparent*abdaughter' "
    "'N0=abtot*(m_kg)*ⒸNA/(MW_(g/mol))' "
    "'N=N0*exp(-(λ_s^-1)*(t_s))' "
    "'(A0_Bq)=(λ_s^-1)*N0' "
    "'(A_Bq)=(A0_Bq)*exp(-(λ_s^-1)*(t_s))' "
    "}",

    // We need the constant for the mass of the neutral H atom
    // mH = 1.007825031898 u
    // The definition of the mass unit u need to be revised:
    // u = 1.6605390689 2e-27 kg
    "Radius & Binding Energy",  "{ "
    "'A=N+Z' "
    "'(R_m)=(1.2e-15_m)*A^(1/3)' "
    "'(V_m^3)=4/3*Ⓒπ*R^3' "
    "'(EB_MeV)=(Z*ⒸmH+N*Ⓒmn-(mX_u))*Ⓒc²' "
    "'(EBse_MeV)=(1_MeV)*(15.75*A-17.8*A^(2/3)-0.711*Z*(Z-1)/A^(1/3)-23.7*(A-2*Z)²/A+11.18/(A^(1/2))*IFTE((Z mod 2=0)and(N mod 2=0);1;IFTE((Z mod 2=1)and(N mod 2=1);-1;0)))' "
    "}",
    //New energy & kinematic eqns
    "α Decay",  "{ "
    "'A=N+Z' "
    "'(Δm_u)=((mX_u)-(mY_u)-ⒸmHe)' "
    "'(Qα_MeV)=(Δm_u)*Ⓒc²' "
    "'(Kα_MeV)=(Qα_MeV)/(ⒸmHe/(mX_u)+1)' "
    "'γ=(Kα_MeV)/((ⒸmHe)*Ⓒc²)+1' "
    "'β²=(1-1/γ²)' "
    "'(AYα)=(AXα)-4' "
    "'(ZYα)=(ZXα)-2' "
    "}",
    //New energy & kinematic eqns
    "β⊖ Decay",  "{ "
    "'A=N+Z' "
    "'(Δm_u)=((mX_u)-(mY_u))' "
    "'(Qβ⊖_MeV)=(Δm_u)*Ⓒc²' "
    "'(Kmax_MeV)=(Qβ⊖_MeV)' "
    "'γmax=(Kmax_MeV)/(Ⓒme*Ⓒc²)+1' "
    "'βmax²=(1-1/γmax²)' "
    "'(AYβ⊖)=(AXβ⊖)' "
    "'(ZYβ⊖)=(ZXβ⊖)+1' "
    "}",
    //New energy & kinematic eqns
    "β⊕ Decay",  "{ "
    "'A=N+Z' "
    "'(Δm_u)=((mX_u)-(mY_u)-2*Ⓒme)' "
    "'(Qβ⊕_MeV)=(Δm_u)*Ⓒc²' "
    "'(Kmax_MeV)=(Qβ⊕_MeV)' "
    "'γmax=(Kmax_MeV)/(Ⓒme*Ⓒc²)+1' "
    "'βmax²=(1-1/γmax²)' "
    "'(AYβ⊕)=(AXβ⊕)' "
    "'(ZYβ⊕)=(ZXβ⊕)-1' "
    "}",

    "General Nuclear Reaction",  "{ "
    "'A=N+Z' "
    "'(Δm_u)=((ma_u)+(mX_u)-(mY_u)-(mb_u))' "
    "'(Q_MeV)=(Δm_u)*Ⓒc²' "
    "'(ΔKtot_MeV)=(Q_MeV)' "
    "'(Aa)+(AX)=(AY)+(Ab)' "
    "'(Za)+(ZX)=(ZY)+(Zb)' "
    "}",

    "Fission Reaction",  "{ "
    "'A=N+Z' "
    "'(Δm_u)=(Ⓒmn+(mX_u)-(mY1_u)-(mY2_u)-nn*Ⓒmn)' "
    "'(Q_MeV)=(Δm_u)*Ⓒc²' "
    "'(ΔKtot_MeV)=(Q_MeV)' "
    "'1+(AX)=(AY1)+(AY2)+nn' "
    "'(ZX)=(ZY1)+(ZY2)' "
    "}",


    // ------------------------------------------------------------------------
    "Chemistry", nullptr,
    // ------------------------------------------------------------------------
    // Solutions and colligative properties, acids and bases and titrations,
    // spectrophotometry. Concentrations are in
    // mol/l, since DB48x has no unit M; molalities in mol/kg. A pH or a pK is
    // the logarithm of a number: concentrations are divided by 1 mol/l, and
    // Ka and Kb are numbers. Water: ⒸpKwH2O, 13.994 at 25 °C, not 14.
    "Chemistry/Solutions", nullptr,
    "Molar Concentration",  "{ "
    "  '(nsl_mol)=(msl_g)/(MMsl_(g/mol))' "
    "  '(Csl_(mol/l))=(nsl_mol)/(Vsn_l)' "
    "}",
    "Mass Percent",  "{ "
    "  '(msn_g)=(ρsn_(g/ml))·(Vsn_ml)' "
    "  'wsl=(msl_g)/(msn_g)' "
    "  '(nsl_mol)=(msl_g)/(MMsl_(g/mol))' "
    "  '(Csl_(mol/l))=(nsl_mol)/(Vsn_l)' "
    "}",
    "Dilution",  "{ "
    "  '(Csk_(mol/l))·(Vsk_l)=(Cdl_(mol/l))·(Vdl_l)' "
    "}",
    "Mixing",  "{ "
    "  '(Cmix_(mol/l))·((Vm1_l)+(Vm2_l))=(Cm1_(mol/l))·(Vm1_l)+(Cm2_(mol/l))·(Vm2_l)' "
    "  '(Vmix_l)=(Vm1_l)+(Vm2_l)' "
    "}",
    "Molality & Mole Fraction",  "{ "
    "  '(nsl_mol)=(msl_g)/(MMsl_(g/mol))' "
    "  '(nsv_mol)=(msv_g)/(MMsv_(g/mol))' "
    "  '(bm_(mol/kg))=(nsl_mol)/(msv_kg)' "
    "  'xsl=(nsl_mol)/((nsl_mol)+(nsv_mol))' "
    "}",
    "Chemistry/Colligative Properties", nullptr,
    "Raoult’s Law",  "{ "
    "  '(nsl_mol)=(msl_g)/(MMsl_(g/mol))' "
    "  '(nsv_mol)=(msv_g)/(MMsv_(g/mol))' "
    "  'xsv=(nsv_mol)/((nsl_mol)+(nsv_mol))' "
    "  '(Psn_atm)=xsv·(Psv0_atm)' "
    "  '(ΔPv_atm)=(Psv0_atm)-(Psn_atm)' "
    "}",
    "Boiling Point Elevation",  "{ "
    "  '(nsl_mol)=(msl_g)/(MMsl_(g/mol))' "
    "  '(bm_(mol/kg))=(nsl_mol)/(msv_kg)' "
    "  '(ΔTb_K)=ivh·(Keb_(K*kg/mol))·(bm_(mol/kg))' "
    "  '(Tbs_K)=(Tb0_K)+(ΔTb_K)' "
    "}",
    "Freezing Point Depression",  "{ "
    "  '(nsl_mol)=(msl_g)/(MMsl_(g/mol))' "
    "  '(bm_(mol/kg))=(nsl_mol)/(msv_kg)' "
    "  '(ΔTf_K)=ivh·(Kcr_(K*kg/mol))·(bm_(mol/kg))' "
    "  '(Tfs_K)=(Tf0_K)-(ΔTf_K)' "
    "}",
    "Osmotic Pressure",  "{ "
    "  '(nsl_mol)=(msl_g)/(MMsl_(g/mol))' "
    "  '(Csl_(mol/l))=(nsl_mol)/(Vsn_l)' "
    "  '(Posm_atm)=ivh·(Csl_(mol/l))·ⒸR·(Tos_K)' "
    "}",
    "Chemistry/Equilibria", nullptr,
    "Reaction Quotient",  "{ "
    "  'Qc=((cP1_(mol/l))/(1_(mol/l)))^νP1·((cP2_(mol/l))/(1_(mol/l)))^νP2/(((cR1_(mol/l))/(1_(mol/l)))^νR1·((cR2_(mol/l))/(1_(mol/l)))^νR2)' "
    "  'lQK=LOG(Qc/Kcq)' "
    "}",
    "Kp & Kc",  "{ "
    "  'Kp=Kcq·((ⒸR·(Teq_K))/(1_(atm*l/mol)))^Δng' "
    "}",
    "Free Energy & K",  "{ "
    "  'Keq=EXP(-(ΔG0_(J/mol))/(ⒸR·(Teq_K)))' "
    "  '(ΔGr_(J/mol))=(ΔG0_(J/mol))+ⒸR·(Teq_K)·LN(Qr)' "
    "}",
    "Van ’t Hoff",  "{ "
    "  'Keq2=Keq1·EXP((ΔHr_(J/mol))/(ⒸR·(Teq1_K))-(ΔHr_(J/mol))/(ⒸR·(Teq2_K)))' "
    "}",
    "Chemistry/Kinetics", nullptr,
    "First Order Reaction",  "{ "
    "  '(cAt_(mol/l))=(cA0_(mol/l))·EXP(-(kr1_(s^-1))·(trx_s))' "
    "  '(thalf_s)=LN(2)/(kr1_(s^-1))' "
    "}",
    "Second Order Reaction",  "{ "
    "  '(cA0_(mol/l))=(cAt_(mol/l))·(1+(kr2_(l/(mol*s)))·(cA0_(mol/l))·(trx_s))' "
    "  '(thalf_s)=1/((kr2_(l/(mol*s)))·(cA0_(mol/l)))' "
    "}",
    "Zero Order Reaction",  "{ "
    "  '(cAt_(mol/l))=(cA0_(mol/l))-(kr0_(mol/(l*s)))·(trx_s)' "
    "  '(thalf_s)=(cA0_(mol/l))/(2·(kr0_(mol/(l*s))))' "
    "}",
    "Arrhenius",  "{ "
    "  'kT2=kT1·EXP((Eact_(J/mol))/(ⒸR·(Teq1_K))-(Eact_(J/mol))/(ⒸR·(Teq2_K)))' "
    "  'kT1=Afr·EXP(-(Eact_(J/mol))/(ⒸR·(Teq1_K)))' "
    "}",
    "Eyring",  "{ "
    "  '(kEy_(s^-1))=Ⓒk·(Teq_K)/Ⓒh·EXP(-(ΔGa_(J/mol))/(ⒸR·(Teq_K)))' "
    "}",
    "Michaelis Menten",  "{ "
    "  '(v0_(mol/(l*s)))=(Vmax_(mol/(l*s)))·(cS_(mol/l))/((KMm_(mol/l))+(cS_(mol/l)))' "
    "}",
    "Chemistry/Thermochemistry", nullptr,
    "Hess’s Law",  "{ "
    "  '(ΔHr_(J/mol))=nh1·(ΔH1_(J/mol))+nh2·(ΔH2_(J/mol))+nh3·(ΔH3_(J/mol))' "
    "}",
    "Formation Enthalpies",  "{ "
    "  '(ΔHr_(J/mol))=νP1·(HfP1_(J/mol))+νP2·(HfP2_(J/mol))-νR1·(HfR1_(J/mol))-νR2·(HfR2_(J/mol))' "
    "}",
    "Kirchhoff’s Law",  "{ "
    "  '(ΔHk2_(J/mol))=(ΔHk1_(J/mol))+(ΔCpr_(J/(mol*K)))·(Teq2_K)-(ΔCpr_(J/(mol*K)))·(Teq1_K)' "
    "}",
    "Gibbs Energy",  "{ "
    "  '(ΔGr_(J/mol))=(ΔHr_(J/mol))-(ΔSr_(J/(mol*K)))·(Teq_K)' "
    "  '(ΔHr_(J/mol))=(ΔSr_(J/(mol*K)))·(Tsp_K)' "
    "}",
    "Chemistry/Acids & Bases", nullptr,
    "pH & pOH",  "{ "
    "  '(cH3O_(mol/l))=(1_(mol/l))·10^(-pH)' "
    "  '(cOH_(mol/l))=(1_(mol/l))·10^(-pOH)' "
    "  'pH+pOH=ⒸpKwH2O' "
    "}",
    // Ka·(Ca-h)=h², the quadratic form; the water is neglected
    "Weak Acid",  "{ "
    "  'Ka=10^(-pKa)' "
    "  'Ka·(1_(mol/l))·((Ca_(mol/l))-(cH3O_(mol/l)))=(cH3O_(mol/l))²' "
    "  '(cH3O_(mol/l))=(1_(mol/l))·10^(-pH)' "
    "}",
    "Weak Base",  "{ "
    "  'Kb=10^(-pKb)' "
    "  'Kb·(1_(mol/l))·((Cb_(mol/l))-(cOH_(mol/l)))=(cOH_(mol/l))²' "
    "  '(cOH_(mol/l))=(1_(mol/l))·10^(-pOH)' "
    "  'pH=ⒸpKwH2O-pOH' "
    "}",
    "Percent Ionization",  "{ "
    "  '(cH3O_(mol/l))=(1_(mol/l))·10^(-pH)' "
    "  'PIon=100·(cH3O_(mol/l))/(Ca_(mol/l))' "
    "}",
    "Conjugate Pair",  "{ "
    "  'Ka=10^(-pKa)' "
    "  'Kb=10^(-pKb)' "
    "  'pKa+pKb=ⒸpKwH2O' "
    "}",
    "Buffer",  "{ "
    "  'Ka=10^(-pKa)' "
    "  '(Cacid_(mol/l))=(nacid_mol)/(Vsn_l)' "
    "  '(Cbase_(mol/l))=(nbase_mol)/(Vsn_l)' "
    "  '(Cbase_(mol/l))=(Cacid_(mol/l))·10^(pH-pKa)' "
    "}",
    "Buffer Capacity",  "{ "
    "  'Ka=10^(-pKa)' "
    "  '(βbuf_(mol/l))=LN(10)·((1_(mol/l))·10^(pH-ⒸpKwH2O)+(1_(mol/l))·10^(-pH)+(Cbuf_(mol/l))·Ka·10^(-pH)/(Ka+10^(-pH))^2)' "
    "}",
    "Chemistry/Polyprotic Acids", nullptr,
    "Diprotic Acid",  "{ "
    "  'Ka1=10^(-pKa1)' "
    "  'Ka2=10^(-pKa2)' "
    "  '(1_(mol/l))·10^(-pH)=(Cpa_(mol/l))·(Ka1·10^(-pH)+2·Ka1·Ka2)/(10^(-2·pH)+Ka1·10^(-pH)+Ka1·Ka2)+(1_(mol/l))·10^(pH-ⒸpKwH2O)' "
    "  'fp0=10^(-2·pH)/(10^(-2·pH)+Ka1·10^(-pH)+Ka1·Ka2)' "
    "  'fp1=Ka1·10^(-pH)/(10^(-2·pH)+Ka1·10^(-pH)+Ka1·Ka2)' "
    "  'fp2=Ka1·Ka2/(10^(-2·pH)+Ka1·10^(-pH)+Ka1·Ka2)' "
    "}",
    "Triprotic Acid",  "{ "
    "  'Ka1=10^(-pKa1)' "
    "  'Ka2=10^(-pKa2)' "
    "  'Ka3=10^(-pKa3)' "
    "  '(1_(mol/l))·10^(-pH)=(Cpa_(mol/l))·(Ka1·10^(-2·pH)+2·Ka1·Ka2·10^(-pH)+3·Ka1·Ka2·Ka3)/(10^(-3·pH)+Ka1·10^(-2·pH)+Ka1·Ka2·10^(-pH)+Ka1·Ka2·Ka3)+(1_(mol/l))·10^(pH-ⒸpKwH2O)' "
    "  'fp0=10^(-3·pH)/(10^(-3·pH)+Ka1·10^(-2·pH)+Ka1·Ka2·10^(-pH)+Ka1·Ka2·Ka3)' "
    "  'fp1=Ka1·10^(-2·pH)/(10^(-3·pH)+Ka1·10^(-2·pH)+Ka1·Ka2·10^(-pH)+Ka1·Ka2·Ka3)' "
    "  'fp2=Ka1·Ka2·10^(-pH)/(10^(-3·pH)+Ka1·10^(-2·pH)+Ka1·Ka2·10^(-pH)+Ka1·Ka2·Ka3)' "
    "  'fp3=Ka1·Ka2·Ka3/(10^(-3·pH)+Ka1·10^(-2·pH)+Ka1·Ka2·10^(-pH)+Ka1·Ka2·Ka3)' "
    "}",
    "Chemistry/Titrations", nullptr,
    // Balance of the charges, with the ions of the water: one equation
    // from the start of the titration to beyond the equivalence point
    "Strong Acid Titration",  "{ "
    "  '(Veq_ml)=(Cta_(mol/l))·(Vta_ml)/(Ctb_(mol/l))' "
    "  '(1_(mol/l))·10^(-pH)+(Ctb_(mol/l))·(Vtb_ml)/((Vta_ml)+(Vtb_ml))=(Cta_(mol/l))·(Vta_ml)/((Vta_ml)+(Vtb_ml))+(1_(mol/l))·10^(pH-ⒸpKwH2O)' "
    "}",
    "Weak Acid Titration",  "{ "
    "  'Ka=10^(-pKa)' "
    "  '(Veq_ml)=(Cta_(mol/l))·(Vta_ml)/(Ctb_(mol/l))' "
    "  '(1_(mol/l))·10^(-pH)+(Ctb_(mol/l))·(Vtb_ml)/((Vta_ml)+(Vtb_ml))=(Cta_(mol/l))·(Vta_ml)/((Vta_ml)+(Vtb_ml))·Ka/(Ka+10^(-pH))+(1_(mol/l))·10^(pH-ⒸpKwH2O)' "
    "}",
    "Chemistry/Solubility", nullptr,
    "Molar Solubility",  "{ "
    "  'Ksp=(νM·(ssol_(mol/l))/(1_(mol/l)))^νM·(νX·(ssol_(mol/l))/(1_(mol/l)))^νX' "
    "  '(Sg_(g/l))=(ssol_(mol/l))·(MMsl_(g/mol))' "
    "}",
    "Common Ion Effect",  "{ "
    "  'Ksp=((νM·(ssol_(mol/l))+(cM0_(mol/l)))/(1_(mol/l)))^νM·((νX·(ssol_(mol/l))+(cX0_(mol/l)))/(1_(mol/l)))^νX' "
    "}",
    "Precipitation",  "{ "
    "  '(cMi_(mol/l))=(cMs_(mol/l))·(VMs_ml)/((VMs_ml)+(VXs_ml))' "
    "  '(cXi_(mol/l))=(cXs_(mol/l))·(VXs_ml)/((VMs_ml)+(VXs_ml))' "
    "  'Qsp=((cMi_(mol/l))/(1_(mol/l)))^νM·((cXi_(mol/l))/(1_(mol/l)))^νX' "
    "  'SIp=LOG(Qsp/Ksp)' "
    "}",
    "Chemistry/Electrochemistry", nullptr,
    "Cell Potential",  "{ "
    "  '(Ecl0_V)=(Ecat0_V)-(Eano0_V)' "
    "  '(ΔG0_(J/mol))=-nel·ⒸF·(Ecl0_V)' "
    "  'Keq=EXP(nel·ⒸF·(Ecl0_V)/(ⒸR·(Teq_K)))' "
    "}",
    "Nernst Equation",  "{ "
    "  'Qr=EXP(nel·ⒸF·((Ecl0_V)-(Ecl_V))/(ⒸR·(Teq_K)))' "
    "}",
    "Electrolysis",  "{ "
    "  '(Qel_C)=(Iel_A)·(tel_s)' "
    "  '(nelm_mol)=(Qel_C)/ⒸF' "
    "  '(mdep_g)=(nelm_mol)/zel·(MMsl_(g/mol))' "
    "}",
    "Molar Conductivity",  "{ "
    "  '(Λmc_(S*cm^2/mol))=(κel_(S/cm))/(Csl_(mol/l))' "
    "  '(Λmc_(S*cm^2/mol))=(Λm0_(S*cm^2/mol))-(Kkr_(S*cm^2/mol))·√((Csl_(mol/l))/(1_(mol/l)))' "
    "}",
    "Chemistry/Gas Mixtures", nullptr,
    "Dalton’s Law",  "{ "
    "  '(ngt_mol)=(ng1_mol)+(ng2_mol)+(ng3_mol)' "
    "  '(Ptot_kPa)·(Vg_l)=(ngt_mol)·ⒸR·(Tg_K)' "
    "  'xg1=(ng1_mol)/(ngt_mol)' "
    "  'xg2=(ng2_mol)/(ngt_mol)' "
    "  '(Pg1_kPa)=xg1·(Ptot_kPa)' "
    "  '(Pg2_kPa)=xg2·(Ptot_kPa)' "
    "}",
    "Graham’s Law",  "{ "
    "  'rg1·√((MMg1_(g/mol))/(MMg2_(g/mol)))=rg2' "
    "}",
    "Henry’s Law",  "{ "
    "  '(Cg_(mol/l))=(kHen_(mol/(l*kPa)))·(Pg_kPa)' "
    "}",
    "Chemistry/Spectrophotometry", nullptr,
    "Beer Lambert Law",  "{ "
    "  'Absb=(εm_(l/(mol*cm)))·(lp_cm)·(Csl_(mol/l))' "
    "  'Tsm=10^(-Absb)' "
    "}",

    "Finance", nullptr,
    "TVMBeg", "'(1+I%Yr/(100*PYr))*(100*PYr)/I%Yr*Pmt*(1-(1+I%Yr/(100*PYr))^(-n))+FV*(1+I%Yr/(100*PYr))^(-n)+PV'",
    "TVMEnd", "'(100*PYr)/I%Yr*Pmt*(1-(1+I%Yr/(100*PYr))^(-n))+FV*(1+I%Yr/(100*PYr))^(-n)+PV'",

    // ------------------------------------------------------------------------
    "Rocketry", nullptr,
    // ------------------------------------------------------------------------
    //T#*: 34 simulations (ROOT), 140 equations, 111 variables, 16 figures
    //1a.
    "Thrust",  "{ "
    "  'Fnet=(Q_kg/s)·(Ve_m/s)+((Pe_kPa)-(Pa_kPa))·(Ae_m↑2)' "
    "}",
    //1b.
    "Rocket ΔV",  "{ "
    "  'ΔV=(Ve_m/s)·ln((Mo_kg)/((Mo_kg)-(Q_kg/s)·(Δt_s)))' "
    "}",
    //2.
    "Tsiolkovsky & Propellant Mass",  "{ "
    "  'Mf=(Mo_kg)·exp(-(ΔV_m/s)/(C_m/s))' "
    "  'Mp=(Mo_kg)-(Mf_kg)' "
    "}",
    //3.
    "Burn Duration",  "{ "
    "  'ΔV=(C_m/s)·ln((Mo_kg)/((Mo_kg)-(Q_kg/s)·(Δt_s)))' "
    "  'ΔV=(Vf_m/s)-(Vi_m/s)' "
    "}",
    //4.
    "Rocket Engine Exhaust Velocity",  "{ "
    "  'Ve=SQRT((2·k/(k-1))·(ⒸR·(Tc_K)/(M_(g/mol)))·(1-((Pe_atm)/(Pc_atm))↑((k-1)/k)))' "
    "}",
    //5.
    "Rocket Engine Specific Impulse",  "{ "
    "  'Isp=(Fnet_N)/((Q_kg/s)·Ⓒg)' "
    "}",
    //6.
    "Exhaust Nozzle Throat Parameters",  "{ "
    "  'Pt=(Pc_MPa)·(1+(k-1)/2)↑(-k/(k-1))' "
    "  'Tt=(Tc_K)/(1+(k-1)/2)' "
    "  'At=((Q_kg/s)/(Pt_MPa))·SQRT((ⒸR·(Tt_K))/((M_(g/mol))·k))' "
    "}",
    //7.
    "Exhaust Nozzle Characteristic Velocity",  "{ "
    "  'Pt=(Pc_MPa)·(1+(k-1)/2)↑(-k/(k-1))' "
    "  'Tt=(Tc_K)/(1+(k-1)/2)' "
    "  'At=((Q_kg/s)/(Pt_MPa))·SQRT((ⒸR·(Tt_K))/((M_(g/mol))·k))' "
    "  'Cstar=(Pc_MPa)·(At_m↑2)/(Q_kg/s)' "
    "}",
    //8.
    "Nozzle Mach number & Optimal Exit Area",  "{ "
    "  'Nm=SQRT((2/(k-1))·(((Pc_MPa)/(Pe_MPa))↑((k-1)/k)-1))' "
    "  'Ae=((At_m↑2)/Nm)·((1+(k-1)/2·Nm↑2)/((k+1)/2))↑((k+1)/(2·(k-1)))' "
    "  'AeAt=(Ae_m↑2)/(At_m↑2)' "
    "  'Pe=Pa_MPa' "
    "}",
    //9.
    "Optimised Third Stage Rocket Nozzle",  "{ "
    "  'Nm=SQRT((2/(k-1))·(((Pc_MPa)/(Pe_MPa))↑((k-1)/k)-1))' "
    "  'Ae=((At_m↑2)/Nm)·((1+(k-1)/2·Nm↑2)/((k+1)/2))↑((k+1)/(2·(k-1)))' "
    "  'AeAt=(Ae_m↑2)/(At_m↑2)' "
    "  'Pa=ⓁP♁StdAtm(H_m)' "
    "  'Pe=Pa_MPa' "
    "}",
    //10.
    "Optimised First Stage Rocket Nozzle",  "{ "
    "  'Nm=SQRT((2/(k-1))·(((Pc_MPa)/(Pe_MPa))↑((k-1)/k)-1))' "
    "  'Ae=((At_m↑2)/Nm)·((1+(k-1)/2·Nm↑2)/((k+1)/2))↑((k+1)/(2·(k-1)))' "
    "  'AeAt=(Ae_m↑2)/(At_m↑2)' "
    "  'Pa=ⓁP♁StdAtm(H_m)' "
    "  'Pe=Pa_MPa' "
    "}",
    //11.
    "Optimised Second Stage Rocket Nozzle",  "{ "
    "  'Nm=SQRT((2/(k-1))·(((Pc_MPa)/(Pe_MPa))↑((k-1)/k)-1))' "
    "  'Ae=((At_m↑2)/Nm)·((1+(k-1)/2·Nm↑2)/((k+1)/2))↑((k+1)/(2·(k-1)))' "
    "  'AeAt=(Ae_m↑2)/(At_m↑2)' "
    "  'Pa=ⓁP♁StdAtm(H_m)' "
    "  'Pe=Pa_MPa' "
    "}",
    //12.
    "Unrealistic Nozzle Optimised for Mars",  "{ "
    "  'Nm=SQRT((2/(k-1))·(((Pc_MPa)/(Pe_MPa))↑((k-1)/k)-1))' "
    "  'Ae=((At_m↑2)/Nm)·((1+(k-1)/2·Nm↑2)/((k+1)/2))↑((k+1)/(2·(k-1)))' "
    "  'AeAt=(Ae_m↑2)/(At_m↑2)' "
    "  'Pa=ⓁP♂DayAtm(H_m)' "
    "  'Pe=Pa_MPa' "
    "}",
    //13.
    "Mars Day Time Optimized Nozzle",  "{ "
    "  'Nm=SQRT((2/(k-1))·(((Pc_MPa)/(Pe_MPa))↑((k-1)/k)-1))' "
    "  'Ae=((At_m↑2)/Nm)·((1+(k-1)/2·Nm↑2)/((k+1)/2))↑((k+1)/(2·(k-1)))' "
    "  'AeAt=(Ae_m↑2)/(At_m↑2)' "
    "  'Pa=ⓁP♂DayAtm(H_m)' "
    "  'Pe=Pa_MPa' "
    "}",
    //14.
    "Mars Night Time Optimized Nozzle",  "{ "
    "  'Nm=SQRT((2/(k-1))·(((Pc_MPa)/(Pe_MPa))↑((k-1)/k)-1))' "
    "  'Ae=((At_m↑2)/Nm)·((1+(k-1)/2·Nm↑2)/((k+1)/2))↑((k+1)/(2·(k-1)))' "
    "  'AeAt=(Ae_m↑2)/(At_m↑2)' "
    "  'Pa=ⓁP♂NightAtm(H_m)' "
    "  'Pe=Pa_MPa' "
    "}",
    //15.
    "Venus First stage Optimized Nozzle",  "{ "
    "  'Nm=SQRT((2/(k-1))·(((Pc_MPa)/(Pe_MPa))↑((k-1)/k)-1))' "
    "  'Ae=((At_m↑2)/Nm)·((1+(k-1)/2·Nm↑2)/((k+1)/2))↑((k+1)/(2·(k-1)))' "
    "  'AeAt=(Ae_m↑2)/(At_m↑2)' "
    "  'Pa=ⓁP♀Atm(H_m)' "
    "  'Pe=Pa_MPa' "
    "}",
    //16.
    "Venus Second Stage Optimized Nozzle",  "{ "
    "  'Nm=SQRT((2/(k-1))·(((Pc_MPa)/(Pe_MPa))↑((k-1)/k)-1))' "
    "  'Ae=((At_m↑2)/Nm)·((1+(k-1)/2·Nm↑2)/((k+1)/2))↑((k+1)/(2·(k-1)))' "
    "  'AeAt=(Ae_m↑2)/(At_m↑2)' "
    "  'Pa=ⓁP♀Atm(H_m)' "
    "  'Pe=Pa_MPa' "
    "}",
    //17.
    "Properly Adapted Conic Nozzle",  "{ "
    "  'Pt=(Pc_MPa)·(1+(k-1)/2)↑(-k/(k-1))' "
    "  'Tt=(Tc_K)/(1+(k-1)/2)' "
    "  'At=((Q_kg/s)/(Pt_MPa))·SQRT((ⒸR·(Tt_K))/((M_(g/mol))·k))' "
    "  'Nm=SQRT((2/(k-1))·(((Pc_MPa)/(Pe_MPa))↑((k-1)/k)-1))' "
    "  'Ae=((At_m↑2)/Nm)·((1+(k-1)/2·Nm↑2)/((k+1)/2))↑((k+1)/(2·(k-1)))' "
    "  'Ve=SQRT((2·k/(k-1))·(ⒸR·(Tc_K)/(M_(g/mol)))·(1-((Pe_MPa)/(Pc_MPa))↑((k-1)/k)))' "
    "  'Fnet=(Q_kg/s)·(Ve_m/s)+((Pe_MPa)-(Pa_MPa))·(Ae_m↑2)' "
    "}",
    //18.
    "Under Extended Conic Nozzle",  "{ "
    "  'Pt=(Pc_MPa)·(1+(k-1)/2)↑(-k/(k-1))' "
    "  'Tt=(Tc_K)/(1+(k-1)/2)' "
    "  'At=((Q_kg/s)/(Pt_MPa))·SQRT((ⒸR·(Tt_K))/((M_(g/mol))·k))' "
    "  'Nm=SQRT((2/(k-1))·(((Pc_MPa)/(Pe_MPa))↑((k-1)/k)-1))' "
    "  'Ae=((At_m↑2)/Nm)·((1+(k-1)/2·Nm↑2)/((k+1)/2))↑((k+1)/(2·(k-1)))' "
    "  'Ve=SQRT((2·k/(k-1))·(ⒸR·(Tc_K)/(M_(g/mol)))·(1-((Pe_MPa)/(Pc_MPa))↑((k-1)/k)))' "
    "  'Fnet=(Q_kg/s)·(Ve_m/s)+((Pe_MPa)-(Pa_MPa))·(Ae_m↑2)' "
    "}",
    //19.
    "Over Extended Conic Nozzle",  "{ "
    "  'Pt=(Pc_MPa)·(1+(k-1)/2)↑(-k/(k-1))' "
    "  'Tt=(Tc_K)/(1+(k-1)/2)' "
    "  'At=((Q_kg/s)/(Pt_MPa))·SQRT((ⒸR·(Tt_K))/((M_(g/mol))·k))' "
    "  'Nm=SQRT((2/(k-1))·(((Pc_MPa)/(Pe_MPa))↑((k-1)/k)-1))' "
    "  'Ae=((At_m↑2)/Nm)·((1+(k-1)/2·Nm↑2)/((k+1)/2))↑((k+1)/(2·(k-1)))' "
    "  'Ve=SQRT((2·k/(k-1))·(ⒸR·(Tc_K)/(M_(g/mol)))·(1-((Pe_MPa)/(Pc_MPa))↑((k-1)/k)))' "
    "  'Fnet=(Q_kg/s)·(Ve_m/s)+((Pe_MPa)-(Pa_MPa))·(Ae_m↑2)' "
    "}",
    //20.
    "Characteristic Nozzle Geometry",  "{ "
    "  'Dt=2·SQRT((At_cm↑2)/Ⓒπ)' "
    "  'Vc=(At_cm↑2)·(Lstar_cm)' "
    "  'Lc=(1_cm)·(exp(0.029·(ln((Dt_cm)/(1_cm)))²+0.47·ln((Dt_cm)/(1_cm))+1.94))' "
    "  'Dc=SQRT(((Dt_m)³+24/Ⓒπ·tan(θ_°)·(Vc_cm³))/((Dc_m)+6·tan(θ_°)·(Lc_cm)))' "
    "  'Ac=Ⓒπ·((Dc_cm)/2)↑2' "
    "  'CtnRatio=(Ac_cm²)/(At_cm²)' "
    "}",
    //21.
    "Solid Rocket Burn Rate",  "{ "
    "  'Ab=Ⓒπ·(L_m)·(D_m)' "
    "  'r=(1_mm/s)·a·((Pc_Pa)/(1_Pa))↑n' "
    "  'Qs=(ρp_g/ml)·(Ab_m²)·(r_mm/s)' "
    "}",
    //22.
    "Solid Rocket Propellant Ideal Density",  "{ "
    "  'ρp=1/(wAl/(ρAl_g/ml)+wAP/(ρAP_g/ml)+wHTPB/(ρHTPB_g/ml))' "
    "}",
    //23.
    "Multi Stages Rocket ΔV",  "{ "
    "  'C1=(Isp1_s)·Ⓒg' "
    "  'C2=(Isp2_s)·Ⓒg' "
    "  'Mo1=Mp1_kg+Md1_kg+Mp2_kg+Md2_kg+Mpl_kg' "
    "  'Mf1=Md1_kg+Mp2_kg+Md2_kg+Mpl_kg' "
    "  'Mo2=Mp2_kg+Md2_kg+Mpl_kg' "
    "  'Mf2=Md2_kg+Mpl_kg' "
    "  'Mo=Mo1_kg+Mo2_kg' "
    "  'MplMo=(Mpl_kg)/(Mo_kg)' "
    "  'ΔV1=(C1_m/s)·ln((Mo1_kg)/(Mf1_kg))' "
    "  'ΔV2=(C2_m/s)·ln((Mo2_kg)/(Mf2_kg))' "
    "  'ΔVtot=ΔV1_m/s+ΔV2_m/s' "
    "}",

// --- Complementary 9 (R25–R33) ---
    //A-1.
    "Conical Nozzle Divergence Loss",  "{ "
    "  'λ=(1+cos(α_°))/2' "
    "  'Fnet=λ·(Q_kg/s)·(Ve_m/s)+((Pe_MPa)-(Pa_MPa))·(Ae_m↑2)' "
    "}",
    //A-2.
    "Bell Nozzle Contour",  "{ "
    "  'At=Ⓒπ·(Rt_cm)↑2' "
    "  'Ae=ε·(At_cm↑2)' "
    "  'Rex=SQRT((Ae_cm↑2)/Ⓒπ)' "
    "  'Rarc=0.382·(Rt_cm)' "
    "  'Lnz=Li·(SQRT(ε)-1)·(Rt_cm)/tan(15_°)' "
    "}",
    //A-3.
    "Combustion Chamber Stay Time",  "{ "
    "  'V=ⒸR·(Tc_K)/((Pc_Pa)·(M_(g/mol)))' "
    "  'Vc=(Lstar_m)·(At_m↑2)' "
    "  'ts=(Vc_m↑3)/((V_m↑3/kg)·(Q_kg/s))' "
    "}",
    //B-1.
    "Thrust Coefficient",  "{ "
    "  'Cfx=SQRT((2·k↑2/(k-1))·(2/(k+1))↑((k+1)/(k-1))·(1-((Pe_MPa)/(Pc_MPa))↑((k-1)/k)))+((Pe_MPa)-(Pa_MPa))/(Pc_MPa)·(Ae_m↑2)/(At_m↑2)' "
    "  'Cstar=(Pc_MPa)·(At_m↑2)/(Q_kg/s)' "
    "  'Isp=(Pc_MPa)·(At_m↑2)/((Q_kg/s)·Ⓒg)·Cfx' "
    "  'Fnet=(Pc_MPa)·(At_m↑2)·Cfx' "
    "}",
    //B-2.
    "Total Impulse",  "{ "
    "  'It=(Isp_s)·Ⓒg·(Mp_kg)' "
    "  'Fnet=(It_N·s)/(Δt_s)' "
    "}",
    //B-3.
    "Vertical Ascent with Gravity Loss",  "{ "
    "  'C=(Isp_s)·Ⓒg' "
    "  'Mf=(Mo_kg)-(Mp_kg)' "
    "  'Δt=(Mp_kg)/(Q_kg/s)' "
    "  'Vbo=(C_m/s)·ln((Mo_kg)/(Mf_kg))-Ⓒg·(Δt_s)' "
    "}",
    //B-4.
    "Optimal Staging",  "{ "
    "  'C=(Isp_s)·Ⓒg' "
    "  'ΔV1=(ΔVtot_m/s)/n' "
    "  'MR=exp((ΔV1_m/s)/(C_m/s))' "
    "}",
    //C-1.
    "Sea level vs Vacuum Thrust",  "{ "
    "  'Fsl=(Q_kg/s)·(Ve_m/s)+((Pe_MPa)-(Pa_MPa))·(Ae_m↑2)' "
    "  'Fvac=(Q_kg/s)·(Ve_m/s)+(Pe_MPa)·(Ae_m↑2)' "
    "  'ΔF=(Pa_MPa)·(Ae_m↑2)' "
    "}",
    //C-2.  (Earth shown; swap ⒸGM♁/ⒸReq♁ → ♂ or ♀ for Mars/Venus)
    "Multi Planet Launch ΔV",  "{ "
    "  'rorb=(ⒸReq♁)+(horb_km)' "
    "  'Vcirc=SQRT(ⒸGM♁/(rorb_km))' "
    "  'Vesc=SQRT(2·ⒸGM♁/(rorb_km))' "
    "  'gsurf=ⒸGM♁/(ⒸReq♁)↑2' "
    "}",
    //C-3.  (ogive nose shown; for a conical nose use 'XN=0.666·(LNose_mm)')
    "Barrowman Method",  "{ "
    "  'XN=0.466·(LNose_mm)' "
    "  'CNN=2' "
    "  'CNT=2·(((dR_mm)/(dN_mm))↑2-((dF_mm)/(dN_mm))↑2)' "
    "  'XT=(XP_mm)+(LT_mm)/3·(1+(1-(dF_mm)/(dR_mm))/(1-((dF_mm)/(dR_mm))↑2))' "
    "  'CNF=(1+(RB_mm)/((SFs_mm)+(RB_mm)))·(4·NF·((SFs_mm)/(dN_mm))↑2/(1+SQRT(1+(2·(LF_mm)/((CR_mm)+(CT_mm)))↑2)))' "
    "  'XF=(XB_mm)+(XR_mm)/3·((CR_mm)+2·(CT_mm))/((CR_mm)+(CT_mm))+1/6·((CR_mm)+(CT_mm)-(CR_mm)·(CT_mm)/((CR_mm)+(CT_mm)))' "
    "  'CNR=CNN+CNT+CNF' "
    "  'XCP=(CNN·(XN_mm)+CNT·(XT_mm)+CNF·(XF_mm))/CNR' "
    "}",
    "Astronautics", nullptr,
    "Astronautics/Geocentric", nullptr,
    "Astronautics/Geocentric/Stationary", nullptr,
    // ------------------------------------------------------------------------

    // ------------------------------------------------------------------------
    // ------------------------------------------------------------------------
    //1.
    "Circular Orbit",  "{ "
    "  'v=SQRT(ⒸGM♁/((ⒸReq♁)+(H_km)))' "
    "  'P=2·Ⓒπ·SQRT(((ⒸReq♁)+(H_km))↑3/ⒸGM♁)' "
    "}",
    //2.
    "Geosynchronous Orbit",  "{ "
    "  'r=(ⒸGM♁·(P_s)↑2/(4·Ⓒπ↑2))↑(1/3)' "
    "  'H=(r_km)-(ⒸReq♁)' "
    "  'v=SQRT(ⒸGM♁/(r_km))' "
    "}",
    //3.
    "Elliptic Orbit Velocities",  "{ "
    "  'Rp=(ⒸReq♁)+(Hp_km)' "
    "  'Ra=(ⒸReq♁)+(Ha_km)' "
    "  'Vp=SQRT(2·ⒸGM♁·(Ra_km)/((Rp_km)·((Ra_km)+(Rp_km))))' "
    "  'Va=SQRT(2·ⒸGM♁·(Rp_km)/((Ra_km)·((Ra_km)+(Rp_km))))' "
    "}",
    //4.
    "Elliptic Orbit from Perigee State",  "{ "
    "  'Rp=(ⒸReq♁)+(Hp_km)' "
    "  'Vc=SQRT(ⒸGM♁/(Rp_km))' "
    "  'a=ⒸGM♁/(2·(Vc_m/s)↑2-(Vp_m/s)↑2)' "
    "  'Ra=2·(a_km)-(Rp_km)' "
    "  'Ha=(Ra_km)-(ⒸReq♁)' "
    "  'ecc=((Ra_km)-(Rp_km))/((Ra_km)+(Rp_km))' "
    "}",
    //5.
    "Elliptic Orbit Apsides",  "{ "
    "  'Rp=(a_km)·(1-ecc)' "
    "  'Ra=(a_km)·(1+ecc)' "
    "  'Hp=(Rp_km)-(ⒸReq♁)' "
    "  'Ha=(Ra_km)-(ⒸReq♁)' "
    "}",
    //6.
    "Escape Velocity",  "{ "
    "  'Vesc=SQRT(2·ⒸGM♁/((ⒸReq♁)+(H_km)))' "
    "}",
    //7.
    "Earth’s Sphere Of Influence",  "{ "
    "  'Rsoi=(Ⓒa♁)·(ⒸGMs♁/ⒸGM☉)↑(2/5)' "
    "}",

    //8.
    "Launch to Orbit",  "{ "
    "  'r1=(ⒸReq♁)+(H1_km)' "
    "  'Vc1=SQRT(ⒸGM♁/(r1_km))' "
    "  'C=2·((Vc1_m/s)/(v1_m/s))↑2' "
    "  'Rp=(r1_km)·(-C+SQRT(C↑2-4·(1-C)·(-sin(zen_°)↑2)))/(2·(1-C))' "
    "  'Ra=(r1_km)·(-C-SQRT(C↑2-4·(1-C)·(-sin(zen_°)↑2)))/(2·(1-C))' "
    "  'Hp=(Rp_km)-(ⒸReq♁)' "
    "  'Ha=(Ra_km)-(ⒸReq♁)' "
    "  'a=(r1_km)/(2-2/C)' "
    "  'ecc=SQRT((2/C-1)↑2·sin(zen_°)↑2+cos(zen_°)↑2)' "
    "  'ν=atan((2/C)·sin(zen_°)·cos(zen_°)/((2/C)·sin(zen_°)↑2-1))' "
    "}",

    //9.
    "Orbit Orientation",  "{ "
    "  'inc=acos(cos(lat_°)·sin(Az_°))' "
    "  'argLat=atan(tan(lat_°)/cos(Az_°))' "
    "  'ω=atan(tan(lat_°)/cos(Az_°))-(ν_°)' "
    "  'dlon=atan(sin(lat_°)·tan(Az_°))' "
    "  'lonAN=(lon2_°)-atan(sin(lat_°)·tan(Az_°))' "
    "  'Ω=Ⓛθs(JDbo;lonAN)' "
    "}",

    //10.
    "Time in Elliptic 1",  "{ "
    "  'Ea0=acos((ecc+cos(ν0_°))/(1+ecc·cos(ν0_°)))' "
    "  'Ea=acos((ecc+cos(ν_°))/(1+ecc·cos(ν_°)))' "
    "  'M0=(Ea0_°)-ecc·(180_°)/→Num(Ⓒπ)·sin(Ea0_°)' "
    "  'M=(Ea_°)-ecc·(180_°)/→Num(Ⓒπ)·sin(Ea_°)' "
    "  'P=2·Ⓒπ·SQRT((a_km)↑3/ⒸGM♁)' "
    "  'Δt=((M_°)-(M0_°))/(360_°)·(P_s)' "
    "}",
    //11.
    "Time in Elliptic 2",  "{ "
    "  'Ea0=acos((ecc+cos(ν0_°))/(1+ecc·cos(ν0_°)))' "
    "  'M0=(Ea0_°)-ecc·(180_°)/→Num(Ⓒπ)·sin(Ea0_°)' "
    "  'P=2·Ⓒπ·SQRT((a_km)↑3/ⒸGM♁)' "
    "  'M=(M0_°)+((Δt_s)/(P_s))·(360_°)' "
    "  'Ea=(M_°)+ecc·(180_°)/→Num(Ⓒπ)·sin(Ea_°)' "
    "  'ν=2·arg(→Polar(ℝ→ℂ(√(1-ecc)·cos((Ea_°)/2);√(1+ecc)·sin((Ea_°)/2))))' "
    "}",
    //12.
    "Elliptic Position",  "{ "
    "  'r=(a_km)·(1-ecc↑2)/(1+ecc·cos(ν_°))' "
    "  'fpa=atan(ecc·sin(ν_°)/(1+ecc·cos(ν_°)))' "
    "  'v=SQRT(ⒸGM♁·(2/(r_km)-1/(a_km)))' "
    "}",

    //13.
    "Luni Solar Perturbations",  "{ "
    "  'dΩM=-0.00338·cos(inc_°)/n·(1_°/d)' "
    "  'dΩS=-0.00154·cos(inc_°)/n·(1_°/d)' "
    "  'dωM=0.00169·(4-5·sin(inc_°)↑2)/n·(1_°/d)' "
    "  'dωS=0.00077·(4-5·sin(inc_°)↑2)/n·(1_°/d)' "
    "}",
    //14.
    "J2 Perturbations",  "{ "
    "  'dΩJ2=-2.06474E14·((a_km)/(1_km))↑(-7/2)·cos(inc_°)·(1-ecc↑2)↑(-2)·(1_°/d)' "
    "  'dωJ2=1.03237E14·((a_km)/(1_km))↑(-7/2)·(4-5·sin(inc_°)↑2)·(1-ecc↑2)↑(-2)·(1_°/d)' "
    "}",
    //15.
    "Atmospheric Drag",  "{ "
    "  'a=(ⒸReq♁)+(H_km)' "
    "  'v=SQRT(ⒸGM♁/(a_km))' "
    "  'Δa=-2·Ⓒπ·Cd·(Ad_m↑2)·(ρa_kg/m³)·(a_km)↑2/(msat_kg)' "
    "  'ΔP=-6·Ⓒπ↑2·Cd·(Ad_m↑2)·(ρa_kg/m³)·(a_km)↑2/((msat_kg)·(v_m/s))' "
    "  'Δv=Ⓒπ·Cd·(Ad_m↑2)·(ρa_kg/m³)·(a_km)·(v_m/s)/(msat_kg)' "
    "  'Life=-(Hs_km)/(Δa_m)' "
    "}",

    // ------------------------------------------------------------------------
    "Astronautics/Geocentric/Trajectory", nullptr,
    // ------------------------------------------------------------------------

    // ------------------------------------------------------------------------
    // ------------------------------------------------------------------------
    //16.
    "Hohmann Transfer",  "{ "
    "  'rA=(ⒸReq♁)+(HA_km)' "
    "  'rB=(ⒸReq♁)+(HB_km)' "
    "  'atx=((rA_km)+(rB_km))/2' "
    "  'ViA=SQRT(ⒸGM♁/(rA_km))' "
    "  'VfB=SQRT(ⒸGM♁/(rB_km))' "
    "  'VtxA=SQRT(ⒸGM♁·(2/(rA_km)-1/(atx_km)))' "
    "  'VtxB=SQRT(ⒸGM♁·(2/(rB_km)-1/(atx_km)))' "
    "  'ΔVA=(VtxA_m/s)-(ViA_m/s)' "
    "  'ΔVB=(VfB_m/s)-(VtxB_m/s)' "
    "  'ΔVT=(ΔVA_m/s)+(ΔVB_m/s)' "
    "}",
    //17.
    "One Tangent Burn",  "{ "
    "  'rA=(ⒸReq♁)+(HA_km)' "
    "  'rB=(ⒸReq♁)+(HB_km)' "
    "  'ecc=1-(rA_km)/(atx_km)' "
    "  'ν=acos(((atx_km)·(1-ecc↑2)/(rB_km)-1)/ecc)' "
    "  'fpa=atan(ecc·sin(ν_°)/(1+ecc·cos(ν_°)))' "
    "  'ViA=SQRT(ⒸGM♁/(rA_km))' "
    "  'VfB=SQRT(ⒸGM♁/(rB_km))' "
    "  'VtxA=SQRT(ⒸGM♁·(2/(rA_km)-1/(atx_km)))' "
    "  'VtxB=SQRT(ⒸGM♁·(2/(rB_km)-1/(atx_km)))' "
    "  'ΔVA=(VtxA_m/s)-(ViA_m/s)' "
    "  'ΔVB=SQRT((VtxB_m/s)↑2+(VfB_m/s)↑2-2·(VtxB_m/s)·(VfB_m/s)·cos(fpa_°))' "
    "  'ΔVT=(ΔVA_m/s)+(ΔVB_m/s)' "
    "  'Ea=acos((ecc+cos(ν_°))/(1+ecc·cos(ν_°)))' "
    "  'M=(Ea_°)-ecc·(180_°)/→Num(Ⓒπ)·sin(Ea_°)' "
    "  'P=2·Ⓒπ·SQRT((atx_km)↑3/ⒸGM♁)' "
    "  'TOF=((M_°)/(360_°))·(P_s)' "
    "}",

    //18.
    "Simple Plane Change",  "{ "
    "  'r=(ⒸReq♁)+(H_km)' "
    "  'Vi=SQRT(ⒸGM♁/(r_km))' "
    "  'ΔV=2·(Vi_m/s)·sin((Δinc_°)/2)' "
    "}",
    //19.
    "Combined Plane Change & Hohmann",  "{ "
    "  'rA=(ⒸReq♁)+(HA_km)' "
    "  'rB=(ⒸReq♁)+(HB_km)' "
    "  'atx=((rA_km)+(rB_km))/2' "
    "  'ViA=SQRT(ⒸGM♁/(rA_km))' "
    "  'VfB=SQRT(ⒸGM♁/(rB_km))' "
    "  'VtxA=SQRT(ⒸGM♁·(2/(rA_km)-1/(atx_km)))' "
    "  'VtxB=SQRT(ⒸGM♁·(2/(rB_km)-1/(atx_km)))' "
    "  'ΔVA=(VtxA_m/s)-(ViA_m/s)' "
    "  'ΔVB=SQRT((VtxB_m/s)↑2+(VfB_m/s)↑2-2·(VtxB_m/s)·(VfB_m/s)·cos(Δinc_°))' "
    "  'ΔVT=(ΔVA_m/s)+(ΔVB_m/s)' "
    "}",
    //20.
    "Plane Change Between Orbits",  "{ "
    "  'a1=sin(inci_°)·cos(Ωi_°)' "
    "  'a2=sin(inci_°)·sin(Ωi_°)' "
    "  'a3=cos(inci_°)' "
    "  'b1=sin(incf_°)·cos(Ωf_°)' "
    "  'b2=sin(incf_°)·sin(Ωf_°)' "
    "  'b3=cos(incf_°)' "
    "  'θ=acos(a1·b1+a2·b2+a3·b3)' "
    "  'cx=a2·b3-a3·b2' "
    "  'cy=a3·b1-a1·b3' "
    "  'cz=a1·b2-a2·b1' "
    "  'latN1=atan(cz/SQRT(cx↑2+cy↑2))' "
    "  'lonN1=atan(cy/cx)+(90_°)' "
    "  'latN2=-(latN1_°)' "
    "  'lonN2=(lonN1_°)+(180_°)' "
    "}",

    //21.
    "Hyperbolic Time of Flight",  "{ "
    "  'Fh0=acosh(((ecc)+cos(ν0_°))/(1+(ecc)·cos(ν0_°)))' "
    "  'Fh=acosh(((ecc)+cos(ν_°))/(1+(ecc)·cos(ν_°)))' "
    "  'Δt=SQRT((-(a_km))↑3/ⒸGM♁)·(((ecc)·sinh(Fh)-Fh)-((ecc)·sinh(Fh0)-Fh0))' "
    "}",
    //22.
    "Hyperbolic Excess Velocity",  "{ "
    "  'r=(ⒸReq♁)+(H_km)' "
    "  'Vesc=SQRT(2·ⒸGM♁/(r_km))' "
    "  'vinf=SQRT((Vbo_m/s)↑2-(Vesc_m/s)↑2)' "
    "}",

    //23.
    "Coplanar Phasing",  "{ "
    "  'r=(ⒸReq♁)+(H_km)' "
    "  'v1=SQRT(ⒸGM♁/(r_km))' "
    "  'Ptgt=2·Ⓒπ·SQRT((r_km)↑3/ⒸGM♁)' "
    "  'Pph=(Ptgt_s)·(1-(Δθ_°)/((360_°)·Nrev))' "
    "  'aph=(ⒸGM♁·(Pph_s)↑2/(4·Ⓒπ↑2))↑(1/3)' "
    "  'va=SQRT(ⒸGM♁·(2/(r_km)-1/(aph_km)))' "
    "  'ΔV=2·((v1_m/s)-(va_m/s))' "
    "}",
    //24.
    "Controlled Deorbit",  "{ "
    "  'r1=(ⒸReq♁)+(H1_km)' "
    "  'rp=(ⒸReq♁)+(hp_km)' "
    "  'ad=((r1_km)+(rp_km))/2' "
    "  'v1=SQRT(ⒸGM♁/(r1_km))' "
    "  'vdo=SQRT(ⒸGM♁·(2/(r1_km)-1/(ad_km)))' "
    "  'ΔV=(v1_m/s)-(vdo_m/s)' "
    "}",
    //25.
    "GEO Graveyard Disposal",  "{ "
    "  'rgeo=(ⒸGM♁·(ⒸProt♁)↑2/(4·Ⓒπ↑2))↑(1/3)' "
    "  'dHmin=((235)+(1000·CR·AtoM))·(1_km)' "
    "  'rgrave=(rgeo_km)+(dHmin_km)' "
    "  'atx=((rgeo_km)+(rgrave_km))/2' "
    "  'vcg=SQRT(ⒸGM♁/(rgeo_km))' "
    "  'vp=SQRT(ⒸGM♁·(2/(rgeo_km)-1/(atx_km)))' "
    "  'vgr=SQRT(ⒸGM♁/(rgrave_km))' "
    "  'va=SQRT(ⒸGM♁·(2/(rgrave_km)-1/(atx_km)))' "
    "  'ΔV1=(vp_m/s)-(vcg_m/s)' "
    "  'ΔV2=(vgr_m/s)-(va_m/s)' "
    "  'ΔVtot=(ΔV1_m/s)+(ΔV2_m/s)' "
    "}",
    //26.
    "Translunar Injection",  "{ "
    "  'r1=(ⒸReq♁)+(Hp_km)' "
    "  'atx=((r1_km)+(dmoon_km))/2' "
    "  'v1=SQRT(ⒸGM♁/(r1_km))' "
    "  'vtli=SQRT(ⒸGM♁·(2/(r1_km)-1/(atx_km)))' "
    "  'ΔVtli=(vtli_m/s)-(v1_m/s)' "
    "  'varr=SQRT(ⒸGM♁·(2/(dmoon_km)-1/(atx_km)))' "
    "  'tof=Ⓒπ·SQRT((atx_km)↑3/ⒸGM♁)' "
    "}",

    // ------------------------------------------------------------------------
    "Astronautics/Heliocentric", nullptr,
    "Astronautics/Heliocentric/Stationary", nullptr,
    // ------------------------------------------------------------------------

    //33.
    "Sun Synchronous Orbit",  "{ "
    "  'a=(ⒸReq♁)+(H_km)' "
    "  'dΩsun=(360_°)/(365.2422_d)' "
    "  'inc=acos((dΩsun_°/d)/(-2.06474E14·((a_km)/(1_km))↑(-7/2)·(1-ecc↑2)↑(-2)·(1_°/d)))' "
    "  'P=2·Ⓒπ·SQRT((a_km)↑3/ⒸGM♁)' "
    "}",
    //34.
    "Collinear Lagrange Points",  "{ "
    "  'rapp=(Ⓒa♁)·(ⒸGMs♁/(3·ⒸGM☉))↑(1/3)' "
    "  'rL2=SQRT(ⒸGMs♁/(((Ⓒa♁)·ⒸGM☉/(ⒸGM☉+ⒸGMs♁)+(rL2_km))·(ⒸGM☉+ⒸGMs♁)/(Ⓒa♁)↑3-ⒸGM☉/((Ⓒa♁)+(rL2_km))↑2))' "
    "  'rL1=SQRT(ⒸGMs♁/(ⒸGM☉/((Ⓒa♁)-(rL1_km))↑2-((Ⓒa♁)·ⒸGM☉/(ⒸGM☉+ⒸGMs♁)-(rL1_km))·(ⒸGM☉+ⒸGMs♁)/(Ⓒa♁)↑3))' "
    "}",
    //35.
    "JWST at Sun Earth L2",  "{ "
    "  'dSunL2=(Ⓒa♁)+(rL2_km)' "
    "  'PL2=2·Ⓒπ·SQRT((Ⓒa♁)↑3/(ⒸGM☉+ⒸGMs♁))' "
    "  'VL2=2·Ⓒπ·(dSunL2_km)/(PL2_s)' "
    "}",

    // ------------------------------------------------------------------------
    "Astronautics/Heliocentric/Trajectory", nullptr,
    // ------------------------------------------------------------------------

    //27.
    "Heliocentric Hohmann Transfer",  "{ "
    "  'atx=((rA_au)+(rB_au))/2' "
    "  'VcsA=SQRT(ⒸGM☉/(rA_au))' "
    "  'VcsB=SQRT(ⒸGM☉/(rB_au))' "
    "  'VtxA=SQRT(ⒸGM☉·(2/(rA_au)-1/(atx_au)))' "
    "  'VtxB=SQRT(ⒸGM☉·(2/(rB_au)-1/(atx_au)))' "
    "  'vinfD=(VtxA_m/s)-(VcsA_m/s)' "
    "  'vinfA=(VcsB_m/s)-(VtxB_m/s)' "
    "  'TOF=Ⓒπ·SQRT((atx_au)↑3/ⒸGM☉)' "
    "}",
    //28.
    "One Tangent Interplanetary Transfer",  "{ "
    "  'ecc=1-((rA_au)/(atx_au))' "
    "  'ν=acos(((atx_au)·(1-ecc↑2)/(rB_au)-1)/ecc)' "
    "  'Ea=acos((ecc+cos(ν_°))/(1+ecc·cos(ν_°)))' "
    "  'TOF=((Ea_°)/(180_°)·→Num(Ⓒπ)-ecc·sin(Ea_°))·SQRT((atx_au)↑3/ⒸGM☉)' "
    "}",
    //29.
    "Departure Phase Angle",  "{ "
    "  'φ=(Δν_°)-((ωt_°/d)·(tofd_d))' "
    "}",

    //30.
    "Departure Hyperbola & Injection",  "{ "
    "  'r0=(ⒸReq♁)+(H_km)' "
    "  'Vo=SQRT((vinf_m/s)↑2+2·ⒸGM♁/(r0_km))' "
    "  'Vcirc=SQRT(ⒸGM♁/(r0_km))' "
    "  'ΔVinj=(Vo_m/s)-(Vcirc_m/s)' "
    "  'C3=(vinf_m/s)↑2' "
    "}",
    //31.
    "Arrival Hyperbola",  "{ "
    "  'bimp=(dmiss_km)·sin(gam_°)' "
    "  'a=-ⒸGM♂/((vinf_m/s)↑2)' "
    "  'ecc=SQRT(1+((bimp_km)↑2)/((a_km)↑2))' "
    "  'rp=(a_km)·(1-ecc)' "
    "  'dturn=2·asin(1/ecc)' "
    "}",

    //32.
    "Gravity Assist Swing By",  "{ "
    "  'VPx=(Vpln_m/s)·cos(fpaP_°)' "
    "  'VPy=(Vpln_m/s)·sin(fpaP_°)' "
    "  'VSix=(VSi_m/s)·cos(fpaSi_°)' "
    "  'VSiy=(VSi_m/s)·sin(fpaSi_°)' "
    "  'Vrix=(VSix_m/s)-(VPx_m/s)' "
    "  'Vriy=(VSiy_m/s)-(VPy_m/s)' "
    "  'vinf=SQRT((Vrix_m/s)↑2+(Vriy_m/s)↑2)' "
    "  'thi=arg(→Polar(ℝ→ℂ((Vrix_m/s)/(1_m/s);(Vriy_m/s)/(1_m/s))))' "
    "  'bimp=(dmiss_km)·sin(thi_°)' "
    "  'a=-ⒸGM♃/((vinf_m/s)↑2)' "
    "  'ecc=SQRT(1+((bimp_km)↑2)/((a_km)↑2))' "
    "  'dturn=-2·asin(1/ecc)' "
    "  'thf=(thi_°)+(dturn_°)' "
    "  'Vrfx=(vinf_m/s)·cos(thf_°)' "
    "  'Vrfy=(vinf_m/s)·sin(thf_°)' "
    "  'VSfx=(Vrfx_m/s)+(VPx_m/s)' "
    "  'VSfy=(Vrfy_m/s)+(VPy_m/s)' "
    "  'VSf=SQRT((VSfx_m/s)↑2+(VSfy_m/s)↑2)' "
    "  'fpaSf=arg(→Polar(ℝ→ℂ((VSfx_m/s)/(1_m/s);(VSfy_m/s)/(1_m/s))))' "
    "}",

    //36.
    "Patched Conic Mission Capstone",  "{ "
    "  'atx=((rA_au)+(rB_au))/2' "
    "  'VcsA=SQRT(ⒸGM☉/(rA_au))' "
    "  'VtxA=SQRT(ⒸGM☉·(2/(rA_au)-1/(atx_au)))' "
    "  'vinfD=(VtxA_m/s)-(VcsA_m/s)' "
    "  'VcsB=SQRT(ⒸGM☉/(rB_au))' "
    "  'VtxB=SQRT(ⒸGM☉·(2/(rB_au)-1/(atx_au)))' "
    "  'vinfA=(VcsB_m/s)-(VtxB_m/s)' "
    "  'r0=(ⒸReq♁)+(Hp_km)' "
    "  'Vo=SQRT((vinfD_m/s)↑2+2·ⒸGM♁/(r0_km))' "
    "  'TMI=(Vo_m/s)-SQRT(ⒸGM♁/(r0_km))' "
    "  'Varr=SQRT((vinfA_m/s)↑2+2·ⒸGM♂/(rm_km))' "
    "  'MOI=(Varr_m/s)-SQRT(ⒸGM♂/(rm_km))' "
    "  'dVtot=(TMI_m/s)+(MOI_m/s)' "
    "  'TOF=Ⓒπ·SQRT((atx_au)↑3/ⒸGM☉)' "
    "}",
    //37.
    "Synodic Period & Launch Window",  "{ "
    "  'P1=2·Ⓒπ·SQRT((rA_au)↑3/ⒸGM☉)' "
    "  'P2=2·Ⓒπ·SQRT((rB_au)↑3/ⒸGM☉)' "
    "  'Tsyn=1/(1/(P1_d)-1/(P2_d))' "
    "}",
    //38.
    "Bi Elliptic vs Hohmann",  "{ "
    "  'atx=((rA_au)+(rB_au))/2' "
    "  'dvH=(SQRT(ⒸGM☉·(2/(rA_au)-1/(atx_au)))-SQRT(ⒸGM☉/(rA_au)))+(SQRT(ⒸGM☉/(rB_au))-SQRT(ⒸGM☉·(2/(rB_au)-1/(atx_au))))' "
    "  'abe1=((rA_au)+(rstar_au))/2' "
    "  'abe2=((rB_au)+(rstar_au))/2' "
    "  'dv1=SQRT(ⒸGM☉·(2/(rA_au)-1/(abe1_au)))-SQRT(ⒸGM☉/(rA_au))' "
    "  'dv2=SQRT(ⒸGM☉·(2/(rstar_au)-1/(abe2_au)))-SQRT(ⒸGM☉·(2/(rstar_au)-1/(abe1_au)))' "
    "  'dv3=SQRT(ⒸGM☉·(2/(rB_au)-1/(abe2_au)))-SQRT(ⒸGM☉/(rB_au))' "
    "  'dvBE=(dv1_m/s)+(dv2_m/s)+(dv3_m/s)' "
    "  'dgain=(dvH_m/s)-(dvBE_m/s)' "
    "}",
    //39.
    "Solar System Escape",  "{ "
    "  'Vsun=SQRT(2·ⒸGM☉/(rA_au))' "
    "  'Vplanet=SQRT(ⒸGM☉/(rA_au))' "
    "  'vinf=(Vsun_m/s)-(Vplanet_m/s)' "
    "  'r0=(ⒸReq♁)+(Hp_km)' "
    "  'Vo=SQRT((vinf_m/s)↑2+2·ⒸGM♁/(r0_km))' "
    "  'dVesc=(Vo_m/s)-SQRT(ⒸGM♁/(r0_km))' "
    "  'C3=(vinf_m/s)↑2' "
    "}",

    //40.
    "Interception Of Incoming Object",  "{ "
    "  'vobj=SQRT(ⒸGM☉·(2/(rX_au)-1/(aobj_au)))' "
    "  'vEarth=SQRT(ⒸGM☉/(rX_au))' "
    "  'vt=SQRT(ⒸGM☉·(aobj_au)·(1-eobj↑2))/(rX_au)' "
    "  'vr=SQRT((vobj_m/s)↑2-(vt_m/s)↑2)' "
    "  'fpa=atan((vr_m/s)/(vt_m/s))' "
    "  'dVint=SQRT((vobj_m/s)↑2+(vEarth_m/s)↑2-2·(vobj_m/s)·(vEarth_m/s)·cos(fpa_°))' "
    "}",
    //41.
    "Asteroid Belt Injection Orbit",  "{ "
    "  'atx=((rA_au)+(rB_au))/2' "
    "  'vinfD=SQRT(ⒸGM☉·(2/(rA_au)-1/(atx_au)))-SQRT(ⒸGM☉/(rA_au))' "
    "  'vinfA=SQRT(ⒸGM☉/(rB_au))-SQRT(ⒸGM☉·(2/(rB_au)-1/(atx_au)))' "
    "  'r0=(ⒸReq♁)+(Hp_km)' "
    "  'Vo=SQRT((vinfD_m/s)↑2+2·ⒸGM♁/(r0_km))' "
    "  'dVdep=(Vo_m/s)-SQRT(ⒸGM♁/(r0_km))' "
    "  'TOF=Ⓒπ·SQRT((atx_au)↑3/ⒸGM☉)' "
    "}",
    //42.
    "To Mercury Through Venus",  "{ "
    "  'aEM=((rEar_au)+(rMe_au))/2' "
    "  'vinfMe=SQRT(ⒸGM☉·(2/(rMe_au)-1/(aEM_au)))-SQRT(ⒸGM☉/(rMe_au))' "
    "  'aEV=((rEar_au)+(rV_au))/2' "
    "  'vinfV=SQRT(ⒸGM☉·(2/(rV_au)-1/(aEV_au)))-SQRT(ⒸGM☉/(rV_au))' "
    "  'eccV=1+(rpV_km)·(vinfV_m/s)↑2/ⒸGM♀' "
    "  'turnV=2·asin(1/eccV)' "
    "}",

    //43.
    "Saturn Injection Orbit",  "{ "
    "  'aES=((rEar_au)+(rSa_au))/2' "
    "  'vinfSa=SQRT(ⒸGM☉/(rSa_au))-SQRT(ⒸGM☉·(2/(rSa_au)-1/(aES_au)))' "
    "  'Vhyp=SQRT((vinfSa_m/s)↑2+2·ⒸGM♄/(rp_km))' "
    "  'acap=((rp_km)+(rapo_km))/2' "
    "  'Vcap=SQRT(ⒸGM♄·(2/(rp_km)-1/(acap_km)))' "
    "  'MOIsat=(Vhyp_m/s)-(Vcap_m/s)' "
    "}",
    //44.
    "Path to Jupiter Satellites",  "{ "
    "  'atxJ=((rp_km)+(rmoon_km))/2' "
    "  'Vpark=SQRT(ⒸGM♃/(rp_km))' "
    "  'dv1=SQRT(ⒸGM♃·(2/(rp_km)-1/(atxJ_km)))-SQRT(ⒸGM♃/(rp_km))' "
    "  'Vmoon=SQRT(ⒸGM♃/(rmoon_km))' "
    "  'dv2=SQRT(ⒸGM♃/(rmoon_km))-SQRT(ⒸGM♃·(2/(rmoon_km)-1/(atxJ_km)))' "
    "  'dVtot=(dv1_m/s)+(dv2_m/s)' "
    "  'TOF=Ⓒπ·SQRT((atxJ_km)↑3/ⒸGM♃)' "
    "}",
    //45.
    "Path to Saturn Satellites",  "{ "
    "  'atxS=((rp_km)+(rmoon_km))/2' "
    "  'Vpark=SQRT(ⒸGM♄/(rp_km))' "
    "  'dv1=SQRT(ⒸGM♄·(2/(rp_km)-1/(atxS_km)))-SQRT(ⒸGM♄/(rp_km))' "
    "  'Vmoon=SQRT(ⒸGM♄/(rmoon_km))' "
    "  'dv2=SQRT(ⒸGM♄/(rmoon_km))-SQRT(ⒸGM♄·(2/(rmoon_km)-1/(atxS_km)))' "
    "  'dVtot=(dv1_m/s)+(dv2_m/s)' "
    "  'TOF=Ⓒπ·SQRT((atxS_km)↑3/ⒸGM♄)' "
    "}",

    //46.
    "From Mars to Earth",  "{ "
    "  'atx=((rMars_au)+(rEar_au))/2' "
    "  'vinfMars=SQRT(ⒸGM☉/(rMars_au))-SQRT(ⒸGM☉·(2/(rMars_au)-1/(atx_au)))' "
    "  'vinfEar=SQRT(ⒸGM☉·(2/(rEar_au)-1/(atx_au)))-SQRT(ⒸGM☉/(rEar_au))' "
    "  'Vo=SQRT((vinfMars_m/s)↑2+2·ⒸGM♂/(rp_km))' "
    "  'TEI=(Vo_m/s)-SQRT(ⒸGM♂/(rp_km))' "
    "  'TOF=Ⓒπ·SQRT((atx_au)↑3/ⒸGM☉)' "
    "}",
    //47.
    "Mars Landing",  "{ "
    "  'gmars=ⒸGM♂/((rmars_km)↑2)' "
    "  'amax=((Ventry_m/s)↑2·sin(fpa_°))/(2·EXP(1)·(Hs_km))' "
    "  'amaxg=(amax_m/s^2)/Ⓒg' "
    "  'vterm=SQRT(2·(msat_kg)·(gmars_m/s^2)/((ρa_kg/m³)·Cd·(Ad_m↑2)))' "
    "}",
    //48.
    "Launch Window from a Site",  "{ "
    "  'LST=Ⓛθs(JD0;(lonE_°))' "
    "  'dOmega=(OmegaT_°)-(LST_°)' "
    "  'twait=(dOmega_°)/(360.98565_°/d)' "
    "}",
    //49.
    "Comet Interceptor",  "{ "
    "  'dSunL2=(Ⓒa♁)+(rL2_km)' "
    "  'PL2=2·Ⓒπ·SQRT((Ⓒa♁)↑3/(ⒸGM☉+ⒸGMs♁))' "
    "  'VL2=2·Ⓒπ·(dSunL2_km)/(PL2_s)' "
    "  'vobj=SQRT(ⒸGM☉·(2/(rX_au)-1/(aobj_au)))' "
    "  'vt=SQRT(ⒸGM☉·(aobj_au)·(1-eobj↑2))/(rX_au)' "
    "  'vr=SQRT((vobj_m/s)↑2-(vt_m/s)↑2)' "
    "  'fpa=atan((vr_m/s)/(vt_m/s))' "
    "  'vfly=SQRT((vobj_m/s)↑2+(VL2_m/s)↑2-2·(vobj_m/s)·(VL2_m/s)·cos(fpa_°))' "
    "}",

    // ------------------------------------------------------------------------
    "Navigation", nullptr,
    // ------------------------------------------------------------------------
    // Air, marine and land navigation on a spherical earth of radius Rs.
    // Longitudes positive East, courses in [0°;360°) from true North.
    // 180°+(-y)∠(-x) is atan2(y,x) in [0°;360°), and (SIN(λ))∠(COS(λ))
    // brings a longitude back into ]-180°;180°]. Each step is kept short
    // enough to be shown by the solver above the stack.
    "Great Circle",  "{ "
    "  '(Δφ_°)=(φ2_°)-(φ1_°)' "
    "  '(Δλ_°)=(λ2_°)-(λ1_°)' "
    "  'hav=SIN((Δφ_°)/2)²+COS(φ1_°)·COS(φ2_°)·SIN((Δλ_°)/2)²' "
    "  '(θ_°)=2·ASIN(√(hav))' "
    "  '(D_nmi)=(Rs_nmi)·(θ_r)/(1_r)' "
    "  'x1=COS(φ1_°)·SIN(φ2_°)-SIN(φ1_°)·COS(φ2_°)·COS(Δλ_°)' "
    "  '(TC1_°)=180_°+(-SIN(Δλ_°)·COS(φ2_°))∠(-x1)' "
    "  'x2=SIN(φ1_°)·COS(φ2_°)-COS(φ1_°)·SIN(φ2_°)·COS(Δλ_°)' "
    "  '(TC2_°)=180_°+(-SIN(Δλ_°)·COS(φ1_°))∠(x2)' "
    "}",
    "Great Circle Vertex",  "{ "
    "  '(φv_°)=ACOS(ABS(COS(φ1_°)·SIN(TC1_°)))' "
    "  '(Δλv_°)=(SIN(TC1_°)·COS(TC1_°))∠(SIN(TC1_°)²·SIN(φ1_°))' "
    "  '(λv_°)=(SIN((λ1_°)+(Δλv_°)))∠(COS((λ1_°)+(Δλv_°)))' "
    "  '(θv_°)=ACOS(SIN(φ1_°)/SIN(φv_°))' "
    "  '(Dv_nmi)=(Rs_nmi)·(θv_r)/(1_r)' "
    "}",
    "Great Circle Destination",  "{ "
    "  '(θ_°)=(1_r)·(D_nmi)/(Rs_nmi)' "
    "  '(φ2_°)=ASIN(SIN(φ1_°)·COS(θ_°)+COS(φ1_°)·SIN(θ_°)·COS(TC1_°))' "
    "  '(Δλ_°)=(SIN(TC1_°)·SIN(θ_°)·COS(φ1_°))∠(COS(θ_°)-SIN(φ1_°)·SIN(φ2_°))' "
    "  '(λ2_°)=(SIN((λ1_°)+(Δλ_°)))∠(COS((λ1_°)+(Δλ_°)))' "
    "}",
    "Cross Track Error",  "{ "
    "  '(Δφ_°)=(φP_°)-(φ1_°)' "
    "  '(Δλ_°)=(λP_°)-(λ1_°)' "
    "  'hav=SIN((Δφ_°)/2)²+COS(φ1_°)·COS(φP_°)·SIN((Δλ_°)/2)²' "
    "  '(θ1P_°)=2·ASIN(√(hav))' "
    "  'xP=COS(φ1_°)·SIN(φP_°)-SIN(φ1_°)·COS(φP_°)·COS(Δλ_°)' "
    "  '(TC1P_°)=180_°+(-SIN(Δλ_°)·COS(φP_°))∠(-xP)' "
    "  '(θXT_°)=ASIN(SIN(θ1P_°)·SIN((TC1P_°)-(TC1_°)))' "
    "  '(θAT_°)=ACOS(COS(θ1P_°)/COS(θXT_°))' "
    "  '(XTD_nmi)=(Rs_nmi)·(θXT_r)/(1_r)' "
    "  '(ATD_nmi)=(Rs_nmi)·(θAT_r)/(1_r)' "
    "}",
    "Wind Correction",  "{ "
    "  '(WCA_°)=ASIN((WS_knot)·SIN((WD_°)-(TC_°))/(V_knot))' "
    "  '(TH_°)=180_°+(-SIN((TC_°)+(WCA_°)))∠(-COS((TC_°)+(WCA_°)))' "
    "  '(GS_knot)=(V_knot)·COS(WCA_°)-(WS_knot)·COS((WD_°)-(TC_°))' "
    "}",
    "Ground Track",  "{ "
    "  '(gN_knot)=(V_knot)·COS(TH_°)-(WS_knot)·COS(WD_°)' "
    "  '(gE_knot)=(V_knot)·SIN(TH_°)-(WS_knot)·SIN(WD_°)' "
    "  '(GS_knot)=√((gN_knot)²+(gE_knot)²)' "
    "  '(TC_°)=180_°+(-(gE_knot)/(GS_knot))∠(-(gN_knot)/(GS_knot))' "
    "  '(WCA_°)=(SIN((TH_°)-(TC_°)))∠(COS((TH_°)-(TC_°)))' "
    "}",
    "Wind Finding",  "{ "
    "  '(wN_knot)=(V_knot)·COS(TH_°)-(GS_knot)·COS(TC_°)' "
    "  '(wE_knot)=(V_knot)·SIN(TH_°)-(GS_knot)·SIN(TC_°)' "
    "  '(WS_knot)=√((wN_knot)²+(wE_knot)²)' "
    "  '(WD_°)=180_°+(-(wE_knot)/(WS_knot))∠(-(wN_knot)/(WS_knot))' "
    "}",
    "Required Heading & Speed",  "{ "
    "  '(aN_knot)=(GS_knot)·COS(TC_°)+(WS_knot)·COS(WD_°)' "
    "  '(aE_knot)=(GS_knot)·SIN(TC_°)+(WS_knot)·SIN(WD_°)' "
    "  '(V_knot)=√((aN_knot)²+(aE_knot)²)' "
    "  '(TH_°)=180_°+(-(aE_knot)/(V_knot))∠(-(aN_knot)/(V_knot))' "
    "  '(WCA_°)=(SIN((TH_°)-(TC_°)))∠(COS((TH_°)-(TC_°)))' "
    "}",

    // ------------------------------------------------------------------------
    "Celestial Navigation", nullptr,
    // ------------------------------------------------------------------------
    // Position from the altitudes of celestial bodies. Longitudes positive East,
    // azimuths from true North. 180°+(-y)∠(-x) is atan2(y,x) in [0°;360°).
    "Sight Reduction",  "{ "
    "  '(LHA_°)=(GHA_°)+(λA_°)' "
    "  '(Hc_°)=ASIN(SIN(φA_°)·SIN(δb_°)+COS(φA_°)·COS(δb_°)·COS(LHA_°))' "
    "  'xZ=SIN(δb_°)·COS(φA_°)-COS(δb_°)·SIN(φA_°)·COS(LHA_°)' "
    "  '(Zn_°)=180_°+(COS(δb_°)·SIN(LHA_°))∠(-xZ)' "
    "  '(aHo_nmi)=(1_nmi)·((Ho_°)-(Hc_°))/(1_arcmin)' "
    "}",
    "Altitude Corrections",  "{ "
    "  '(Dip_arcmin)=(1.76_arcmin)·√((HE_m)/(1_m))' "
    "  '(Ha_°)=(Hs_°)+(IC_arcmin)-(Dip_arcmin)' "
    "  '(Rfr_arcmin)=(1_arcmin)/TAN((Ha_°)+(7.31_°)/((Ha_°)/(1_°)+4.4))' "
    "  '(PA_arcmin)=(HP_arcmin)·COS(Ha_°)' "
    "  '(Ho_°)=(Ha_°)-(Rfr_arcmin)+(SD_arcmin)+(PA_arcmin)' "
    "}",
    "Meridian Altitude",  "{ "
    "  '(ZD_°)=90_°-(Ho_°)' "
    "  '(φM_°)=(δb_°)+Sdir·(ZD_°)' "
    "}",
    "Amplitude",  "{ "
    "  '(Amp_°)=ASIN(SIN(δb_°)/COS(φA_°))' "
    "}",

    // ------------------------------------------------------------------------
    "Aeronautics", nullptr,
    "Aeronautics/Flight Management", nullptr,
    // ------------------------------------------------------------------------
    // The pilot's calculations, from the flight manual and the weather, in
    // the units of the FAA handbooks; every equation also accepts SI units.
    // Wind directions are where the wind comes from, as in Navigation.
    "Aeronautics/Flight Management/Runway", nullptr,
    "Headwind & Crosswind",  "{ "
    "  '(HW_knot)=(WS_knot)·COS((WD_°)-(RWY_°))' "
    "  '(XW_knot)=(WS_knot)·SIN((WD_°)-(RWY_°))' "
    "}",
    "Hydroplaning Speed",  "'(Vhp_knot)=(9_knot)·√((Ptire_psi)/(1_psi))'",
    "Aeronautics/Flight Management/Time & Distance", nullptr,
    "Time Speed & Distance",  "'(D_nmi)=(GS_knot)·(ETE_h)'",
    "Time & Distance to Station",  "{ "
    "  '(TSta_min)=(Tbc_s)·(60_°)/(ΔBrg_°)' "
    "  '(DSta_nmi)=(GS_knot)·(TSta_min)' "
    "}",
    "Aeronautics/Flight Management/Fuel & Endurance", nullptr,
    "Fuel Required",  "{ "
    "  '(Trip_gal)=(FFR_gal/h)·(ETE_h)' "
    "  '(Rsv_gal)=(FFR_gal/h)·(TRes_h)' "
    "  '(FReq_gal)=(Taxi_gal)+(Trip_gal)+(Rsv_gal)' "
    "  '(Extra_gal)=(FOB_gal)-(FReq_gal)' "
    "}",
    "Endurance & Range",  "{ "
    "  '(Endur_h)=(FOB_gal)/(FFR_gal/h)' "
    "  '(SpR_nmi/gal)=(GS_knot)/(FFR_gal/h)' "
    "  '(Rng_nmi)=(SpR_nmi/gal)·(FOB_gal)' "
    "  '(Wfuel_lb)=(FOB_gal)·(ρfuel_lb/gal)' "
    "}",
    "Equal Time Point",  "{ "
    "  '(DETP_nmi)=(D_nmi)·(GSH_knot)/((GSO_knot)+(GSH_knot))' "
    "  '(TETP_h)=(DETP_nmi)/(GSO_knot)' "
    "}",
    "Point of No Return",  "{ "
    "  '(TPNR_h)=(Endur_h)·(GSH_knot)/((GSO_knot)+(GSH_knot))' "
    "  '(DPNR_nmi)=(TPNR_h)·(GSO_knot)' "
    "}",
    "Aeronautics/Flight Management/Weight & Balance", nullptr,
    // Weight and balance: arms in inches from the datum, positive aft;
    // a weight shifted forward has a negative distance, a weight removed a
    // negative weight.
    "Weight Shift",  "{ "
    "  '(ΔCG_in)=(Wsh_lb)·(Dsh_in)/(Wt_lb)' "
    "  '(CGn_in)=(CG_in)+(ΔCG_in)' "
    "}",
    "Weight Change",  "{ "
    "  '(Wn_lb)=(Wt_lb)+(Wch_lb)' "
    "  '(CGn_in)=((Wt_lb)·(CG_in)+(Wch_lb)·(Arm_in))/(Wn_lb)' "
    "}",
    "CG in % MAC",  "'PMAC=100·((CG_in)-(LEMAC_in))/(MAC_in)'",
    "Aeronautics/Flight Management/Altitudes", nullptr,
    // Altitudes and temperatures, in the troposphere of the standard
    // atmosphere (below 36 089 ft): T0/L = 288.15/0.0065 m = 145 442.16 ft,
    // L = 0.0065 K/m = 0.0019812 K/ft. Temperature differences are in K.
    "Pressure Altitude",  "{ "
    "  '(ΔHp_ft)=(145442.16_ft)·(1-((QNH_hPa)/(1013.25_hPa))^0.190263)' "
    "  '(Hp_ft)=(Hind_ft)+(ΔHp_ft)' "
    "}",
    "ISA Deviation",  "{ "
    "  '(Tstd_K)=288.15_K-(0.0019812_K/ft)·(Hp_ft)' "
    "  '(ΔISA_K)=(OAT_K)-(Tstd_K)' "
    "}",
    "Density Altitude",  "{ "
    "  '(Tstd_K)=288.15_K-(0.0019812_K/ft)·(Hp_ft)' "
    "  'θr=(Tstd_K)/(OAT_K)' "
    "  '(Hd_ft)=(Hp_ft)+(Tstd_K)/(0.0019812_K/ft)·(1-θr^0.234969)' "
    "}",
    "Humidity Correction",  "{ "
    "  'Tc=(OAT_K)/(1_K)-273.15' "
    "  'fe=EXP(17.3·Tc/(Tc+237))' "
    "  'fHp=(1-6.88E-6·(Hp_ft)/(1_ft))^-5.26' "
    "  '(ΔHd_ft)=(0.267_ft)·RH·(Tc+273)·fe·fHp' "
    "}",
    "True Altitude",  "{ "
    "  '(ΔTA_ft)=((Hind_ft)-(Hstn_ft))·(ΔISA_K)/(OAT_K)' "
    "  '(TA_ft)=(Hind_ft)+(ΔTA_ft)' "
    "}",
    // Two temperatures with offset units subtracted in one expression:
    // the second is read as a difference. One step each avoids it.
    "Cloud Base",  "{ "
    "  'Tc=(OAT_K)/(1_K)-273.15' "
    "  'Tdc=(Tdp_K)/(1_K)-273.15' "
    "  '(Hcb_ft)=(Tc-Tdc)·(409.0909_ft)' "
    "}",
    "Aeronautics/Flight Management/Airspeeds", nullptr,
    // Airspeeds: speed of sound at sea level 661.4786 kt, standard pressure
    // 1 013.25 hPa, troposphere as above.
    "True Airspeed",  "{ "
    "  'DRat=(1-(Hp_ft)/(1_ft)/145442.16)^5.25588·(288.15_K)/(OAT_K)' "
    "  '(TAS_knot)=(CAS_knot)/√(DRat)' "
    "}",
    "Mach & True Airspeed",  "{ "
    "  '(qc_hPa)=(1013.25_hPa)·((1+0.2·((CAS_knot)/(661.4786_knot))²)^3.5-1)' "
    "  '(Ps_hPa)=(1013.25_hPa)·(1-(Hp_ft)/(1_ft)/145442.16)^5.25588' "
    "  'Mach=√(5·(((qc_hPa)/(Ps_hPa)+1)^(2/7)-1))' "
    "  'Ti=(IAT_K)/(1_K)' "
    "  '(OAT_K)=Ti/(1+0.2·Kr·(Mach)²)·(1_K)' "
    "  '(TAS_knot)=Mach·(661.4786_knot)·√((OAT_K)/(288.15_K))' "
    "}",
    "Aeronautics/Flight Management/Climb & Descent", nullptr,
    // Flight path angle FPA positive in climb, negative in descent; the
    // vertical speed VS has the same sign. 1 nmi = 6 076.11549 ft.
    "Climb & Descent Gradient",  "{ "
    "  'Grd=TAN(FPA_°)' "
    "  'GPct=100·Grd' "
    "  'Gft=6076.11549·Grd' "
    "  '(VS_ft/min)=(GS_knot)·Grd' "
    "}",
    "Top of Descent",  "{ "
    "  'Grd=TAN(FPA_°)' "
    "  '(ΔH_ft)=(Hcr_ft)-(Htgt_ft)' "
    "  '(DTOD_nmi)=-(ΔH_ft)/Grd' "
    "  '(VS_ft/min)=(GS_knot)·Grd' "
    "  '(TTOD_min)=(DTOD_nmi)/(GS_knot)' "
    "}",

    "Aeronautics/Performance", nullptr,
    // ------------------------------------------------------------------------
    // The aircraft as it is: lift and drag from its drag polar, stall, load
    // factor, turns, glide, climb, range and endurance, takeoff and landing.
    // Wt is a mass, as in Flight Management; its weight is (Wt_lb)·Ⓒg.
    // Equations are written force = force or speed = speed, so that the
    // coefficients come out as plain numbers.
    "Aeronautics/Performance/Lift & Drag", nullptr,
    "Lift",  "{ "
    "  '(ρa_(kg/m^3))=(1.225_(kg/m^3))·DRat' "
    "  '(qd_Pa)=(ρa_(kg/m^3))·(TAS_knot)²/2' "
    "  '(Lift_lbf)=nLF·(Wt_lb)·Ⓒg' "
    "  '(Lift_lbf)=(qd_Pa)·(Sw_ft²)·CL' "
    "}",
    "Drag Polar",  "{ "
    "  'AR=(bw_ft)²/(Sw_ft²)' "
    "  'Kind=1/(Ⓒπ·AR·eO)' "
    "  'CD=CD0+Kind·(CL)²' "
    "  'LD=CL/CD' "
    "  '(Drag_lbf)=(Lift_lbf)/LD' "
    "}",
    "Characteristic Speeds",  "{ "
    "  '(ρa_(kg/m^3))=(1.225_(kg/m^3))·DRat' "
    "  'LDmax=1/(2·√(CD0·Kind))' "
    "  'CLmd=√(CD0/Kind)' "
    "  '(Vmd_knot)=√(2·(Wt_lb)·Ⓒg/((ρa_(kg/m^3))·(Sw_ft²)·CLmd))' "
    "  '(Vmp_knot)=(Vmd_knot)/(3^0.25)' "
    "  '(Vbrj_knot)=(Vmd_knot)·(3^0.25)' "
    "}",
    "Aeronautics/Performance/Stall & Load Factor", nullptr,
    "Stall Speed",  "{ "
    "  '(ρa_(kg/m^3))=(1.225_(kg/m^3))·DRat' "
    "  '(Vst_knot)=√(2·(Wt_lb)·Ⓒg/((ρa_(kg/m^3))·(Sw_ft²)·CLmax))' "
    "}",
    "Load Factor & Accelerated Stall",  "{ "
    "  'nLF=1/COS(φb_°)' "
    "  '(Vstn_knot)=(Vst_knot)·√(nLF)' "
    "}",
    "Maneuvering Speed & Weight",  "{ "
    "  '(VA_knot)=(Vst_knot)·√(nlim)' "
    "  '(Vadj_knot)=(Vref_knot)·√((Wt_lb)/(Wt0_lb))' "
    "}",
    "Pull Up",  "'(nPU-1)·Ⓒg·(Rpu_ft)=(TAS_knot)²'",
    // 14 CFR 23.337(a)(1) before amendment 23-64 (2017), normal category
    "Limit Load Factor",  "'nlim=MIN(3.8;2.1+24000/((Wt_lb)/(1_lb)+10000))'",

    "Aeronautics/Performance/Turns", nullptr,
    "Level Turn",  "{ "
    "  'nLF=1/COS(φb_°)' "
    "  '(TRad_ft)=(TAS_knot)²/(Ⓒg·TAN(φb_°))' "
    "  '(TRate_°/s)=(1_r)·Ⓒg·TAN(φb_°)/(TAS_knot)' "
    "  '(Ttrn_s)=(360_°)/(TRate_°/s)' "
    "}",
    "Pivotal Altitude",  "'(Hpv_ft)=(GS_knot)²/Ⓒg'",
    "Aeronautics/Performance/Glide", nullptr,
    "Glide Distance",  "{ "
    "  'TAN(FPA_°)=-1/LD' "
    "  '(Dgl_nmi)=(ΔH_ft)·LD·(GS_knot)/(TAS_knot)' "
    "  '(VS_ft/min)=(TAS_knot)·SIN(FPA_°)' "
    "  '(Tgl_min)=(Dgl_nmi)/(GS_knot)' "
    "}",
    "Minimum Sink",  "{ "
    "  '(ρa_(kg/m^3))=(1.225_(kg/m^3))·DRat' "
    "  'CLms=√(3·CD0/Kind)' "
    "  'LDms=CLms/(CD0+Kind·(CLms)²)' "
    "  '(Vms_knot)=√(2·(Wt_lb)·Ⓒg/((ρa_(kg/m^3))·(Sw_ft²)·CLms))' "
    "  '(VSms_ft/min)=-(Vms_knot)·SIN(ATAN(1/LDms))' "
    "}",
    "Aeronautics/Performance/Climb & Power", nullptr,
    "Power Required",  "{ "
    "  '(Preq_hp)=(Drag_lbf)·(TAS_knot)' "
    "  '(Psh_hp)=(Preq_hp)/ηp' "
    "}",
    "Rate & Angle of Climb",  "{ "
    "  'ηp·(Pav_hp)-(Preq_hp)=(Wt_lb)·Ⓒg·(VS_ft/min)' "
    "  '(Thr_lbf)-(Drag_lbf)=(Wt_lb)·Ⓒg·SIN(FPA_°)' "
    "}",
    // Rate of climb decreasing linearly with altitude, from ROC0 at sea level
    // to zero at the absolute ceiling Habs
    "Time to Climb & Ceilings",  "{ "
    "  '(Hsc_ft)=(Habs_ft)·(1-(100_ft/min)/(ROC0_ft/min))' "
    "  '(Tclb_min)=(Habs_ft)/(ROC0_ft/min)·LN(((Habs_ft)-(Hini_ft))/((Habs_ft)-(Hfin_ft)))' "
    "}",
    "Aeronautics/Performance/Range & Endurance", nullptr,
    // TSFC is in 1/h: the weight of fuel per hour per unit of thrust, the
    // value the handbooks give in lb/(lbf·h)
    "Fuel Flow",  "{ "
    "  '(FFm_lb/h)=(BSFC_lb/(hp*h))·(Psh_hp)' "
    "  '(FFm_lb/h)·Ⓒg=(TSFC_1/h)·(Thr_lbf)' "
    "  '(Endur_h)=(Wfuel_lb)/(FFm_lb/h)' "
    "}",
    "Breguet Range Propeller",  "'(Rng_nmi)=ηp·LD·LN((Wini_lb)/(Wfin_lb))/((BSFC_lb/(hp*h))·Ⓒg)'",
    // Flown at a constant lift coefficient: the speed decreases with the
    // square root of the weight
    "Breguet Endurance Propeller",  "{ "
    "  '(Vfin_knot)=(Vini_knot)·√((Wfin_lb)/(Wini_lb))' "
    "  '(Endur_h)=2·ηp·LD·(1/(Vfin_knot)-1/(Vini_knot))/((BSFC_lb/(hp*h))·Ⓒg)' "
    "}",
    // Cruise climb: constant speed and lift coefficient
    "Breguet Jet",  "{ "
    "  '(Endur_h)=LD·LN((Wini_lb)/(Wfin_lb))/(TSFC_1/h)' "
    "  '(Rng_nmi)=(TAS_knot)·(Endur_h)' "
    "}",
    "Jet Range at Constant Altitude",  "{ "
    "  '(Vfin_knot)=(Vini_knot)·√((Wfin_lb)/(Wini_lb))' "
    "  '(Rng_nmi)=2·LD·((Vini_knot)-(Vfin_knot))/(TSFC_1/h)' "
    "}",
    "Battery Range & Endurance",  "{ "
    "  '(Endur_h)=ηe·(Ebat_(kW*h))/(Preq_hp)' "
    "  '(Rng_nmi)=ηe·(Ebat_(kW*h))·LD/((Wt_lb)·Ⓒg)' "
    "}",
    "Aeronautics/Performance/Takeoff & Landing", nullptr,
    // Forces averaged at fav·VLO (0.7 VLO, J. G. Leishman)
    "Takeoff Ground Roll",  "{ "
    "  '(ρa_(kg/m^3))=(1.225_(kg/m^3))·DRat' "
    "  '(Vst_knot)=√(2·(Wt_lb)·Ⓒg/((ρa_(kg/m^3))·(Sw_ft²)·CLmax))' "
    "  '(VLO_knot)=fLO·(Vst_knot)' "
    "  '(qLO_Pa)=(ρa_(kg/m^3))·(fav·(VLO_knot))²/2' "
    "  '(Rav_lbf)=(qLO_Pa)·(Sw_ft²)·CD+μr·((Wt_lb)·Ⓒg-(qLO_Pa)·(Sw_ft²)·CL)' "
    "  '(sLO_ft)=(Wt_lb)·(VLO_knot)²/(2·((Thr_lbf)-(Rav_lbf)))' "
    "}",
    "Landing Ground Roll",  "{ "
    "  '(ρa_(kg/m^3))=(1.225_(kg/m^3))·DRat' "
    "  '(Vst_knot)=√(2·(Wt_lb)·Ⓒg/((ρa_(kg/m^3))·(Sw_ft²)·CLmax))' "
    "  '(VTD_knot)=fTD·(Vst_knot)' "
    "  '(qTD_Pa)=(ρa_(kg/m^3))·(fav·(VTD_knot))²/2' "
    "  '(Rav_lbf)=(qTD_Pa)·(Sw_ft²)·CD+μr·((Wt_lb)·Ⓒg-(qTD_Pa)·(Sw_ft²)·CL)' "
    "  '(sLD_ft)=(Wt_lb)·(VTD_knot)²/(2·(Rav_lbf))' "
    "}",
    "Wind on Runway Distances",  "'(sWnd_ft)=(s0_ft)·((Vref_knot)-(HW_knot))²/(Vref_knot)²'",
    "Weight & Speed Corrections",  "{ "
    "  'fW=((Wt_lb)/(Wt0_lb))^xW' "
    "  'fV=((Vact_knot)/(Vref_knot))²' "
    "  '(sCor_ft)=(s0_ft)·fW·fV' "
    "}",

    "Aeronautics/Design", nullptr,
    // ------------------------------------------------------------------------
    // The aircraft as it is designed: wing geometry and aerodynamics.
    // Lift slopes are per radian (2π in theory): an angle in degrees is
    // divided by (1_r). DB48x does not tell CL from Cl, nor CLα from Clα
    // (a to z are compared in capitals): the airfoil slope is Clαs.
    "Aeronautics/Design/Wing Geometry", nullptr,
    "Trapezoidal Wing",  "{ "
    "  'λt=(Ctip_ft)/(Croot_ft)' "
    "  '(Sw_ft²)=((Croot_ft)+(Ctip_ft))·(bw_ft)/2' "
    "  'AR=(bw_ft)²/(Sw_ft²)' "
    // The same aspect ratio without the area: lets the solver find bw from AR
    "  'AR=2·(bw_ft)/((Croot_ft)+(Ctip_ft))' "
    "  '(cgeo_ft)=(Sw_ft²)/(bw_ft)' "
    "  '(MAC_ft)=2/3·((Croot_ft)²+(Croot_ft)·(Ctip_ft)+(Ctip_ft)²)/((Croot_ft)+(Ctip_ft))' "
    "  '(yMAC_ft)=(bw_ft)/6·((Croot_ft)+2·(Ctip_ft))/((Croot_ft)+(Ctip_ft))' "
    "  '(xMAC_ft)=(yMAC_ft)·TAN(ΛLE_°)' "
    "}",
    "Elliptical Wing",  "{ "
    "  '(Sw_ft²)=Ⓒπ·(Croot_ft)·(bw_ft)/4' "
    "  'AR=(bw_ft)²/(Sw_ft²)' "
    "  '(MAC_ft)=8·(Croot_ft)/(3·Ⓒπ)' "
    "  '(yMAC_ft)=2·(bw_ft)/(3·Ⓒπ)' "
    "}",
    // Straight chord lines of a trapezoidal wing; x are fractions of the chord
    "Sweep Conversion & Normal Mach",  "{ "
    "  'TAN(Λn_°)=TAN(Λm_°)-4/AR·(xcn-xcm)·(1-λt)/(1+λt)' "
    "  'Mnrm=Mach·COS(Λm_°)' "
    "}",
    "Aeronautics/Design/Airfoil & Wing", nullptr,
    // Cls and xcps, not Cl and xcp, which DB48x would take for CL and XCP
    "Thin Airfoil",  "{ "
    "  'Cls=Clαs·((αw_°)-(α0_°))/(1_r)' "
    "  'Cm4=CmLE+Cls/4' "
    "  'xcps=1/4-Cm4/Cls' "
    "}",
    // xfl, not xf, which DB48x would take for XF
    "Plain Flap",  "{ "
    "  'COS(θf_°)=1-2·xfl' "
    "  'ΔCl·(1_r)²=2·(ηf_°)·(Ⓒπ·(1_r)-(θf_°)+SIN(θf_°)·(1_r))' "
    "  'ΔCm4·(1_r)=(ηf_°)/4·(SIN(2·(θf_°))-2·SIN(θf_°))' "
    "  'τf·Ⓒπ·(1_r)=Ⓒπ·(1_r)-(θf_°)+SIN(θf_°)·(1_r)' "
    "}",
    "Prandtl Glauert Correction",  "{ "
    "  'ClαM=Clα0/√(1-(Mach)²)' "
    "  'CpM=Cp0/√(1-(Mach)²)' "
    "}",
    // Lifting line theory; δsp is 0 for the elliptic lift distribution
    "Finite Wing Lift Slope",  "{ "
    "  'CLα=Clαs/(1+(1+δsp)·Clαs/(Ⓒπ·AR))' "
    "  'CL=CLα·((αw_°)-(α0_°))/(1_r)' "
    "  '(αi_°)=(1_r)·CL/(Ⓒπ·AR)' "
    "}",
    // Helmbold and Polhamus (NACA TN 1862), with the Prandtl-Glauert transformation
    "Swept Wing Lift Slope",  "{ "
    "  'βpg=√(1-(Mach)²)' "
    "  'CLα=Clαs·AR/(√((AR)²·((βpg)²+(TAN(Λm_°))²)+4·(βpg)²/((βpg)²+(TAN(Λm_°))²))+Clαs/Ⓒπ)' "
    "}",
    "Induced Drag & Span Efficiency",  "{ "
    "  'CDi=(1+δsp)·(CL)²/(Ⓒπ·AR)' "
    "  'Kind=1/(Ⓒπ·AR·eO)' "
    "  'eO=1/(Ⓒπ·AR·Dk2+1+δsp)' "
    "}",
    "Winglets",  "{ "
    "  'ηwl=(hwl_ft)/((bw_ft)/2)' "
    "  'ARef=AR·(1+2·ηwl·SIN(φwl_°)+(ηwl)²)/(1+ηwl·SIN(φwl_°))' "
    "  'ARlin=AR·(1+Kwl·ηwl)' "
    "}",
    "Aeronautics/Design/Stability", nullptr,
    // Static longitudinal stability of the wing and the horizontal tail.
    // Positions are fractions of the MAC from its leading edge; PMAC is the
    // CG in % MAC of Flight Management. SHT, SVT and SMarg, not SH, SV and
    // SM, which DB48x would take for sh (Weibull) and sm (Waves).
    "Tail Volume Coefficients",  "{ "
    "  'VHT=(SHT_ft²)·(lH_ft)/((Sw_ft²)·(MAC_ft))' "
    "  'VVT=(SVT_ft²)·(lV_ft)/((Sw_ft²)·(bw_ft))' "
    "}",
    "Neutral Point & Static Margin",  "{ "
    "  'KT=(1-dεdα)·CLαt/CLαw·(SHT_ft²)/(Sw_ft²)' "
    "  'xnp=xacw+KT/(1+KT)·(lH_ft)/(MAC_ft)' "
    "  'xcg=PMAC/100' "
    "  'SMarg=xnp-xcg' "
    "}",
    // Cmα and CLαw per radian; αtr from the zero lift attitude
    "Pitch Stiffness & Trim",  "{ "
    "  'Cmα=-CLαw·(1+KT)·SMarg' "
    "  '(αtr_°)=-(1_r)·Cm0/Cmα' "
    "  'Cmac+CLw·(xcg-xacw)=ηt·VHT·CLt' "
    "}",
    // Lanchester's approximation
    "Phugoid",  "{ "
    "  '(ωph_(r/s))=√2·Ⓒg/(TAS_knot)·(1_r)' "
    "  '(Tphg_s)·(ωph_(r/s))=2·Ⓒπ·(1_r)' "
    "  'ζph=1/(√2·LD)' "
    "}",
    "Aeronautics/Design/Propeller", nullptr,
    // The rotation nrot is in rpm, a unit of angle per time: the coefficients
    // want revolutions per second without an angle, hence (nrot_rpm)/(1_turn).
    "Propeller Coefficients",  "{ "
    "  'Jadv·(nrot_rpm)/(1_turn)·(Dprop_ft)=(TAS_knot)' "
    "  '(Thr_lbf)=CTp·(ρa_(kg/m^3))·((nrot_rpm)/(1_turn))²·(Dprop_ft)^4' "
    "  '(Psh_hp)=CPp·(ρa_(kg/m^3))·((nrot_rpm)/(1_turn))³·(Dprop_ft)^5' "
    "  'CPp=2·Ⓒπ·CQp' "
    "  '(Qsh_(lbf*ft))=CQp·(ρa_(kg/m^3))·((nrot_rpm)/(1_turn))²·(Dprop_ft)^5' "
    "  'ηp=Jadv·CTp/CPp' "
    "  'CSp=Jadv/CPp^0.2' "
    "}",
    "Helical Tip Mach",  "{ "
    "  '(Vtip_(ft/s))=Ⓒπ·(nrot_rpm)/(1_turn)·(Dprop_ft)' "
    "  '(Vhel_(ft/s))=√((Vtip_(ft/s))²+(TAS_knot)²)' "
    "  'Mhel·(asnd_(ft/s))=(Vhel_(ft/s))' "
    "}",
    // Momentum theory: the speed through the disk is TAS+vind, in the wake
    // TAS+2·vind; ηi is the upper limit of the propeller efficiency
    "Actuator Disk",  "{ "
    "  '(Adisk_ft²)=Ⓒπ·(Dprop_ft)²/4' "
    "  '(Thr_lbf)=2·(ρa_(kg/m^3))·(Adisk_ft²)·((TAS_knot)+(vind_(ft/s)))·(vind_(ft/s))' "
    "  'ηi·((TAS_knot)+(vind_(ft/s)))=(TAS_knot)' "
    "  '(Vwake_(ft/s))=(TAS_knot)+2·(vind_(ft/s))' "
    "}",
    "Aeronautics/Design/Sizing", nullptr,
    // Each constraint on the wing loading WoS is its own entry: the solver
    // takes the first eligible equation, and would use a value left by another
    "Wing Loading",  "'(WoS_(lbf/ft^2))·(Sw_ft²)=(Wt_lb)·Ⓒg'",
    "Stall Constraint",  "'(WoS_(lbf/ft^2))=(ρa_(kg/m^3))·(Vst_knot)²·CLmax/2'",
    "Thrust & Power Loading",  "{ "
    "  '(qd_Pa)=(ρa_(kg/m^3))·(TAS_knot)²/2' "
    "  'TWr·(WoS_Pa)=(qd_Pa)·CD0+Kind·(nLF)²·(WoS_Pa)²/(qd_Pa)+(WoS_Pa)·(VS_ft/min)/(TAS_knot)+(WoS_Pa)·(dVdt_ft/s²)/Ⓒg' "
    "  '(PWr_hp/lb)·ηp=TWr·Ⓒg·(TAS_knot)' "
    "  'TWsl·βT=βW·TWr' "
    "}",
    // Inverses of Takeoff Ground Roll and Landing Ground Roll; RavW is Rav/W
    "Takeoff Constraint",  "'(TWr-RavW)·(ρa_(kg/m^3))·Ⓒg·CLmax·(sLO_ft)=(fLO)²·(WoS_Pa)'",
    "Landing Constraint",  "'(WoS_Pa)·(fTD)²=(sLD_ft)·(ρa_(kg/m^3))·Ⓒg·CLmax·RavW'",
    // 14 CFR 23.333 to 23.341, before amendment 23-64 (2017)
    "Maneuver Envelope",  "{ "
    "  '(WoS_(lbf/ft^2))·(Sw_ft²)=(Wt_lb)·Ⓒg' "
    "  'nneg=-kneg·nlim' "
    "  '(VCmin_knot)=kVC·√((WoS_(lbf/ft^2))/(1_(lbf/ft^2)))·(1_knot)' "
    "  '(VDmin_knot)=kVD·(VCmin_knot)' "
    "  '(Vsn_knot)=√(2·(Wt_lb)·Ⓒg·nneg/((ρa_(kg/m^3))·(Sw_ft²)·CLmxn))' "
    "}",
    "Gust Load Factor",  "{ "
    "  'μgst·(ρa_(kg/m^3))·(cgeo_ft)·CLα·Ⓒg=2·(WoS_Pa)' "
    "  'Kgust=0.88·μgst/(5.3+μgst)' "
    "  '(ngst-1)·2·(WoS_Pa)=Kgust·(1.225_(kg/m^3))·(Ude_(ft/s))·(EAS_knot)·CLα' "
    "}",

    // ------------------------------------------------------------------------
    "Meteorology", nullptr,
    // ------------------------------------------------------------------------
    // Humidity, comfort indices, pressure and stability, wind, sun and rain.
    // Pressures are in hPa. The empirical formulas take temperatures in °C as
    // plain numbers: one step converts each of them, as in Aeronautics. The
    // relative humidity RH is a fraction. Saturation vapor pressure: Magnus
    // forms of Alduchov and Eskridge, over water (-40 to 50 °C) and over ice.
    // Dry air: 28.9644 g/mol, as in the U.S. Standard Atmosphere 1976.
    "Meteorology/Humidity", nullptr,
    "Saturation Vapor Pressure",  "{ "
    "  'Tc=(Tair_K)/(1_K)-273.15' "
    "  '(es_hPa)=(6.1094_hPa)·EXP(17.625·Tc/(Tc+243.04))' "
    "  '(esi_hPa)=(6.1121_hPa)·EXP(22.587·Tc/(Tc+273.86))' "
    "}",
    "Dew Point",  "{ "
    "  'Tc=(Tair_K)/(1_K)-273.15' "
    "  '(es_hPa)=(6.1094_hPa)·EXP(17.625·Tc/(Tc+243.04))' "
    "  '(ev_hPa)=RH·(es_hPa)' "
    "  '(ev_hPa)=(6.1094_hPa)·EXP(17.625·Tdc/(Tdc+243.04))' "
    "  'Tdc=(Tdp_K)/(1_K)-273.15' "
    "}",
    "Mixing Ratio",  "{ "
    "  'Tc=(Tair_K)/(1_K)-273.15' "
    "  '(es_hPa)=(6.1094_hPa)·EXP(17.625·Tc/(Tc+243.04))' "
    "  '(ev_hPa)=RH·(es_hPa)' "
    "  '(wmix_(g/kg))=(621.97_(g/kg))·(ev_hPa)/((Pair_hPa)-(ev_hPa))' "
    "  '(qsp_(g/kg))=(621.97_(g/kg))·(ev_hPa)/((Pair_hPa)-0.37803·(ev_hPa))' "
    "  '(ρvap_(g/m^3))=(ev_Pa)·(18.01528_(g/mol))/(ⒸR·(Tair_K))' "
    "}",
    "Virtual Temperature",  "{ "
    "  'Tc=(Tair_K)/(1_K)-273.15' "
    "  '(Tv_K)=(1_K)·(Tc+273.15)/(1-0.37803·(ev_hPa)/(Pair_hPa))' "
    "  '(ρma_(kg/m^3))=(Pair_Pa)·(28.9644_(g/mol))/(ⒸR·(Tv_K))' "
    "}",
    // One equation holds the saturation pressure at the wet bulb, so that
    // the solver finds the wet-bulb temperature from the vapor pressure
    "Psychrometer",  "{ "
    "  'Tc=(Tair_K)/(1_K)-273.15' "
    "  'Twc=(Twb_K)/(1_K)-273.15' "
    "  '(ev_hPa)=(6.1094_hPa)·EXP(17.625·Twc/(Twc+243.04))-0.00066·(1+0.00115·Twc)·(Pair_hPa)·(Tc-Twc)' "
    "  '(es_hPa)=(6.1094_hPa)·EXP(17.625·Tc/(Tc+243.04))' "
    "  '(ev_hPa)=RH·(es_hPa)' "
    "}",
    "Meteorology/Comfort Indices", nullptr,
    // Index of 2001, in its Canadian form: °C and km/h at 10 m
    "Wind Chill",  "{ "
    "  'Tc=(Tair_K)/(1_K)-273.15' "
    "  'Vkh=(WS_(km/h))/(1_(km/h))' "
    "  '(Twch_°C)=(1_°C)·(13.12+0.6215·Tc-11.37·Vkh^0.16+0.3965·Tc·Vkh^0.16)' "
    "}",
    "Humidex",  "{ "
    "  'Tc=(Tair_K)/(1_K)-273.15' "
    "  'Tdc=(Tdp_K)/(1_K)-273.15' "
    "  '(Hmdx_°C)=(1_°C)·(Tc+0.5555·(6.11·EXP(5417.7530·(1/273.16-1/(Tdc+273.15)))-10))' "
    "}",
    "Meteorology/Pressure & Stability", nullptr,
    "Hypsometric Equation",  "{ "
    "  '(Hsc_m)=ⒸR·(Tvl_K)/((28.9644_(g/mol))·Ⓒg)' "
    "  '(Δz_m)=(Hsc_m)·LN((Plo_hPa)/(Pup_hPa))' "
    "}",
    // 34.1632 K/km = g0·M0/R* of the U.S. Standard Atmosphere 1976
    "Barometric Formula",  "{ "
    "  'kb=34.1632/((Γenv_(K/km))/(1_(K/km)))' "
    "  '(Pz_hPa)=(P0_hPa)·(1-(Γenv_(K/km))·(zh_km)/(T0_K))^kb' "
    "}",
    "Sea Level Pressure",  "{ "
    "  'Tc=(Tair_K)/(1_K)-273.15' "
    "  '(Tmn_K)=(1_K)·(Tc+273.15)+(3.25_(K/km))·(Hstn_km)' "
    "  '(Hsc_m)=ⒸR·(Tmn_K)/((28.9644_(g/mol))·Ⓒg)' "
    "  '(Psl_hPa)=(Pair_hPa)·EXP((Hstn_m)/(Hsc_m))' "
    "}",
    "Altimeter Setting",  "{ "
    "  '(Pair_hPa)=(QNH_hPa)·((288-0.0065·(Hstn_m)/(1_m))/288)^5.2561' "
    "}",
    "Potential Temperature",  "{ "
    "  'Tc=(Tair_K)/(1_K)-273.15' "
    "  '(θpt_K)=(1_K)·(Tc+273.15)·((1000_hPa)/(Pair_hPa))^0.286' "
    "}",
    // Plain numbers: g = 9.8067 m/s², Hv = 2501000 J/kg, cpd = 1003.5,
    // Rsd = 287 and Rsw = 461.5 J/(kg·K); 9806.7 is g in m/s² per km
    "Lapse Rates",  "{ "
    "  'Tc=(Tair_K)/(1_K)-273.15' "
    "  'TK=Tc+273.15' "
    "  '(es_hPa)=(6.1094_hPa)·EXP(17.625·Tc/(Tc+243.04))' "
    "  'rsat=0.622·(es_hPa)/((Pair_hPa)-(es_hPa))' "
    "  '(Γdry_(K/km))=(9806.7_(K/km))/1003.5' "
    "  '(Γsat_(K/km))=(9806.7_(K/km))·(1+2501000·rsat/(287·TK))/(1003.5+2501000^2·rsat/(461.5·(TK)^2))' "
    "}",
    // Rule of Espy, in meters; Cloud Base of Aeronautics is the same in feet
    "Cloud Base Height",  "{ "
    "  'Tc=(Tair_K)/(1_K)-273.15' "
    "  'Tdc=(Tdp_K)/(1_K)-273.15' "
    "  '(Hcb_m)=(125_m)·(Tc-Tdc)' "
    "}",
    "Meteorology/Wind", nullptr,
    "Geostrophic Wind",  "{ "
    "  '(fcor_(1/s))=2·(7.2921E-5_(1/s))·SIN(lat_°)' "
    "  '(Vgeo_(m/s))=(ΔP_Pa)/((fcor_(1/s))·(ρa_(kg/m^3))·(Δn_m))' "
    "}",
    "Rossby Number",  "{ "
    "  '(fcor_(1/s))=2·(7.2921E-5_(1/s))·SIN(lat_°)' "
    "  'Ro·(Lcar_m)·(fcor_(1/s))=(Ucar_(m/s))' "
    "}",
    "Log Wind Profile",  "{ "
    "  '(WS2_(m/s))·LN(((z1_m)-(dzp_m))/(z0_m))=(WS1_(m/s))·LN(((z2_m)-(dzp_m))/(z0_m))' "
    "  '(ufr_(m/s))·LN(((z1_m)-(dzp_m))/(z0_m))=0.41·(WS1_(m/s))' "
    "}",
    "Wind Power Law",  "{ "
    "  '(WS2_(m/s))=(WS1_(m/s))·((z2_m)/(z1_m))^αw' "
    "}",
    "Wind Power",  "{ "
    "  '(Arot_m^2)=Ⓒπ·(Drot_m)^2/4' "
    "  '(Pwd_kW)=0.5·(ρa_(kg/m^3))·(Arot_m^2)·(WS_(m/s))^3' "
    "  '(Pbetz_kW)=(16/27)·(Pwd_kW)' "
    "  '(Ptb_kW)=Cpw·(Pwd_kW)' "
    "}",
    "Beaufort Scale",  "{ "
    "  '(WS_(m/s))=(0.836_(m/s))·Bft^1.5' "
    "}",
    "Meteorology/Sun & Rain", nullptr,
    "Solar Declination",  "{ "
    "  '(δsun_°)=-ASIN(0.39779·COS((0.98565_°)·(Nday+10)+(1.914_°)·SIN((0.98565_°)·(Nday-2))))' "
    "}",
    "Sun Elevation",  "{ "
    "  '(hnoon_°)=90_°-(lat_°)+(δsun_°)' "
    "  '(hsun_°)=ASIN(SIN(lat_°)·SIN(δsun_°)+COS(lat_°)·COS(δsun_°)·COS(Hang_°))' "
    "}",
    // Explicit forms with ACOS: one root only, between 0° and 180°
    "Day Length",  "{ "
    "  '(H0_°)=ACOS(-TAN(lat_°)·TAN(δsun_°))' "
    "  '(Dlen_h)=2·(H0_°)/(15_°/h)' "
    "  '(H0r_°)=ACOS((SIN(-0.833_°)-SIN(lat_°)·SIN(δsun_°))/(COS(lat_°)·COS(δsun_°)))' "
    "  '(Dlenr_h)=2·(H0r_°)/(15_°/h)' "
    "}",
    "Insolation",  "{ "
    "  '(H0_°)=ACOS(-TAN(lat_°)·TAN(δsun_°))' "
    "  '(Qday_(W/m^2))=(S0_(W/m^2))/Ⓒπ·dr2·((H0_r)/(1_r)·SIN(lat_°)·SIN(δsun_°)+COS(lat_°)·COS(δsun_°)·SIN(H0_°))' "
    "}",
    "Radar Rain Rate",  "{ "
    "  'Rmm=(Rain_(mm/h))/(1_(mm/h))' "
    "  'Zrad=200·Rmm^1.6' "
    "  'Zrad=10^(dBZ/10)' "
    "}",
    "Raindrop Sizes",  "{ "
    "  'Rmm=(Rain_(mm/h))/(1_(mm/h))' "
    "  '(Λmp_(1/mm))=(4.1_(1/mm))·Rmm^-0.21' "
    "  '(Ndr_(1/(m^3*mm)))=(8000_(1/(m^3*mm)))·EXP(-(Λmp_(1/mm))·(Ddr_mm))' "
    "}",

    // ------------------------------------------------------------------------
    "Climatology", nullptr,
    // ------------------------------------------------------------------------
    // Radiative balance, forcing and sensitivity, carbon and methane budgets,
    // emission metrics, Kaya identity and sea level. Absolute temperatures
    // and warmings are in K. The abundances of the gases are plain numbers,
    // in ppm for CO2 and in ppb for CH4 and N2O, since ppm and ppb are not
    // units.
    "Climatology/Radiative Balance", nullptr,
    "Equilibrium Temperature",  "{ "
    "  '(Fabs_(W/m^2))=(S0_(W/m^2))·(1-Abond)/4' "
    "  '(Fabs_(W/m^2))=Ⓒσ·(Te_K)^4' "
    "}",
    "Greenhouse Layer",  "{ "
    "  '(Ts_K)=(Te_K)·(2/(2-εatm))^0.25' "
    "  '(Tatm_K)=(Ts_K)/2^0.25' "
    "}",
    "Greenhouse Layers",  "{ "
    "  '(Ts_K)=(Te_K)·(Nlay+1)^0.25' "
    "}",
    "Climatology/Forcing & Sensitivity", nullptr,
    "CO2 Forcing",  "{ "
    "  '(ΔFc_(W/m^2))=(5.35_(W/m^2))·LN(Cco2/Cref)' "
    "}",
    // Expressions of IPCC AR6 (Meinshausen et al. 2020), as published by NOAA
    // for its Annual Greenhouse Gas Index: abundances of 1750 are 278.3 ppm,
    // 729.2 ppb and 270.1 ppb; 1.05, 0.86 and 1.07 make the forcings effective
    "CO2 Effective Forcing",  "{ "
    "  'αc=5.2488-2.48E-7·(Cco2-278.3)^2+7.59E-4·(Cco2-278.3)-2.15E-3·Nn2o^0.5' "
    "  '(ΔFc_(W/m^2))=(1.05_(W/m^2))·αc·LN(Cco2/278.3)' "
    "}",
    "Methane Forcing",  "{ "
    "  '(ΔFm_(W/m^2))=(0.86_(W/m^2))·(0.045194-8.96E-5·Mch4^0.5-1.25E-4·Nn2o^0.5)·(Mch4^0.5-729.2^0.5)' "
    "}",
    "Nitrous Oxide Forcing",  "{ "
    "  '(ΔFn_(W/m^2))=(1.07_(W/m^2))·(0.12173-3.42E-4·Cco2^0.5+2.546E-4·Nn2o^0.5-2.44E-4·Mch4^0.5)·(Nn2o^0.5-270.1^0.5)' "
    "}",
    "Climate Sensitivity",  "{ "
    "  '(λcs_(K*m^2/W))=(ECS_K)/(F2x_(W/m^2))' "
    "  '(ΔTeq_K)=(λcs_(K*m^2/W))·(ΔF_(W/m^2))' "
    "}",
    // IPCC AR6 WGI, Box 7.1 (equation 7.1) and section 7.5.2.1
    "Energy Budget",  "{ "
    "  '(ΔN_(W/m^2))=(ΔF_(W/m^2))+(αfb_(W/(m^2*K)))·(ΔT_K)' "
    "  '(ECS_K)=-(F2x_(W/m^2))/(αfb_(W/(m^2*K)))' "
    "  '(TCR_K)=(F2x_(W/m^2))·(ΔT_K)/(ΔF_(W/m^2))' "
    "}",
    // One-box model: 4.184E6 J/(m^3.K) is the heat capacity of water
    "Warming Response",  "{ "
    "  '(λcs_(K*m^2/W))=(ECS_K)/(F2x_(W/m^2))' "
    "  '(Chc_(J/(m^2*K)))=(4.184E6_(J/(m^3*K)))·(hmix_m)' "
    "  '(τcl_yr)=(Chc_(J/(m^2*K)))·(λcs_(K*m^2/W))' "
    "  '(ΔTs_K)=(λcs_(K*m^2/W))·(ΔF_(W/m^2))·(1-EXP(-(tyr_yr)/(τcl_yr)))' "
    "}",
    "Climatology/Carbon & Methane", nullptr,
    // Global Carbon Budget: 1 ppm = 2.124 GtC, 1 GtC = 3.664 GtCO2
    "Carbon Units",  "{ "
    "  '(mC_Gt)=(2.124_Gt)·ΔCppm' "
    "  '(mCO2_Gt)=3.664·(mC_Gt)' "
    "}",
    "Carbon Budget",  "{ "
    "  '(Efos_(Gt/yr))+(Eluc_(Gt/yr))=(Gatm_(Gt/yr))+(Soc_(Gt/yr))+(Sld_(Gt/yr))+(Bim_(Gt/yr))' "
    "  'AF·((Efos_(Gt/yr))+(Eluc_(Gt/yr)))=(Gatm_(Gt/yr))' "
    "}",
    "Remaining Carbon Budget",  "{ "
    "  '(tleft_yr)=(Brem_Gt)/(Eann_(Gt/yr))' "
    "}",
    // TCRE of IPCC AR6 WGI (SPM D.1.1): 0.45 K per 1000 GtCO2 is 0.45_mK/Gt
    "Cumulative Emissions",  "{ "
    "  '(ΔTce_K)=(TCRE_(mK/Gt))·(Ecum_Gt)' "
    "}",
    "Methane Budget",  "{ "
    "  '(dBch4_(Tg/yr))=(Ech4_(Tg/yr))-(Lch4_(Tg/yr))' "
    "  '(Bch4_Tg)=(kch4_Tg)·Mch4' "
    "  '(τch4_yr)=(Bch4_Tg)/(Lch4_(Tg/yr))' "
    "  '(dBch4_(Tg/yr))=(kch4_Tg)·(Mgro_(1/yr))' "
    "}",
    "Methane Decay",  "{ "
    "  'Mex=Mex0·EXP(-(tyr_yr)/(τpert_yr))' "
    "}",
    "Climatology/Emission Metrics", nullptr,
    "CO2 Equivalent",  "{ "
    "  '(mCO2e_Gt)=GWP·(mgas_Tg)' "
    "}",
    // GWP* as in IPCC AR6 WGI, section 7.6.1.4, footnote 2 (Smith et al. 2021)
    "Warming Equivalent",  "{ "
    "  '(Ewe_(Gt/yr))=GWP·(0.28·(Eslg_(Tg/yr))+4.24·((Eslg_(Tg/yr))-(Eold_(Tg/yr))))' "
    "}",
    "Climatology/Kaya", nullptr,
    // Plain numbers: persons, $/person/yr, MJ/$, kg/MJ; 1E-12 turns kg into Gt
    "Kaya Identity",  "{ "
    "  '(Fco2_(Gt/yr))=(1E-12_(Gt/yr))·Pop·gpc·eint·cint' "
    "}",
    "Kaya Growth",  "{ "
    "  'gFco2=gPop+ggpc+geint+gcint' "
    "  'Xend=Xini·(1+gX/100)^nyr' "
    "}",
    "Climatology/Sea Level", nullptr,
    "Ocean Thermal Expansion",  "{ "
    "  '(Δhsl_mm)=(αsw_(1/K))·(ΔTw_K)·(hw_m)' "
    "}",
    "Ice Melt",  "{ "
    "  '(Aoc_km^2)=4·Ⓒπ·foc·(Rpl_km)^2' "
    "  '(mice_Gt)=(1000_kg/m^3)·(Aoc_km^2)·(Δsl_mm)' "
    "  '(mice_Gt)=(ρice_(kg/m^3))·(Vice_km^3)' "
    "}",

    // As of 24-11-12: Total 695 vars, 614 eqns, 163 sims in 18 sections (eqns: 614/315=1.95; vars: 693/397=1.75 )
    // As of 24-12-11: Total 724 vars, 644 eqns, 182 sims in 158 subsections, 18 sections (644/315=2.04; 724/397=1.82)
    // As of 24-12-18: Total 725 vars, 669 eqns, 188 sims in 158 subsections, 18 sections (669/315=2.12; 725/397=1.83)

    // ------------------------------------------------------------------------
    "Math", nullptr,
    "Math/Probability", nullptr,
    //T#*: 30 vars 203 eqns 38 sims 32 secs
    // ------------------------------------------------------------------------
    //   Probability distributions. Design: Jean Wilson
    //   Co-authors & programming: Claude Code (Anthropic)
    //
    //   ORDERING RULE: a tautological line such as 'x=x' exists only to give a
    //   menu key to a name that would otherwise collide with a constant.  Such
    //   lines must ALWAYS come after the equations that really define the
    //   quantities: the solver keeps the first eligible equation.
    //
    //   FORBIDDEN NAMES, because they resolve to constants: sigma, alpha, k,
    //   gamma, g.  Hence sigma -> sx, alpha -> ap, k -> sh, gamma -> sc.

    "Norml",  "{ "
    "  'CDF=0.5*(1+erf((X-μ)/(sx*√(2))))' "
    "  'PDF=1/(sx*√(2*Ⓒπ))*EXP(-((X-μ)²)/(2*sx²))' "
    "  'CDFc=0.5*erfc((X-μ)/(sx*√(2)))' "
    "  'μ=μ' "
    "  'sx=sx' "
    "}",

    "LgNrm",  "{ "
    "  'CDF=IFTE(X≤0;0;0.5*(1+erf((LN(X)-μl)/(σl*√(2)))))' "
    "  'PDF=IFTE(X≤0;0;1/(X*σl*√(2*Ⓒπ))*EXP(-((LN(X)-μl)^2)/(2*(σl^2))))' "
    "  'CDFc=IFTE(X≤0;1;0.5*erfc((LN(X)-μl)/(σl*√(2))))' "
    "  'μl=μl' "
    "  'σl=σl' "
    "  'μ=EXP(μl+(σl^2)/2)' "
    "  'sx=√((EXP(σl^2)-1)*EXP(2*μl+σl^2))' "
    "}",

    "Expon",  "{ "
    "  'CDF=IFTE(X<0;0;1-EXP(-λ*X))' "
    "  'PDF=IFTE(X<0;0;λ*EXP(-λ*X))' "
    "  'CDFc=IFTE(X<0;1;EXP(-λ*X))' "
    "  'λ=λ' "
    "  'μ=1/λ' "
    "  'sx=1/λ' "
    "}",

    "Weibl",  "{ "
    "  'CDF=IFTE(X<0;0;1-EXP(-((X/λ)^sh)))' "
    "  'PDF=IFTE(X<0;0;(sh/λ)*((X/λ)^(sh-1))*EXP(-((X/λ)^sh)))' "
    "  'CDFc=IFTE(X<0;1;EXP(-((X/λ)^sh)))' "
    "  'sh=sh' "
    "  'λ=λ' "
    "  'μ=λ*Γ(1+1/sh)' "
    "  'sx=λ*√(Γ(1+2/sh)-Γ(1+1/sh)^2)' "
    "}",

    "Rayleigh",  "{ "
    "  'CDF=IFTE(X<0;0;1-EXP(-(X^2)/(2*(s^2))))' "
    "  'PDF=IFTE(X<0;0;(X/(s^2))*EXP(-(X^2)/(2*(s^2))))' "
    "  'CDFc=IFTE(X<0;1;EXP(-(X^2)/(2*(s^2))))' "
    "  's=s' "
    "  'μ=s*√(Ⓒπ/2)' "
    "  'sx=s*√(2-Ⓒπ/2)' "
    "}",

    "Logis",  "{ "
    "  'CDF=1/(1+EXP(-(X-μ)/s))' "
    "  'PDF=EXP(-(X-μ)/s)/(s*((1+EXP(-(X-μ)/s))^2))' "
    "  'CDFc=1/(1+EXP((X-μ)/s))' "
    "  'μ=μ' "
    "  's=s' "
    "  'sx=s*Ⓒπ/√(3)' "
    "}",

    "Pareto",  "{ "
    "  'CDF=IFTE(X<xm;0;1-(xm/X)^ap)' "
    "  'PDF=IFTE(X<xm;0;ap*(xm^ap)/(X^(ap+1)))' "
    "  'CDFc=IFTE(X<xm;1;(xm/X)^ap)' "
    "  'xm=xm' "
    "  'ap=ap' "
    "  'μ=IFTE(ap>1;ap*xm/(ap-1);Ⓒ∞)' "
    "  'sx=IFTE(ap>2;(xm/(ap-1))*√(ap/(ap-2));IFTE(ap>1;Ⓒ∞;Ⓒ?))' "
    "}",

    "Cauch",  "{ "
    "  'CDF=0.5+2*UVAL(UBASE(ATAN((X-x0)/sc)))' "
    "  'PDF=1/(Ⓒπ*sc*(1+((X-x0)/sc)^2))' "
    "  'CDFc=0.5-2*UVAL(UBASE(ATAN((X-x0)/sc)))' "
    "  'x0=x0' "
    "  'sc=sc' "
    "  'μ=Ⓒ?' "
    "  'sx=Ⓒ?' "
    "}",

    "UnifCont",  "{ "
    "  'CDF=IFTE(X≤Xmin;0;IFTE(X≥Xmax;1;(X-Xmin)/(Xmax-Xmin)))' "
    "  'PDF=IFTE(X<Xmin;0;IFTE(X>Xmax;0;1/(Xmax-Xmin)))' "
    "  'CDFc=1-CDF' "
    "  'Xmin=Xmin' "
    "  'Xmax=Xmax' "
    "  'μ=(Xmax+Xmin)/2' "
    "  'sx=(Xmax-Xmin)/√(12)' "
    "}",

    "TriSym",  "{ "
    "  'CDF=IFTE(X≤Xmin;0;IFTE(X≤(Xmax+Xmin)/2;2*(X-Xmin)²/(Xmax-Xmin)²;IFTE(X≤Xmax;1-2*(Xmax-X)²/(Xmax-Xmin)²;1)))' "
    "  'PDF=IFTE(ABS(X-(Xmax+Xmin)/2)>(Xmax-Xmin)/2;0;4*((Xmax-Xmin)/2-ABS(X-(Xmax+Xmin)/2))/(Xmax-Xmin)²)' "
    "  'CDFc=1-CDF' "
    "  'Xmin=Xmin' "
    "  'Xmax=Xmax' "
    "  'μ=(Xmax+Xmin)/2' "
    "  'sx=(Xmax-Xmin)/√(24)' "
    "}",

    "Chi2",  "{ "
    "  'CDF=IFTE(X≤0;0;GammaP(df/2;X/2))' "
    "  'PDF=IFTE(X≤0;0;(X^(df/2-1))*EXP(-X/2)/((2^(df/2))*Γ(df/2)))' "
    "  'CDFc=1-CDF' "
    "  'df=df' "
    "  'μ=df' "
    "  'sx=√(2*df)' "
    "}",

    "Beta",  "{ "
    "  'CDF=IFTE(X≤0;0;IFTE(X≥1;1;BetaI(a;b;X)))' "
    "  'PDF=IFTE(X≤0;0;IFTE(X≥1;0;(Γ(a+b)/(Γ(a)*Γ(b)))*(X^(a-1))*((1-X)^(b-1))))' "
    "  'CDFc=1-CDF' "
    "  'a=a' "
    "  'b=b' "
    "  'μ=a/(a+b)' "
    "  'sx=√(a*b/(((a+b)^2)*(a+b+1)))' "
    "}",


    "Phit",  "{ "
    "  'CDF=0.5*(1+erf(X/√(2)))' "
    "  'PDF=EXP(-(X^2)/2)/√(2*Ⓒπ)' "
    "  'CDFc=0.5*erfc(X/√(2))' "
    "  'μ=0' "
    "  'sx=1' "
    "}",

    "TriRight",  "{ "
    "  'CDF=IFTE(X≤Xmin;0;IFTE(X≥Xmax;1;((X-Xmin)^2)/((Xmax-Xmin)^2)))' "
    "  'PDF=IFTE(X<Xmin;0;IFTE(X>Xmax;0;2*(X-Xmin)/((Xmax-Xmin)^2)))' "
    "  'CDFc=1-CDF' "
    "  'Xmin=Xmin' "
    "  'Xmax=Xmax' "
    "  'μ=(Xmin+2*Xmax)/3' "
    "  'sx=(Xmax-Xmin)/√(18)' "
    "}",

    "TriLeft",  "{ "
    "  'CDF=IFTE(X≤Xmin;0;IFTE(X≥Xmax;1;1-((Xmax-X)^2)/((Xmax-Xmin)^2)))' "
    "  'PDF=IFTE(X<Xmin;0;IFTE(X>Xmax;0;2*(Xmax-X)/((Xmax-Xmin)^2)))' "
    "  'CDFc=1-CDF' "
    "  'Xmin=Xmin' "
    "  'Xmax=Xmax' "
    "  'μ=(2*Xmin+Xmax)/3' "
    "  'sx=(Xmax-Xmin)/√(18)' "
    "}",

    "TriAsym",  "{ "
    "  'CDF=IFTE(X≤Xmin;0;IFTE(X≤xp;((X-Xmin)^2)/((Xmax-Xmin)*(xp-Xmin));IFTE(X≤Xmax;1-((Xmax-X)^2)/((Xmax-Xmin)*(Xmax-xp));1)))' "
    "  'PDF=IFTE(X<Xmin;0;IFTE(X≤xp;2*(X-Xmin)/((Xmax-Xmin)*(xp-Xmin));IFTE(X≤Xmax;2*(Xmax-X)/((Xmax-Xmin)*(Xmax-xp));0)))' "
    "  'CDFc=1-CDF' "
    "  'Xmin=Xmin' "
    "  'Xmax=Xmax' "
    "  'xp=xp' "
    "  'μ=(Xmin+Xmax+xp)/3' "
    "  'sx=√((Xmin^2+Xmax^2+xp^2-Xmin*Xmax-Xmin*xp-Xmax*xp)/18)' "
    "}",

    "UShape",  "{ "
    "  'CDF=IFTE(X≤Xmin;0;IFTE(X≥Xmax;1;4*UVAL(UBASE(ASIN(√((X-Xmin)/(Xmax-Xmin)))))))' "
    "  'PDF=IFTE(X≤Xmin;0;IFTE(X≥Xmax;0;1/(Ⓒπ*√((X-Xmin)*(Xmax-X)))))' "
    "  'CDFc=1-CDF' "
    "  'Xmin=Xmin' "
    "  'Xmax=Xmax' "
    "  'μ=(Xmin+Xmax)/2' "
    "  'sx=(Xmax-Xmin)/√(8)' "
    "}",

    "GEV",  "{ "
    // Beyond the bound x0-sc/xi, the density is 0 and CDF is 0 or 1
    "  'CDF=IFTE(xi*(X-x0)/sc≤-1;IFTE(xi>0;0;1);EXP(-IFTE(ABS(xi)<0.000000001;EXP(-(X-x0)/sc);(1+xi*(X-x0)/sc)^(-1/xi))))' "
    "  'PDF=IFTE(xi*(X-x0)/sc≤-1;0;(IFTE(ABS(xi)<0.000000001;EXP(-(X-x0)/sc);(1+xi*(X-x0)/sc)^(-1/xi))^(xi+1))*EXP(-IFTE(ABS(xi)<0.000000001;EXP(-(X-x0)/sc);(1+xi*(X-x0)/sc)^(-1/xi)))/sc)' "
    "  'CDFc=1-CDF' "
    "  'x0=x0' "
    "  'sc=sc' "
    "  'xi=xi' "
    "  'μ=IFTE(ABS(xi)<0.000000001;x0+sc*0.5772156649015329;x0+sc*(Γ(1-xi)-1)/xi)' "
    "  'sx=IFTE(ABS(xi)<0.000000001;sc*Ⓒπ/√(6);sc*√(Γ(1-2*xi)-Γ(1-xi)^2)/ABS(xi))' "
    "}",


    "Bernoulli",  "{ "
    "  'CDF=IFTE(X<0;0;IFTE(X<1;1-p;1))' "
    "  'PDF=IFTE(ABS(X)<0.5;1-p;IFTE(ABS(X-1)<0.5;p;0))' "
    "  'CDFc=1-CDF' "
    "  'p=p' "
    "  'μ=p' "
    "  'sx=√(p*(1-p))' "
    "}",

    "Binom",  "{ "
    "  'CDF=IFTE(X<0;0;IFTE(X≥nt;1;Σ(Jx;0;IP(X);COMB(nt;Jx)*(p^Jx)*((1-p)^(nt-Jx)))))' "
    "  'PDF=IFTE(X<0;0;IFTE(X>nt;0;COMB(nt;IP(X))*(p^IP(X))*((1-p)^(nt-IP(X)))))' "
    "  'CDFc=1-CDF' "
    "  'nt=nt' "
    "  'p=p' "
    "  'μ=nt*p' "
    "  'sx=√(nt*p*(1-p))' "
    "}",

    "Poiss",  "{ "
    "  'CDF=IFTE(X<0;0;IFTE(X>λ+40*√(λ);1;Σ(Jx;0;IP(X);(λ^Jx)*EXP(-λ)/Jx!)))' "
    "  'PDF=IFTE(X<0;0;IFTE(X>λ+40*√(λ);0;(λ^IP(X))*EXP(-λ)/(IP(X)!)))' "
    "  'CDFc=1-CDF' "
    "  'λ=λ' "
    "  'μ=λ' "
    "  'sx=√(λ)' "
    "}",

    "Geom",  "{ "
    "  'CDF=IFTE(X<1;0;1-((1-p)^IP(X)))' "
    "  'PDF=IFTE(X<1;0;((1-p)^(IP(X)-1))*p)' "
    "  'CDFc=1-CDF' "
    "  'p=p' "
    "  'μ=1/p' "
    "  'sx=√(1-p)/p' "
    "}",

    "Hyper",  "{ "
    "  'CDF=IFTE(X<0;0;IFTE(X≥nd;1;Σ(Jx;0;IP(X);COMB(Ks;Jx)*COMB(Np-Ks;nd-Jx)/COMB(Np;nd))))' "
    "  'PDF=IFTE(X<0;0;IFTE(X>nd;0;COMB(Ks;IP(X))*COMB(Np-Ks;nd-IP(X))/COMB(Np;nd)))' "
    "  'CDFc=1-CDF' "
    "  'Np=Np' "
    "  'Ks=Ks' "
    "  'nd=nd' "
    "  'μ=nd*Ks/Np' "
    "  'sx=√(nd*(Ks/Np)*(1-Ks/Np)*(Np-nd)/(Np-1))' "
    "}",

    "UnifDis",  "{ "
    "  'CDF=IFTE(X<Xmin;0;IFTE(X≥Xmax;1;(IP(X)-Xmin+1)/(Xmax-Xmin+1)))' "
    "  'PDF=IFTE(X<Xmin;0;IFTE(X>Xmax;0;1/(Xmax-Xmin+1)))' "
    "  'CDFc=1-CDF' "
    "  'Xmin=Xmin' "
    "  'Xmax=Xmax' "
    "  'μ=(Xmax+Xmin)/2' "
    "  'sx=√((((Xmax-Xmin+1)^2)-1)/12)' "
    "}",

    "Gamma",  "{ "
    "  'CDF=IFTE(X≤0;0;GammaP(a;X/sc))' "
    "  'PDF=IFTE(X≤0;0;(X^(a-1))*EXP(-X/sc)/((sc^a)*Γ(a)))' "
    "  'CDFc=1-CDF' "
    "  'a=a' "
    "  'sc=sc' "
    "  'μ=a*sc' "
    "  'sx=√(a)*sc' "
    "}",

    "NormTrunc",  "{ "
    "  'CDF=IFTE(X≤Xmin;0;IFTE(X≥Xmax;1;(erf((X-x0)/(sc*√(2)))-erf((Xmin-x0)/(sc*√(2))))/(erf((Xmax-x0)/(sc*√(2)))-erf((Xmin-x0)/(sc*√(2))))))' "
    "  'PDF=IFTE(X<Xmin;0;IFTE(X>Xmax;0;(EXP(-(((X-x0)/sc)^2)/2)/(sc*√(2*Ⓒπ)))/(0.5*(erf((Xmax-x0)/(sc*√(2)))-erf((Xmin-x0)/(sc*√(2)))))))' "
    "  'CDFc=1-CDF' "
    "  'x0=x0' "
    "  'sc=sc' "
    "  'Xmin=Xmin' "
    "  'Xmax=Xmax' "
    "  'μ=x0+sc*((EXP(-(((Xmin-x0)/sc)^2)/2)/√(2*Ⓒπ))-(EXP(-(((Xmax-x0)/sc)^2)/2)/√(2*Ⓒπ)))/(0.5*(erf((Xmax-x0)/(sc*√(2)))-erf((Xmin-x0)/(sc*√(2)))))' "
    "  'sx=sc*√(1+(((Xmin-x0)/sc)*(EXP(-(((Xmin-x0)/sc)^2)/2)/√(2*Ⓒπ))-((Xmax-x0)/sc)*(EXP(-(((Xmax-x0)/sc)^2)/2)/√(2*Ⓒπ)))/(0.5*(erf((Xmax-x0)/(sc*√(2)))-erf((Xmin-x0)/(sc*√(2)))))-(((EXP(-(((Xmin-x0)/sc)^2)/2)/√(2*Ⓒπ))-(EXP(-(((Xmax-x0)/sc)^2)/2)/√(2*Ⓒπ)))/(0.5*(erf((Xmax-x0)/(sc*√(2)))-erf((Xmin-x0)/(sc*√(2))))))^2)' "
    "}",

    "NegBinom",  "{ "
    "  'CDF=IFTE(X<0;0;IFTE(X>rs*(1-p)/p+40*√(rs*(1-p))/p;1;Σ(Jx;0;IP(X);COMB(Jx+rs-1;Jx)*(p^rs)*((1-p)^Jx))))' "
    "  'PDF=IFTE(X<0;0;IFTE(X>rs*(1-p)/p+40*√(rs*(1-p))/p;0;COMB(IP(X)+rs-1;IP(X))*(p^rs)*((1-p)^IP(X))))' "
    "  'CDFc=1-CDF' "
    "  'rs=rs' "
    "  'p=p' "
    "  'μ=rs*(1-p)/p' "
    "  'sx=√(rs*(1-p))/p' "
    "}",


    "Student",  "{ "
    "  'CDF=IFTE(X<0;0.5*BetaI(df/2;0.5;df/(df+X^2));1-0.5*BetaI(df/2;0.5;df/(df+X^2)))' "
    "  'PDF=Γ((df+1)/2)/(√(df*Ⓒπ)*Γ(df/2))*((1+(X^2)/df)^(-(df+1)/2))' "
    "  'CDFc=1-CDF' "
    "  'df=df' "
    "  'μ=IFTE(df>1;0;Ⓒ?)' "
    "  'sx=IFTE(df>2;√(df/(df-2));Ⓒ?)' "
    "}",

    "Fisher",  "{ "
    "  'CDF=IFTE(X≤0;0;BetaI(dfn/2;dfd/2;dfn*X/(dfn*X+dfd)))' "
    "  'PDF=IFTE(X≤0;0;(Γ((dfn+dfd)/2)/(Γ(dfn/2)*Γ(dfd/2)))*((dfn/dfd)^(dfn/2))*(X^(dfn/2-1))*((1+dfn*X/dfd)^(-(dfn+dfd)/2)))' "
    "  'CDFc=1-CDF' "
    "  'dfn=dfn' "
    "  'dfd=dfd' "
    "  'μ=IFTE(dfd>2;dfd/(dfd-2);Ⓒ?)' "
    "  'sx=IFTE(dfd>4;√(2*(dfd^2)*(dfn+dfd-2)/(dfn*((dfd-2)^2)*(dfd-4)));Ⓒ?)' "
    "}",

    "Levy",  "{ "
    "  'CDF=IFTE(X≤x0;0;erfc(√(sc/(2*(X-x0)))))' "
    "  'PDF=IFTE(X≤x0;0;√(sc/(2*Ⓒπ))*EXP(-sc/(2*(X-x0)))/((X-x0)^1.5))' "
    "  'CDFc=IFTE(X≤x0;1;1-erfc(√(sc/(2*(X-x0)))))' "
    "  'x0=x0' "
    "  'sc=sc' "
    "  'μ=Ⓒ∞' "
    "  'sx=Ⓒ∞' "
    "}",

};
//   clang-format on


static runtime &invalid_equation_error()
// ----------------------------------------------------------------------------
//    Return the error message for invalid equations
// ----------------------------------------------------------------------------
{
    return rt.invalid_equation_error();
}


static bool show_builtin_equations()
// ----------------------------------------------------------------------------
//   Show the builtin equations
// ----------------------------------------------------------------------------
{
    return Settings.ShowBuiltinEquations();
}


const equation::config equation::equations =
// ----------------------------------------------------------------------------
//  Define the configuration for the equations
// ----------------------------------------------------------------------------
{
    .menu_help      = "",
    .help           = "",
    .prefix         = U'Ⓔ',
    .type           = ID_equation,
    .first_menu     = ID_EquationsMenu00,
    .last_menu      = ID_EquationsMenu99,
    .name           = ID_equation_menu_name,
    .value          = ID_equation_menu_value,
    .command        = ID_equation_menu_solver,
    .file           = "config/equations.csv",
    .library        = "library",
    .builtins       = basic_equations,
    .nbuiltins      = sizeof(basic_equations) / sizeof(*basic_equations),
    .vlabel         = "Equation",
    .clabel         = "Solve",
    .error          = invalid_equation_error,
    .show_builtins  = show_builtin_equations,
    .stack_prefix   = false,
};



// ==========================================================================
//   Equation Library - census
//   As of 2026-12-07, with all the pull requests open on that day merged, up
//   to the Meteorology (#1933) and Climatology (#1936) sections. The HP 50g
//   has 315 equations and 397 variables.
// --------------------------------------------------------------------------
//     Sections                             28
//     Subsections                         509
//     Equations                          1798   (5.71 x HP 50g)
//     Variables                          1821   (4.59 x HP 50g)
//     Simulations (ROOT examples)         628
//     Figures of the help                 177
// --------------------------------------------------------------------------
//   Variables by section
//   (from doc/calc-help/equations.md; each name is counted once per section
//   that uses it - the same name recurring in another section is expected and
//   counted again, since every section carries its own variable list.)
// --------------------------------------------------------------------------
//     Columns and Beams                    20
//     Electricity                          78
//     Fluids                               30
//     Force and Energy                     37
//     Gases                                38
//     Heat Transfer                        31
//     Magnetism                            28
//     Motion                               38
//     Optics                               40
//     Oscillations                         25
//     Plane Geometry                       21
//     Solid Geometry                       12
//     Solid State Devices                  54
//     Stress Analysis                      28
//     Waves                                40
//     Relativity                          109
//     Modern Physics                       42
//     Nuclear Physics                      52
//     Chemistry                           178
//     Finance                               6
//     Rocketry                            110
//     Geocentric / Stationary              54
//     Geocentric / Trajectory              80
//     Heliocentric / Stationary            12
//     Heliocentric / Trajectory           128
//     Probability                          30
//     Navigation                           41
//     Celestial Navigation                 23
//     Flight Management                    84
//     Performance                          78
//     Design                              103
//     Meteorology                          84
//     Climatology                          87
// --------------------------------------------------------------------------
//     GRAND TOTAL                        1821
// ==========================================================================
//   Function Library - census
//   As of 2026-12-07, on the same tree. A worked example is a block of code
//   of the help that calls at least one entry of the library; it is counted
//   in the section of the first entry it calls, and it is checked when the
//   test suite compares its result with the expected one.
// --------------------------------------------------------------------------
//     Sections                             17
//     Submenus                             70
//     Entries                             507
//     Worked examples of the help         657
//       checked by the test suite         589
// --------------------------------------------------------------------------
//     Section                    Entries  Examples   Checked
// --------------------------------------------------------------------------
//     Secrets                          2         0         0
//     Physics                          2         0         0
//     Astronomy                       38        48        39
//     Astronautics                    21        10        10
//     Demo                            51        28         4
//     Probability                    267       277       276
//     StatTests                       17        17        17
//     Uncertainty                     36       156       125
//     Missions                         9         9         9
//     Configs                          4         0         0
//     Navigation                      25        40        40
//     Celestial Navigation             6         9         9
//     Aeronautics                     10        24        22
//     Chemistry                        8        10         9
//     Phyphox                          3        11        11
//     Meteorology                      2         9         9
//     Climatology                      6         9         9
// --------------------------------------------------------------------------
//     TOTAL                          507       657       589
// ==========================================================================

// ============================================================================
//
//   Menu implementation
//
// ============================================================================

PARSE_BODY(equation)
// ----------------------------------------------------------------------------
//    Skip, the actual parsing is done in the symbol parser
// ----------------------------------------------------------------------------
{
    return do_parsing(equations, p);
}


EVAL_BODY(equation)
// ----------------------------------------------------------------------------
//   Equations always evaluate to their value
// ----------------------------------------------------------------------------
{
    object_g value = o->value();
    return rt.push(+value) ? OK : ERROR;
}


RENDER_BODY(equation)
// ----------------------------------------------------------------------------
//   Render the equation into the given buffer
// ----------------------------------------------------------------------------
{
    equation_g eq = o;
    do_rendering(equations, o, r);
    if (!r.editing() && Settings.ShowEquationBody())
    {
        if (object_g obj = eq->value())
        {
            r.put(':');
            obj->render(r);
        }
    }
    return r.size();
}


GRAPH_BODY(equation)
// ----------------------------------------------------------------------------
//   Render "normally"
// ----------------------------------------------------------------------------
{
    equation_g eq = o;
    if (Settings.ShowEquationBody())
    {
        if (object_g val = eq->value())
        {
            size_t namelen = 0;
            utf8 name = eq->name(&namelen);
            if (symbol_g namesym = symbol::make(name, namelen))
            {
                if (grob_g valg = val->graph(g))
                {
                    coord vv = g.voffset;
                    g.voffset = 0;
                    if (grob_g nameg = object::do_graph(+namesym, g))
                    {
                        coord nv = g.voffset;
                        g.voffset = 0;
                        if (grob_g r = expression::infix(g,
                                                         nv, nameg,
                                                         0, ":",
                                                         vv, valg))
                            return r;
                    }
                }
            }
        }
    }
    return object::do_graph(+eq, g);
}


HELP_BODY(equation)
// ----------------------------------------------------------------------------
//   Help topic for equations
// ----------------------------------------------------------------------------
{
    return o->do_instance_help(equation::equations);
}


MENU_BODY(equation_menu)
// ----------------------------------------------------------------------------
//   Build a equations menu
// ----------------------------------------------------------------------------
{
    return o->do_submenu(equation::equations, mi);
}


HELP_BODY(equation_menu)
// ----------------------------------------------------------------------------
//   Show the help for the given equation menu
// ----------------------------------------------------------------------------
{
    return o->do_menu_help(equation::equations, o);
}


MENU_BODY(EquationsMenu)
// ----------------------------------------------------------------------------
//   The equations menu is dynamically populated
// ----------------------------------------------------------------------------
{
    return equation::do_collection_menu(equation::equations, mi);
}


utf8 equation_menu::name(id type, size_t &len)
// ----------------------------------------------------------------------------
//   Return the name for a menu entry
// ----------------------------------------------------------------------------
{
    return do_name(equation::equations, type, len);
}


EVAL_BODY(equation_menu_name)
// ----------------------------------------------------------------------------
//   Put the name of a equation on the stack
// ----------------------------------------------------------------------------
{
    int key = ui.evaluating;
    if (constant_p cst = equation::do_key(equation::equations, key))
        if (equation_p eq = cst->as<equation>())
            if (rt.push(eq))
                return OK;
    if (!rt.error())
        rt.type_error();
    return ERROR;
}


INSERT_BODY(equation_menu_name)
// ----------------------------------------------------------------------------
//   Put the name of a equation in the editor
// ----------------------------------------------------------------------------
{
    int key = ui.evaluating;
    return ui.insert_softkey(key, " Ⓔ", " ", false);
}


HELP_BODY(equation_menu_name)
// ----------------------------------------------------------------------------
//   Put the help for a given equation name
// ----------------------------------------------------------------------------
{
    int key = ui.evaluating;
    rt.command(o);
    if (constant_p cst = equation::do_key(equation::equations, key))
        if (equation_p eq = cst->as<equation>())
            return eq->help();
    return utf8("Equations");
}


EVAL_BODY(equation_menu_value)
// ----------------------------------------------------------------------------
//   Put the value of a equation on the stack
// ----------------------------------------------------------------------------
{
    int key = ui.evaluating;
    if (constant_p cst = equation::do_key(equation::equations, key))
        if (equation_p eq = cst->as<equation>())
            if (object_p value = eq->value())
                if (rt.push(value))
                    return OK;
    if (!rt.error())
        rt.type_error();
    return ERROR;
}


INSERT_BODY(equation_menu_value)
// ----------------------------------------------------------------------------
//   Insert the value of a equation
// ----------------------------------------------------------------------------
{
    int key = ui.evaluating;
    if (object_p cstobj = equation::do_key(equation::equations, key))
        if (equation_p eq = cstobj->as<equation>())
            if (object_p value = eq->value())
                return ui.insert_object(value, " ", " ");
    return ERROR;
}


HELP_BODY(equation_menu_value)
// ----------------------------------------------------------------------------
//   Put the help for a given equation value
// ----------------------------------------------------------------------------
{
    return equation_menu_name::do_help(nullptr);
}


EVAL_BODY(equation_menu_solver)
// ----------------------------------------------------------------------------
//   Solve for a given equation
// ----------------------------------------------------------------------------
{
    int key = ui.evaluating;
    if (constant_p cst = equation::do_key(equation::equations, key))
        if (equation_p eq = cst->as<equation>())
            if (directory::store_here(static_object(ID_Equation), eq))
                if (const SolvingMenu *smenu =
                    object::static_object(ID_SolvingMenu)->as<SolvingMenu>())
                    return smenu->object::evaluate();
    if (!rt.error())
        rt.type_error();
    return ERROR;
}


INSERT_BODY(equation_menu_solver)
// ----------------------------------------------------------------------------
//   Insert the code in a program to solve a library equation
// ----------------------------------------------------------------------------
{
    int key = ui.evaluating;
    if (constant_p cst = equation::do_key(equation::equations, key))
        if (equation_p eq = cst->as<equation>())
            if (rt.push(eq))
                return ui.insert_object(eq, " ", " StEQ SolvingMenu ");
    return ERROR;
}


HELP_BODY(equation_menu_solver)
// ----------------------------------------------------------------------------
//   Put the help for a given equation value
// ----------------------------------------------------------------------------
{
    return equation_menu_name::do_help(nullptr);
}


COMMAND_BODY(LibEq)
// ----------------------------------------------------------------------------
//   Evaluate a library equation
// ----------------------------------------------------------------------------
{
    return equation::lookup_command(equation::equations, false);
}



// ============================================================================
//
//    Assignment operations
//
// ============================================================================

PARSE_BODY(assignment)
// ----------------------------------------------------------------------------
//    Try to parse this as an assignment
// ----------------------------------------------------------------------------
{
    // Assignments can only be parsed in non-algebraic mode
    if (p.precedence)
        return SKIP;

    // Check if we have a name
    algebraic_g name = p.out ? p.out->as_extended_algebraic() : nullptr;
    if (!name)
        return SKIP;

    size_t max = p.length;
    if (!max)
        return SKIP;

    // First character must be compatible with a unit
    size_t  offs  = 0;
    size_t  noffs = 0;
    unicode cp    = p.separator;
    if (cp != '=')
        return SKIP;

    // Parse the body
    offs = utf8_next(p.source, offs, max);
    size_t   vsz   = max - offs;
    object_p vobj  = parse(p.source + offs, vsz);
    if (!vobj)
        return ERROR;
    algebraic_g value = vobj->as_extended_algebraic();
    if (!value)
    {
        rt.type_error();
        return ERROR;
    }
    offs += vsz;

    if (name->type() != ID_symbol)
    {
        rt.invalid_name_error().source(p.source + noffs);
        return ERROR;
    }

    p.out    = assignment::make(name, value);
    p.length = offs;
    return p.out ? OK : ERROR;
}


RENDER_BODY(assignment)
// ----------------------------------------------------------------------------
//   Do not emit quotes around assignment objects
// ----------------------------------------------------------------------------
{
    algebraic_g name  = o->name();
    algebraic_g value = o->value();
    if (r.expression())
    {
        // Inside an expression, use the old HP syntax
        value->render(r);
        r.put(unicode(U'▶'));
        name->render(r);
    }
    else
    {
        name->render(r);
        r.put('=');
        value->render(r);
    }
    return r.size();
}


GRAPH_BODY(assignment)
// ----------------------------------------------------------------------------
//   Render assignments graphically
// ----------------------------------------------------------------------------
{
    algebraic_g name  = o->name();
    algebraic_g value = o->value();
    grob_g      ng    = name->graph(g);
    coord       nv    = g.voffset;
    grob_g      vg    = value->graph(g);
    coord       vv    = g.voffset;

    save<bool> su(symbol::unambiguous, true);
    if (g.expression)
        ng = expression::infix(g, vv, vg, 0, "▶", nv, ng);
    else
        ng = expression::infix(g, nv, ng, 0, "=", vv, vg);
    return ng;
}


EVAL_BODY(assignment)
// ----------------------------------------------------------------------------
//   Evaluate the value, assign it to the name, and return evaluated value
// ----------------------------------------------------------------------------
{
    assignment_g asn = o;

    symbol_g name = asn->name()->as<symbol>();
    if (!name)
    {
        rt.invalid_name_error();
        return ERROR;
    }

    algebraic_g value = asn->value();
    algebraic_p evalue = value->evaluate();
    if (!evalue)
        return ERROR;
    if (evalue != value)
    {
        value = evalue;
        if (Settings.PushEvaluatedAssignment())
            asn = assignment::make(+name, evalue);
    }

    if (!directory::store_here(name, value))
        return ERROR;

    if (!rt.push(+asn))
        return ERROR;
    return OK;
}


HELP_BODY(assignment)
// ----------------------------------------------------------------------------
//   Help topic for assignments
// ----------------------------------------------------------------------------
{
    return utf8("Assignments");
}
