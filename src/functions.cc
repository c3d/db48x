// ****************************************************************************
//  functions.cc                                                  DB48X project
// ****************************************************************************
//
//   File Description:
//
//     Standard mathematical functions
//
//
//
//
//
//
//
//
// ****************************************************************************
//   (C) 2022 Christophe de Dinechin <christophe@dinechin.org>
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

#include "functions.h"

#include "arithmetic.h"
#include "array.h"
#include "bignum.h"
#include "compare.h"
#include "conditionals.h"
#include "decimal.h"
#include "expression.h"
#include "fraction.h"
#include "integer.h"
#include "integrate.h"
#include "list.h"
#include "logical.h"
#include "polynomial.h"
#include "range.h"
#include "solve.h"
#include "tag.h"
#include "unit.h"
#include "variables.h"


RECORDER(function,              16, "Evaluation of functions");
RECORDER(function_error,        16, "Errors during evaluation of functions");

bool function::should_be_symbolic(id type)
// ----------------------------------------------------------------------------
//   Check if we should treat the type symbolically
// ----------------------------------------------------------------------------
{
    return is_symbolic(type);
}


algebraic_p function::symbolic(id op, algebraic_r x)
// ----------------------------------------------------------------------------
//    Check if we should process this function symbolically
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;
    if (expression_p expr = x->as<expression>())
    {
        expression_g left, right;
        if (expr->split_equation(left, right))
        {
            algebraic_g l = +left;
            algebraic_g r = +right;
            l = expression::make(op, l);
            r = expression::make(op, r);
            return expression::make(ID_TestEQ, l, r);
        }
    }
    expression_p result = expression::make(op, x);
    if (result && !unit::factoring && Settings.AutoSimplify())
        result = result->simplify();
    return result;
}


object::result function::evaluate(id op, ops_t ops)
// ----------------------------------------------------------------------------
//   Shared code for evaluation of all common math functions
// ----------------------------------------------------------------------------
{
    algebraic_g x = algebraic_p(rt.top());
    if (!x)
        return ERROR;
    x = evaluate(x, op, ops);
    if (x && rt.top(x))
        return OK;
    return ERROR;
}


bool function::exact_trig(id op, algebraic_g &x)
// ----------------------------------------------------------------------------
//   Optimize cases where we can do exact trigonometry (avoid rounding)
// ----------------------------------------------------------------------------
//   This matters to get exact results for rectangular -> polar
{
    // When in radians mode, we cannot avoid rounding except for 0
    id amode = Settings.AngleMode();
    if (amode == ID_Rad && !x->is_zero(false))
        return false;

    algebraic_g degrees = x;
    switch(amode)
    {
    case object::ID_Grad:
        degrees = degrees * integer::make(90) / integer::make(100);
        break;
    case object::ID_PiRadians:
        degrees = degrees * integer::make(180);
        break;
    default:
        break;
    }

    ularge angle = 42;      // Not a special case...

    // Perform exact reduction if possible
    if (degrees->is_bignum() || degrees->is_fraction())
    {
        algebraic_g turn = integer::make(360);
        degrees = mod::evaluate(degrees, turn);
        if (bignum_p reduced = degrees->as<bignum>())
            degrees = integer::make(reduced->value<ularge>());
    }
    if (integer_p posint = degrees->as<integer>())
        angle = posint->value<ularge>() % 360;
    else if (const neg_integer *negint = degrees->as<neg_integer>())
        angle = 360 - negint->value<ularge>() % 360;

    switch(op)
    {
    case ID_cos:
        angle = (angle + 90) % 360;
        // fallthrough
    case ID_sin:
        switch(angle)
        {
        case 0:
        case 180:
        case 360:       x = integer::make(0);  return true;
        case 270:       x = integer::make(-1); return true;
        case 90:        x = integer::make(1);  return true;
        case 30:
        case 150:       x = +fraction::make(integer::make(1),
                                            integer::make(2));
                        return true;
        case 210:
        case 330:       x = +fraction::make(integer::make(-1),
                                            integer::make(2));
                        return true;
        }
        break;
    case ID_tan:
        switch(angle)
        {
        case 0:
        case 180:
        case 360:       x = integer::make(0);  return true;
        case 45:
        case 225:       x = integer::make(1);  return true;
        case 135:
        case 315:       x = integer::make(-1); return true;
        }
        break;
    default:
        break;
    }

    if (degrees->is_fractionable())
    {
        switch(amode)
        {
        case object::ID_Grad:
            x = degrees * integer::make(100) / integer::make(90);
            break;
        case object::ID_PiRadians:
            x = degrees / integer::make(180);
            break;
        default:
            x = degrees;
            break;
        }
    }

    return false;
}


algebraic_p function::evaluate(algebraic_r xr, id op, ops_t ops)
// ----------------------------------------------------------------------------
//   Shared code for evaluation of all common math functions
// ----------------------------------------------------------------------------
{
    cleaner purge;
    algebraic_p result = evaluate_noclean(xr, op, ops);
    if (result != +xr)
        result = purge(result);
    return result;
}


algebraic_p function::evaluate_noclean(algebraic_r xr, id op, ops_t ops)
// ----------------------------------------------------------------------------
//   Shared code for evaluation of all common math functions
// ----------------------------------------------------------------------------
{
    if (!xr)
        return nullptr;

    algebraic_g x = xr;

    // Check if we are computing exact trigonometric values
    if (op >= ID_sin && op <= ID_cot)
    {
        if (id amode = adjust_angle(x))
        {
            settings::SaveAngleMode saved(amode);
            return evaluate(x, op, ops);
        }
        if (exact_trig(op, x))
            return x;
    }

    // Check if we need to add units
    if ((op >= ID_asin && op <= ID_atan) ||
        (op >= ID_asec && op <= ID_acot))
    {
        if (Settings.SetAngleUnits() && x->is_real())
        {
            settings::SaveSetAngleUnits save(false);
            x = evaluate(x, op, ops);
            add_angle(x);
            return x;
        }
    }

    // Check if we need to deal with units specially
    if (unit_p u = unit::get(x))
    {
        algebraic_g value = u->value();
        algebraic_g uexpr = u->uexpr();

        settings::SaveNumericalResults snr(false);
        save<bool> ueval(unit::mode, true);
        if (op == ID_sqrt || op == ID_cbrt)
        {
            save<bool> ufactor(unit::factoring, true);
            uint divisor = 2 + (op == ID_cbrt);
            algebraic_g exponent = +fraction::make(integer::make(1),
                                                   integer::make(divisor));
            value = evaluate(value, op, ops);
            uexpr = pow(uexpr, exponent);
            if (value && uexpr)
                return unit::make(value, uexpr);
            if (!rt.error())
                rt.inconsistent_units_error();
            return nullptr;
        }
        unit::factoring = false;
        uexpr = uexpr->evaluate();
        if (uexpr && uexpr->is_real())
        {
            value = value * uexpr;
            value = evaluate(value, op, ops);
            return value;
        }
        rt.inconsistent_units_error();
        return nullptr;
    }

    // Convert arguments to numeric if necessary
    if (Settings.NumericalResults())
    {
        (void) to_decimal(x, true);   // May fail silently, and that's OK
        if (!x)
            return nullptr;
    }

    id xt = x->type();
    if (should_be_symbolic(xt))
        return symbolic(op, x);

    if (is_complex(xt))
        return algebraic_p(ops.zop(complex_g(complex_p(+x))));
    if (is_strict_range(xt))
        return algebraic_p(ops.rop(range_g(range_p(+x))));
    if (xt == ID_uncertain)
        return algebraic_p(ops.uop(uncertain_g(uncertain_p(+x))));

    // Check if need to promote integer values to decimal
    if (is_integer(xt))
    {
        // Do not accept sin(#123h)
        if (!is_real(xt))
        {
            rt.type_error();
            return nullptr;
        }
    }

    // Call the right hardware-accelerated or decimal function
    algebraic_p result = nullptr;
    if (hwfp_promotion(x))
    {
        if (hwfloat_p fp = x->as<hwfloat>())
            result = ops.fop(fp);
        else if (hwdouble_p dp = x->as<hwdouble>())
            result = ops.dop(dp);
    }
    else if (decimal_promotion(x))
    {
        decimal_g xv = decimal_p(+x);
        xv = ops.decop(xv);
        if (xv && !xv->is_normal())
        {
            if (xv->is_infinity())
                return rt.numerical_overflow(xv->is_negative());
            rt.domain_error();
            return nullptr;
        }
        result = +xv;
    }
    else
    {
        // All other cases: report an error
        rt.type_error();
        return nullptr;
    }

    // If we got a null result, try promoting to complex
    if (!result && Settings.ComplexResults())
    {
        rt.clear_error();
        complex_g z = rectangular::make(x, integer::make(0));
        z = ops.zop(z);

        // Complex inverse trigonometric functions return radians, but the
        // real input expects a result in the current angle mode
        if (z && ((op >= ID_asin && op <= ID_atan) ||
                  (op >= ID_asec && op <= ID_acot)))
        {
            angle_unit  amode = Settings.AngleMode();
            algebraic_g re    = z->re();
            algebraic_g im    = z->im();
            re = convert_angle(re, ID_Rad, amode, false, false);
            im = convert_angle(im, ID_Rad, amode, false, false);
            z = rectangular::make(re, im);
        }
        result = z;
    }

    return result;
}


object::result function::evaluate(algebraic_fn op, uint seqtypes)
// ----------------------------------------------------------------------------
//   Perform the operation from the stack, using a C++ operation
// ----------------------------------------------------------------------------
{
    if (object_p top = strip(rt.top()))
    {
        id topty = top->type();
        if ((topty == ID_list && (seqtypes & (1UL << topty)) == 0) ||
            (topty == ID_array && (seqtypes & (1UL << topty)) == 0))
        {
            top = list_p(top)->map(op);
        }
        else if (is_algebraic(topty) || (seqtypes & (1UL << topty)))
        {
            algebraic_g x = algebraic_p(top);
            x = op(x);
            top = +x;
        }
        else
        {
            rt.type_error();
            return ERROR;
        }
        if (top && rt.top(top))
            return OK;
    }
    return ERROR;
}


object::result function::evaluate(id           op,
                                  nfunction_fn fn,
                                  uint         arity,
                                  uint         symbolic)
// ----------------------------------------------------------------------------
//   Perform the operation from the stack for n-ary functions
// ----------------------------------------------------------------------------
{
    if (!rt.args(arity))
        return ERROR;

    algebraic_g args[arity];
    for (uint a = 0; a < arity; a++)
    {
        object_g oarg = rt.stack(a);
        while (tag_p tagged = oarg->as<tag>())
            oarg = tagged->tagged_object();
        algebraic_p arg = oarg->as_extended_algebraic();
        if (!arg)
        {
            rt.type_error();
            return ERROR;
        }
        args[a] = arg;
    }

    algebraic_g result = fn(op, args, arity);
    if (result && rt.drop(arity) && rt.push(+result))
        return OK;
    return ERROR;
}


FUNCTION_BODY(neg)
// ----------------------------------------------------------------------------
//   Implementation of 'neg'
// ----------------------------------------------------------------------------
//   Special case where we don't need to promote argument to decimal
{
    if (!x)
        return nullptr;

    id xt = x->type();
    switch(xt)
    {
    case ID_expression:
    case ID_local:
    case ID_symbol:
    case ID_constant:
        if (int inf = x->is_infinity())
            return rt.infinity(inf > 0);
        return symbolic(ID_neg, x);
    case ID_polynomial:
    {
        polynomial_g p = polynomial_p(+x);
        return polynomial::neg(p);
    }

    case ID_integer:
    case ID_bignum:
    case ID_fraction:
    case ID_big_fraction:
    case ID_decimal:
        if (!x->is_zero())
        {
            // We can keep the object, just changing the type
            id negty = id(xt + 1);
            algebraic_p clone = algebraic_p(rt.clone(x));
            byte *tp = (byte *) clone;
            *tp = negty;
            return clone;
        }
        return x;

    case ID_neg_integer:
    case ID_neg_bignum:
    case ID_neg_fraction:
    case ID_neg_big_fraction:
    case ID_neg_decimal:
    {
        // We can keep the object, just changing the type
        id negty = id(xt - 1);
        algebraic_p clone = algebraic_p(rt.clone(x));
        byte *tp = (byte *) clone;
        *tp = negty;
        return clone;
    }

#if CONFIG_FIXED_BASED_OBJECTS
    case ID_hex_integer:
    case ID_dec_integer:
    case ID_oct_integer:
    case ID_bin_integer:
    case ID_hex_bignum:
    case ID_dec_bignum:
    case ID_oct_bignum:
    case ID_bin_bignum:
 #endif // CONFIG_FIXED_BASED_OBJECTS
    case ID_based_integer:
    case ID_based_bignum:
    {
        algebraic_g z = integer::make(0);
        z = z - x;
        return z;
    }

    case ID_rectangular:
        return rectangular::make(-rectangular_p(+x)->re(),
                                 -rectangular_p(+x)->im());
    case ID_polar:
        return polar::make(-polar_p(+x)->mod(),
                           polar_p(+x)->arg(object::ID_PiRadians),
                           object::ID_PiRadians);
    case ID_range:
    case ID_drange:
    case ID_prange:
    {
        range_g r = range_p(+x);
        return -r;
    }
    case ID_uncertain:
    {
        uncertain_g u = uncertain_p(+x);
        return -u;
    }
    case ID_unit:
        return unit_p(+x)->map(neg::evaluate);
    case ID_tag:
    {
        algebraic_g tagged = tag_p(+x)->tagged_object()->as_algebraic();
        return evaluate(tagged);
    }

    case ID_array:
    case ID_list:
        return list_p(+x)->map(neg::evaluate);

    case ID_hwfloat:
        return hwfloat::neg((hwfloat::hwfp_r) x);
    case ID_hwdouble:
        return hwdouble::neg((hwdouble::hwfp_r) x);

    default:
        break;
    }

    rt.type_error();
    return nullptr;
}


FUNCTION_BODY(abs)
// ----------------------------------------------------------------------------
//   Implementation of absolute value
// ----------------------------------------------------------------------------
//   Special case where we don't need to promote argument to decimal
{
    if (!x)
        return nullptr;

    id xt = x->type();
    switch(xt)
    {
    case ID_expression:
    case ID_local:
    case ID_symbol:
    case ID_constant:
        return symbolic(ID_abs, x);

    case ID_integer:
    case ID_bignum:
    case ID_fraction:
    case ID_big_fraction:
    case ID_decimal:
        return x;

    case ID_neg_integer:
    case ID_neg_bignum:
    case ID_neg_fraction:
    case ID_neg_big_fraction:
    case ID_neg_decimal:
    {
        // We can keep the object, just changing the type
        id absty = id(xt - 1);
        algebraic_p clone = algebraic_p(rt.clone(x));
        byte *tp = (byte *) clone;
        *tp = absty;
        return clone;
    }

    case ID_rectangular:
    case ID_polar:
        return complex_p(+x)->mod();

    case ID_range:
    case ID_drange:
    case ID_prange:
    {
        range_g r = range_p(+x);
        return range::abs(r);
    }
    case ID_uncertain:
    {
        uncertain_g u = uncertain_p(+x);
        return uncertain::abs(u);
    }

    case ID_unit:
        return unit_p(+x)->map(abs::evaluate);
    case ID_tag:
    {
        algebraic_g tagged = tag_p(+x)->tagged_object()->as_algebraic_or_list();
        return evaluate(tagged);
    }

    case ID_array:
    case ID_list:
        return list_p(+x)->map(abs::evaluate);

    case ID_hwfloat:
        return hwfloat::abs((hwfloat::hwfp_r) x);
    case ID_hwdouble:
        return hwdouble::abs((hwdouble::hwfp_r) x);

    default:
        break;
    }

    rt.type_error();
    return nullptr;
}


FUNCTION_BODY(norm)
// ----------------------------------------------------------------------------
//   Implementation of norm
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;

    if (array_p a = x->as<array>())
        return a->norm();
    if (list_p l = x->as<list>())
        return l->map(norm::evaluate);
    if (unit_p u = x->as<unit>())
        return u->map(norm::evaluate);
    return abs::evaluate(x);
}


static algebraic_p complex_op(algebraic_r  x,
                              object::id   op,
                              algebraic_fn fn,
                              algebraic_g  (complex::*method)() const,
                              algebraic_p (*real)(algebraic_r x))
// ----------------------------------------------------------------------------
//   Conversion from complex number to real values
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;
    object::id xt = x->type();
    if (function::should_be_symbolic(xt))
        return function::symbolic(op, x);
    if (object::is_complex(xt))
        return (complex_p(+x)->*method)();
    if (object::is_array_or_list(xt))
        return list_p(+x)->map(fn);
    if (unit_p u = unit::get(x))
        return op == object::ID_arg ? fn(u->value()) : u->map(fn);
    if (!object::is_real(xt))
        rt.type_error();
    return real(x);
}


#define COMPLEX_OP(op)                                          \
    static algebraic_p complex_op_##op(algebraic_r x);          \
    FUNCTION_BODY(op)                                           \
    {                                                           \
        return complex_op(x,                                    \
                          ID_##op,                              \
                          op::evaluate,                         \
                          &complex::op,                         \
                          complex_op_##op);                     \
    }                                                           \
    static algebraic_p complex_op_##op(algebraic_r x)


COMPLEX_OP(arg)
// ----------------------------------------------------------------------------
//   Extract the argument of the input
// ----------------------------------------------------------------------------
{
    auto        am  = Settings.AngleMode();
    bool        neg = x->is_negative(false);
    algebraic_g a   = integer::make(0);
    a               = complex::convert_angle(a, am, am, neg);
    if (a && a->is_real())
        if (Settings.SetAngleUnits())
            algebraic::add_angle(a);
    return a;
}


COMPLEX_OP(re)
// ----------------------------------------------------------------------------
//   Extract the real part of a number
// ----------------------------------------------------------------------------
{
    return x;
}


COMPLEX_OP(im)
// ----------------------------------------------------------------------------
//   Extract the imaginary part of a number (0 for real values)
// ----------------------------------------------------------------------------
{
    return integer::make(0);
}


COMPLEX_OP(conj)
// ----------------------------------------------------------------------------
//   Compute the conjugate of input
// ----------------------------------------------------------------------------
{
    return x;
}


FUNCTION_BODY(sign)
// ----------------------------------------------------------------------------
//   Implementation of 'sign'
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;

    id xt = x->type();
    if (should_be_symbolic(xt))
        return symbolic(ID_sign, x);
    if (x->is_negative(false))
        return integer::make(-1);
    if (x->is_zero(false))
        return integer::make(0);
    if (is_integer(xt) || is_bignum(xt) || is_fraction(xt) || is_real(xt))
        return integer::make(1);
    if (is_complex(xt))
        return polar::make(integer::make(1),
                           complex_p(algebraic_p(x))->pifrac(),
                           object::ID_PiRadians);
    rt.type_error();
    return nullptr;
}


FUNCTION_BODY(IntPart)
// ----------------------------------------------------------------------------
//   Implementation of 'IP'
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;

    id xt = x->type();
    if (should_be_symbolic(xt))
        return symbolic(ID_IntPart, x);

    if (is_decimal(xt))
        return decimal::IntPart(decimal_p(+x));
    if (is_real(xt))
    {
        // This code works for integer, fraction and decimal types
        algebraic_g one = integer::make(1);
        algebraic_g r = rem::evaluate(x, one);
        return x - r;
    }
    rt.type_error();
    return nullptr;
}


FUNCTION_BODY(FracPart)
// ----------------------------------------------------------------------------
//   Implementation of 'FP'
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;

    id xt = x->type();
    if (should_be_symbolic(xt))
        return symbolic(ID_FracPart, x);

    if (is_decimal(xt))
        return decimal::FracPart(decimal_p(+x));
    if (is_real(xt))
    {
        algebraic_g one = integer::make(1);
        return rem::evaluate(x, one);
    }
    rt.type_error();
    return nullptr;
}


FUNCTION_BODY(ceil)
// ----------------------------------------------------------------------------
//   The `ceil` command returns the integer, or the integer immediately above
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;

    id xt = x->type();
    if (should_be_symbolic(xt))
        return symbolic(ID_ceil, x);

    if (is_decimal(xt))
        return decimal::ceil(decimal_p(+x));
    if (is_real(xt))
    {
        algebraic_g one = integer::make(1);
        algebraic_g r = mod::evaluate(one - x, one);
        return x + r;
    }
    rt.type_error();
    return nullptr;
}


FUNCTION_BODY(floor)
// ----------------------------------------------------------------------------
//   The `floor` command returns the integer imediately below
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;

    id xt = x->type();
    if (should_be_symbolic(xt))
        return symbolic(ID_floor, x);

    if (is_decimal(xt))
        return decimal::floor(decimal_p(+x));
    if (is_real(xt))
    {
        algebraic_g one = integer::make(1);
        algebraic_g r = mod::evaluate(x, one);
        return x - r;
    }
    rt.type_error();
    return nullptr;
}


FUNCTION_BODY(inv)
// ----------------------------------------------------------------------------
//   Invert is implemented as 1/x
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;
    if (x->is_symbolic())
    {
        if (Settings.AutoSimplify() && x->is_infinity())
            return integer::make(0);
        return symbolic(ID_inv, x);
    }

    if (x->type() == ID_array)
        return array_p(+x)->invert();

    if (x->is_decimal())
        return decimal::inv(decimal_p(+x));
    algebraic_g one = rt.make<integer>(ID_integer, 1);
    return one / x;
}


INSERT_BODY(inv)
// ----------------------------------------------------------------------------
//   x⁻¹ is a postfix
// ----------------------------------------------------------------------------
{
    return ui.insert(o->fancy(), ui.POSTFIX);

}


static bool is_range_value(algebraic_r x)
// ----------------------------------------------------------------------------
//   Check if x is a range, or a unit object with a range as its value
// ----------------------------------------------------------------------------
//   In a product like x*x, the two factors are seen as independent quantities,
//   which is wrong for the square of a single range or uncertain number.
//   A unit object holding a range is not itself a range, but the same applies.
{
    if (x->is_range())
        return true;
    if (unit_p u = unit::get(+x))
        if (algebraic_p value = u->value())
            return value->is_range();
    return false;
}


FUNCTION_BODY(sq)
// ----------------------------------------------------------------------------
//   Square is implemented using a multiplication
// ----------------------------------------------------------------------------
{
    if (!+x)
        return nullptr;
    if (x->is_symbolic())
        return symbolic(ID_sq, x);
    if (is_range_value(x))
        return pow(x, 2);
    return x*x;
}


INSERT_BODY(sq)
// ----------------------------------------------------------------------------
//   x² is a postfix
// ----------------------------------------------------------------------------
{
    return ui.insert(o->fancy(), ui.POSTFIX);

}


FUNCTION_BODY(cubed)
// ----------------------------------------------------------------------------
//   Cubed is implemented as two multiplications
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;
    if (x->is_symbolic())
        return symbolic(ID_cubed, x);
    if (is_range_value(x))
        return pow(x, 3);
    return x*x*x;
}


FUNCTION_BODY(mant)
// ----------------------------------------------------------------------------
//   Return mantissa of object
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;
    if (x->is_symbolic())
        return symbolic(ID_mant, x);
    algebraic_g a = x;
    if (unit_p u = unit::get(a))
        a = u->value();
    if (!decimal_promotion(a))
    {
        rt.type_error();
        return nullptr;
    }
    decimal_p d = decimal_p(+a);
    decimal::info i = d->shape();
    // The mantissa is always positive on HP calculators
    gcbytes bytes = i.base;
    return rt.make<decimal>(1, i.nkigits, bytes);
}


FUNCTION_BODY(xpon)
// ----------------------------------------------------------------------------
//   Return exponent of object
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;
    if (x->is_symbolic())
        return symbolic(ID_xpon, x);
    algebraic_g a = x;
    if (unit_p u = unit::get(a))
        a = u->value();
    if (!decimal_promotion(a))
    {
        rt.type_error();
        return nullptr;
    }
    decimal_p d = decimal_p(+a);
    return integer::make(d->exponent() - 1LL);
}


FUNCTION_BODY(SigDig)
// ----------------------------------------------------------------------------
//   Return number of significant digits in object
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;
    if (x->is_symbolic())
        return symbolic(ID_SigDig, x);
    algebraic_g a = x;
    if (unit_p u = unit::get(a))
        a = u->value();
    if (!decimal_promotion(a))
    {
        rt.type_error();
        return nullptr;
    }
    decimal_p d = decimal_p(+a);
    return integer::make(d->significant_digits());
}


static decimal_p round(decimal_p value, int digits)
// ----------------------------------------------------------------------------
//   Round to given number of digits, in the manner of HP48 RND function
// ----------------------------------------------------------------------------
//   The HP50G documentation states that:
//   * 0 through 11 rounds to n decimal places
//   * -1 through -11 rounds to n significant digits
//   * 12 rounds to the current display format
//   Obviously, that does not work with variable precision, so we replace
//   12 with the current precision. Also, experiment with HP calculators shows
//   that any value above number of actual digits is the same as 12, and that
//   negative values below -11 do nothing.
{
    large rndexp = digits;
    if (rndexp >= Settings.Precision())
        rndexp = Settings.DisplayDigits();
    if (rndexp >= 0)
        rndexp = -rndexp;
    else
        rndexp = value->exponent() + rndexp;
    return value->round(rndexp);
}


static decimal_p truncate(decimal_p value, int digits)
// ----------------------------------------------------------------------------
//   Truncate to given number of digits, in the manner of HP48 TRNC function
// ----------------------------------------------------------------------------
//   Same interpretation as for 'round' / 'RND'
{
    large rndexp = digits;
    if (rndexp >= Settings.Precision())
        rndexp = Settings.DisplayDigits();
    if (rndexp >= 0)
        rndexp = -rndexp;
    else
        rndexp = value->exponent() + rndexp;
    return value->truncate(rndexp);
}


static algebraic_p rnd_or_trnc(algebraic_r value, int digits,
                               decimal_p (*func)(decimal_p value, int digits))
// ----------------------------------------------------------------------------
//   Implementation of round or truncate
// ----------------------------------------------------------------------------
{
    object::id ty = value->type();
    switch (ty)
    {
    case object::ID_polar:
    {
        polar_p p = polar_p(+value);
        auto angles = Settings.AngleMode();
        algebraic_g mod = p->mod();
        algebraic_g arg = p->arg(angles);
        mod = rnd_or_trnc(mod, digits, func);
        arg = rnd_or_trnc(arg, digits, func);
        return polar::make(mod, arg, angles);
    }
    case object::ID_rectangular:
    {
        rectangular_p r = rectangular_p(+value);
        algebraic_g re = r->re();
        algebraic_g im = r->im();
        re = rnd_or_trnc(re, digits, func);
        im = rnd_or_trnc(im, digits, func);
        return rectangular::make(re, im);
    }
    case object::ID_range:
    case object::ID_drange:
    case object::ID_prange:
    case object::ID_uncertain:
    {
        range_p r = range_p(+value);
        algebraic_g lo = r->lo();
        algebraic_g hi = r->hi();
        lo = rnd_or_trnc(lo, digits, func);
        hi = rnd_or_trnc(hi, digits, func);
        return range::make(r->type(), lo, hi);
    }
    case object::ID_unit:
    {
        unit_p u = unit_p(+value);
        algebraic_g v = u->value();
        algebraic_g x = u->uexpr();
        v = rnd_or_trnc(v, digits, func);
        return unit::simple(v, x);
    }
    case object::ID_tag:
    {
        tag_p t = tag_p(+value);
        if (object_p tv = t->tagged_object())
        {
            if (algebraic_g alg = tv->as_algebraic_or_list())
            {
                size_t sz = 0;
                if (gcutf8 lbl = t->label_value(&sz))
                {
                    alg = rnd_or_trnc(alg, digits, func);
                    if (tag_p tg = tag::make(lbl, sz, +alg))
                        return algebraic_p(tg);
                }
            }
        }
        return nullptr;
    }
    case object::ID_array:
    case object::ID_list:
    {
        scribble scr;
        list_p l = list_p(+value);
        for (object_p obj : *l)
        {
            algebraic_g a = obj->as_algebraic_or_list();
            if (!a)
            {
                rt.type_error();
                return nullptr;
            }
            a = rnd_or_trnc(a, digits, func);
            if (!a)
                return nullptr;
            obj = +a;
            if (!scr.append(obj))
                return nullptr;
        }
        return list::make(ty, scr.scratch(), scr.growth());
    }
    case object::ID_integer:
    case object::ID_neg_integer:
    case object::ID_bignum:
    case object::ID_neg_bignum:
    case object::ID_fraction:
    case object::ID_neg_fraction:
    case object::ID_big_fraction:
    case object::ID_neg_big_fraction:
    case object::ID_hwfloat:
    case object::ID_hwdouble:
    {
        algebraic_g a = value;
        if (algebraic::decimal_promotion(a))
            return rnd_or_trnc(a, digits, func);
        return nullptr;
    }
    case object::ID_decimal:
    case object::ID_neg_decimal:
        return func(decimal_p(+value), digits);

    default:
        if (value->is_symbolic())
        {
            settings::SaveNumericalResults snr(true);
            algebraic_g evaluated = expression_p(+value)->evaluate();
            if (!evaluated)
                return nullptr;
            if (!evaluated->is_symbolic())
                return rnd_or_trnc(evaluated, digits, func);
        }

        rt.type_error();
        return nullptr;
    }
}


NFUNCTION_BODY(Round)
// ----------------------------------------------------------------------------
//   Round to a given number of decimal places
// ----------------------------------------------------------------------------
{
    int digits = args[0]->as_int32(0, true);
    if (rt.error())
        return nullptr;
    return rnd_or_trnc(args[1], digits, round);
}



NFUNCTION_BODY(Truncate)
// ----------------------------------------------------------------------------
//   Round to a given number of decimal places
// ----------------------------------------------------------------------------
{
    int digits = args[0]->as_int32(0, true);
    if (rt.error())
        return nullptr;
    return rnd_or_trnc(args[1], digits, truncate);
}



NFUNCTION_BODY(ToStandardUncertainty)
// ----------------------------------------------------------------------------
//   Compute standard uncertainty
// ----------------------------------------------------------------------------
{
    algebraic_g r = args[0] * args[1];
    r = abs::run(r);
    return rnd_or_trnc(r, -2, round);
}


NFUNCTION_BODY(ToRelativeUncertainty)
// ----------------------------------------------------------------------------
//   Compute relative uncertainty
// ----------------------------------------------------------------------------
{
   algebraic_g r = args[0] / args[1];
   r = abs::run(r);
   return rnd_or_trnc(r, -2, round);
}


static algebraic_p uncertainty_rounding(algebraic_g args[], object::id which)
// ----------------------------------------------------------------------------
//  Compute standard or relative round
// ----------------------------------------------------------------------------
{
    algebraic_g x   = args[1];
    algebraic_g u   = args[0];
    (void) algebraic::to_decimal(x, true);
    (void) algebraic::to_decimal(u, true);

    algebraic_g xv  = x;
    bool        rel = which == object::ID_RelativeRound;
    bool        prc = which == object::ID_PrecisionRound;
    unit_g      uu  = unit::get(u);

    if (uu && rel)
    {
        u = uu->convert_to_real();
        if (!u)
        {
            rt.type_error();
            return nullptr;
        }
        uu = nullptr;
    }
    if (unit_p xu = unit::get(x))
    {
        xv = xu->value();
        if (uu)
        {
            if (!xu->convert(u))
                return nullptr;
            uu = unit::get(u);
            if (uu)
                u = uu->value();
        }
    }
    if (arithmetic::decimal_promotion(xv, u))
    {
        decimal_g xd = decimal_p(+xv);
        decimal_g ud = decimal_p(+u);
        if (rel)
            ud = xd * ud;
        uint  un  = prc ? ud->significant_digits() : 2;
        large xe  = xd->exponent();
        large ue  = ud->exponent();
        large re  = ue - xe - un;
        return rnd_or_trnc(x, re, round);
    }
    rt.type_error();
    return nullptr;
}


NFUNCTION_BODY(StandardRound)
// ----------------------------------------------------------------------------
//   Compute standard rounding
// ----------------------------------------------------------------------------
{
    return uncertainty_rounding(args, ID_StandardRound);
}


NFUNCTION_BODY(RelativeRound)
// ----------------------------------------------------------------------------
//   Compute relative rounding
// ----------------------------------------------------------------------------
{
    return uncertainty_rounding(args, ID_RelativeRound);
}


NFUNCTION_BODY(PrecisionRound)
// ----------------------------------------------------------------------------
//   Round one value to the precision of another
// ----------------------------------------------------------------------------
{
    return uncertainty_rounding(args, ID_PrecisionRound);
}


NFUNCTION_BODY(xroot)
// ----------------------------------------------------------------------------
//   Compute the x-th root
// ----------------------------------------------------------------------------
{
    algebraic_g &x = args[0];
    if (x->is_zero(false))
    {
        rt.domain_error();
    }
    else
    {
        algebraic_g &y = args[1];
        if (x->is_symbolic() || y->is_symbolic())
            return expression::make(ID_xroot, args, 2);

        bool is_int = x->is_integer();
        bool is_neg = false;
        if (!is_int && x->is_decimal())
        {
            decimal_g ip, fp;
            decimal_p xd = decimal_p(+x);
            if (!xd->split(ip, fp))
                return nullptr;
            if (fp->is_zero())
                is_int = true;
        }
        if (is_int)
        {
            bool is_odd = x->as_int32(0, false) & 1;
            is_neg = y->is_negative(false);
            if (is_neg && !is_odd)
            {
                // Even root of a negative number: principal complex value
                if (!Settings.ComplexResults())
                {
                    rt.domain_error();
                    return nullptr;
                }
                is_neg = false;
            }
        }

        if (is_neg)
            x = -pow(-y, integer::make(1) / x);
        else
            x = pow(y, integer::make(1) / x);
        return x;
    }
    return nullptr;
}


INSERT_BODY(cubed)
// ----------------------------------------------------------------------------
//   x³ is a postfix
// ----------------------------------------------------------------------------
{
    return ui.insert(o->fancy(), ui.POSTFIX);

}


FUNCTION_BODY(fact)
// ----------------------------------------------------------------------------
//   Perform factorial for integer values, fallback to gamma otherwise
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;

    if (x->is_symbolic())
        return symbolic(ID_fact, x);

    if (integer_p ival = x->as<integer>())
    {
        ularge maxl = ival->value<ularge>();
        uint max = uint(maxl);
        if (max != maxl)
        {
            rt.domain_error();
            return nullptr;
        }
        algebraic_g result = integer::make(1);
        for (uint i = 2; i <= max; i++)
            result = result * integer::make(i);
        return result;
    }

    if (x->is_decimal())
    {
        decimal_g xd = decimal_p(+x);
        xd = decimal::fact(xd);
        return xd;
    }

    if (x->is_real() || x->is_complex())
        return tgamma::run(x + algebraic_g(integer::make(1)));

    rt.type_error();
    return nullptr;
}


INSERT_BODY(fact)
// ----------------------------------------------------------------------------
//   A factorial is inserted in postfix form in
// ----------------------------------------------------------------------------
{
    // We need to pass "x!' because ui.edit() strips the x
    return ui.insert(utf8("x!"), 2, ui.POSTFIX);
}


NFUNCTION_BODY(comb)
// ----------------------------------------------------------------------------
//   Compute number of combinations (n! / (n! * (n-m)!))
// ----------------------------------------------------------------------------
{
    algebraic_g &n = args[1];
    algebraic_g &m = args[0];
    if (integer_g nval = n->as<integer>())
    {
        if (integer_g mval = m->as<integer>())
        {
            ularge ni = nval->value<ularge>();
            ularge mi = mval->value<ularge>();
            n = integer::make(ni < mi ? 0 : 1);
            for (ularge i = ni - mi + 1; i <= ni && n; i++)
                n = n * integer::make(i);
            for (ularge i = 2; i <= mi && n; i++)
                n = n / integer::make(i);
            return n;
        }
    }

    return fact::run(n) / (fact::run(m) * fact::run(n-m));
}


NFUNCTION_BODY(perm)
// ----------------------------------------------------------------------------
//  Compute number of permutations (n! / (n - m)!)
// ----------------------------------------------------------------------------
{
    algebraic_g &n = args[1];
    algebraic_g &m = args[0];
    if (integer_g nval = n->as<integer>())
    {
        if (integer_g mval = m->as<integer>())
        {
            ularge ni = nval->value<ularge>();
            ularge mi = mval->value<ularge>();
            n = integer::make(ni < mi ? 0 : 1);
            for (ularge i = ni - mi + 1; i <= ni && n; i++)
                n = n * integer::make(i);
            return n;
        }
    }

    return fact::run(n) / fact::run(n-m);
}


static algebraic_p sum_product(object::id func, object::id op,
                               algebraic_g args[], uint arity)
// ----------------------------------------------------------------------------
//   Perform a sum or product on the operations
// ----------------------------------------------------------------------------
{
    if (arity != 4)
    {
        rt.internal_error();
        return nullptr;
    }
    symbol_g name = args[3]->as_quoted<symbol>();
    if (!name)
    {
        rt.type_error();
        return nullptr;
    }

    algebraic_g &init = args[2];
    algebraic_g &last = args[1];
    algebraic_g &expr = args[0];

    if (!expr->is_program())
    {
        rt.invalid_equation_error();
        return nullptr;
    }

    if (init->is_integer() && last->is_integer())
    {
        program_g        prg  = program_p(+expr);
        large            a    = init->as_int64(0, false);
        large            b    = last->as_int64(0, false);
        save<symbol_g *> iref(expression::independent, &name);

        if (op == object::ID_multiply)
        {
            init = integer::make(1);
            for (large i = a; i <= b && init; i++)
            {
                last = integer::make(i);
                last = algebraic::evaluate_function(prg, last);
                if (!last || program::interrupted())
                    return nullptr;
                init = init * last;
            }
        }
        else
        {
            init = integer::make(0);
            for (large i = a; i <= b && init; i++)
            {
                last = integer::make(i);
                last = algebraic::evaluate_function(prg, last);
                if (!last || program::interrupted())
                    return nullptr;
                init = init + last;
            }
        }
        return init;
    }
    else if (init->is_real() && last->is_real())
    {
        program_g        prg  = program_p(+expr);
        save<symbol_g *> iref(expression::independent, &name);
        bool             product = op == object::ID_multiply;
        algebraic_g      result  = integer::make(product ? 1 : 0);
        algebraic_g      one     = integer::make(1);
        while (!program::interrupted())
        {
            algebraic_g tmp = (init > last);
            if (!tmp || tmp->as_truth(false))
                break;

            tmp = algebraic::evaluate_function(prg, init);
            if (!tmp)
                return nullptr;
            result = product ? result * tmp : result + tmp;
            init = init + one;
        }
        return result;
    }
    else if (init->is_symbolic() || last->is_symbolic())
    {
        return expression::make(func, args, 4, object::ID_expression, true);
    }
    else
    {
        rt.type_error();
    }
    return nullptr;
}


NFUNCTION_BODY(Sum)
// ----------------------------------------------------------------------------
//   Sum operation
// ----------------------------------------------------------------------------
{
    return sum_product(ID_Sum, ID_add, args, arity);
}


NFUNCTION_BODY(Product)
// ----------------------------------------------------------------------------
//   Product operation
// ----------------------------------------------------------------------------
{
    return sum_product(ID_Product, ID_multiply, args, arity);
}


FUNCTION_BODY(ToDecimal)
// ----------------------------------------------------------------------------
//   Convert numbers to a decimal value
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;
    algebraic_g xg = x;
    if (algebraic::to_decimal(xg, false))
        return +xg;
    return nullptr;
}


FUNCTION_BODY(ToFraction)
// ----------------------------------------------------------------------------
//   Convert numbers to fractions
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;
    algebraic_g xg = x;
    if (arithmetic::to_fraction(xg))
        return xg;
    if (!rt.error())
        rt.type_error();
    return nullptr;
}


FUNCTION_BODY(ToQuotient)
// ----------------------------------------------------------------------------
//   Convert numbers to fractions with π, √n, ln(n) or e factored out
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;
    algebraic_g xg = x;
    if (arithmetic::to_quotient(xg))
        return xg;
    if (!rt.error())
        rt.type_error();
    return nullptr;
}


FUNCTION_BODY(ToInteger)
// ----------------------------------------------------------------------------
//   Convert numbers to integer
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;
    algebraic_g xg = x;
    if (arithmetic::to_fraction(xg))
    {
        if (xg->is_integer())
            return xg;
        rt.value_error();
    }
    if (!rt.error())
        rt.type_error();
    return nullptr;
}


FUNCTION_BODY(RadiansToDegrees)
// ----------------------------------------------------------------------------
//   Compatibility function for R->D on HP-48
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;
    algebraic_g xg = integer::make(180);
    xg = xg / pi();
    xg = xg * x;
    return xg;
}


FUNCTION_BODY(DegreesToRadians)
// ----------------------------------------------------------------------------
//   Compatibility function for D->R on HP-48
// ----------------------------------------------------------------------------
{
    if (!x)
        return nullptr;
    algebraic_g xg = integer::make(180);
    xg = pi() / xg;
    xg = xg * x;
    return xg;
}



// ============================================================================
//
//   Min and Max operations
//
// ============================================================================

static algebraic_p min_max(algebraic_r x, algebraic_r y,
                           int sign, arithmetic_fn mapfn)
// ----------------------------------------------------------------------------
//   Compute min / max
// ----------------------------------------------------------------------------
{
    if (array_g xa = x->as<array>())
    {
        if (array_g ya = y->as<array>())
        {
            auto xi = xa->begin();
            auto xe = xa->end();
            auto yi = ya->begin();
            auto ye = ya->end();
            array_g ra = array_p(rt.make<array>(nullptr, 0));
            algebraic_g xo, yo;
            while (xi != xe && yi != ye)
            {
                object_p xobj = *xi++;
                if (!xobj->is_extended_algebraic())
                    return nullptr;
                object_p yobj = *yi++;
                if (!yobj->is_extended_algebraic())
                    return nullptr;
                xo = algebraic_p(xobj);
                yo = algebraic_p(yobj);
                xo = min_max(xo, yo, sign, mapfn);
                if (!xo)
                    return nullptr;
                ra = ra->append(+xo);
            }
            if (xi != xe || yi != ye)
            {
                rt.dimension_error();
                return nullptr;
            }
            return ra;
        }
        return xa->map(mapfn, y);
    }
    else if (array_g ya = y->as<array>())
    {
        return ya->map(x, mapfn);
    }

    int cmp = 0;
    if (comparison::compare(&cmp, x, y))
        return sign * cmp > 0 ? x : y;
    return nullptr;
}


algebraic_p Min::evaluate(algebraic_r x, algebraic_r y)
// ----------------------------------------------------------------------------
//  Evaluation with arithmetic arguments, e.g. within lists
// ----------------------------------------------------------------------------
{
    if (!x || !y)
        return nullptr;
    if (x->is_symbolic() || y->is_symbolic())
        return expression::make(ID_Min, x, y);
    return min_max(x, y, -1, Min::evaluate);
}


algebraic_p Max::evaluate(algebraic_r x, algebraic_r y)
// ----------------------------------------------------------------------------
//  Evaluation with arithmetic arguments, e.g. within lists
// ----------------------------------------------------------------------------
{
    if (!x || !y)
        return nullptr;
    if (x->is_symbolic() || y->is_symbolic())
        return expression::make(ID_Max, x, y);
    return min_max(x, y, 1, Max::evaluate);
}


NFUNCTION_BODY(Min)
// ----------------------------------------------------------------------------
//   Process the Min command
// ----------------------------------------------------------------------------
{
    algebraic_g x = args[1]->as_extended_algebraic();
    algebraic_g y = args[0]->as_extended_algebraic();
    return evaluate(x, y);
}


NFUNCTION_BODY(Max)
// ----------------------------------------------------------------------------
//   Process the Max command
// ----------------------------------------------------------------------------
{
    algebraic_g x = args[1]->as_extended_algebraic();
    algebraic_g y = args[0]->as_extended_algebraic();
    return evaluate(x, y);
}



// ============================================================================
//
//    Percentage operations
//
// ============================================================================

NFUNCTION_BODY(Percent)
// ----------------------------------------------------------------------------
//   Evaluate percentage operation
// ----------------------------------------------------------------------------
{
    algebraic_r x = args[0];
    algebraic_r y = args[1];
    algebraic_g hundred = integer::make(100);
    return x * (y / hundred);
}


NFUNCTION_BODY(PercentChange)
// ----------------------------------------------------------------------------
//   Evaluate percentage change operation
// ----------------------------------------------------------------------------
{
    algebraic_r x = args[0];
    algebraic_r y = args[1];
    algebraic_g one = integer::make(1);
    algebraic_g hundred = integer::make(100);
    return (x/y - one) * hundred;
}


NFUNCTION_BODY(PercentTotal)
// ----------------------------------------------------------------------------
//   Evaluate percentage total operation
// ----------------------------------------------------------------------------
{
    algebraic_r x = args[0];
    algebraic_r y = args[1];
    algebraic_g hundred = integer::make(100);
    return x/y * hundred;
}

// ============================================================================
//
//   Regularised incomplete gamma and beta functions
//
// ============================================================================
//
//   These two are the primitives from which the chi-square, gamma, beta,
//   Student and Fisher distributions all follow in closed form, and from
//   which UTPC, UTPF and UTPT can be built.
//
//   A series for the lower incomplete gamma when x < a+1, a continued
//   fraction for the upper one otherwise, and a continued fraction for the
//   incomplete beta, all evaluated by the modified method of Lentz. They are
//   written against the arithmetic of the calculator, so they follow whatever
//   precision is in force.

static algebraic_g incomplete_epsilon()
// ----------------------------------------------------------------------------
//   Convergence threshold for the series and the continued fractions
// ----------------------------------------------------------------------------
{
    return algebraic::epsilon(2);
}


static algebraic_g gamma_p_series(algebraic_r a, algebraic_r x, algebraic_r lga)
// ----------------------------------------------------------------------------
//   Series for the regularised lower incomplete gamma, used when x < a+1
// ----------------------------------------------------------------------------
{
    algebraic_g one = integer::make(1);
    algebraic_g eps = incomplete_epsilon();
    algebraic_g ap  = a;
    algebraic_g del = one / ap;
    algebraic_g sum = del;
    if (!one || !eps || !del)
        return nullptr;
    for (uint i = 0; i < 2000 && !program::interrupted(); i++)
    {
        ap  = ap + one;
        del = del * x / ap;
        sum = sum + del;
        if (!ap || !del || !sum)
            return nullptr;
        if (smaller_magnitude(del, sum * eps))
            return sum * exp::run(ln::run(x) * a - x - lga);
    }
    rt.precision_loss_error();
    return nullptr;
}


static algebraic_g gamma_q_fraction(algebraic_r a, algebraic_r x, algebraic_r lga)
// ----------------------------------------------------------------------------
//   Continued fraction for the regularised upper incomplete gamma, x >= a+1
// ----------------------------------------------------------------------------
{
    algebraic_g one  = integer::make(1);
    algebraic_g two  = integer::make(2);
    algebraic_g tiny = decimal::make(1, -300);
    algebraic_g eps  = incomplete_epsilon();
    algebraic_g b    = x + one - a;
    algebraic_g c    = one / tiny;
    algebraic_g d    = one / b;
    algebraic_g h    = d;
    if (!one || !two || !tiny || !eps || !b || !c || !d)
        return nullptr;
    for (uint i = 1; i < 2000 && !program::interrupted(); i++)
    {
        algebraic_g ii = integer::make(i);
        algebraic_g an = -(ii * (ii - a));
        b = b + two;
        d = an * d + b;
        if (!ii || !an || !b || !d)
            return nullptr;
        if (smaller_magnitude(d, tiny))
            d = tiny;
        c = b + an / c;
        if (!c)
            return nullptr;
        if (smaller_magnitude(c, tiny))
            c = tiny;
        d = one / d;
        algebraic_g del = d * c;
        h = h * del;
        if (!d || !del || !h)
            return nullptr;
        if (smaller_magnitude(del - one, eps))
            return h * exp::run(ln::run(x) * a - x - lga);
    }
    rt.precision_loss_error();
    return nullptr;
}


static algebraic_g beta_fraction(algebraic_r a, algebraic_r b, algebraic_r x)
// ----------------------------------------------------------------------------
//   Continued fraction for the incomplete beta function
// ----------------------------------------------------------------------------
{
    algebraic_g one  = integer::make(1);
    algebraic_g tiny = decimal::make(1, -300);
    algebraic_g eps  = incomplete_epsilon();
    algebraic_g apb  = a + b;
    algebraic_g ap1  = a + one;
    algebraic_g am1  = a - one;
    algebraic_g c    = one;
    algebraic_g d    = one - apb * x / ap1;
    if (!one || !tiny || !eps || !apb || !ap1 || !am1 || !d)
        return nullptr;
    if (smaller_magnitude(d, tiny))
        d = tiny;
    d = one / d;
    algebraic_g h = d;
    if (!d)
        return nullptr;
    for (uint m = 1; m < 2000 && !program::interrupted(); m++)
    {
        algebraic_g mm = integer::make(m);
        algebraic_g m2 = mm + mm;
        if (!mm || !m2)
            return nullptr;

        // Even step of the recurrence
        algebraic_g aa = mm * (b - mm) * x / ((am1 + m2) * (a + m2));
        d = one + aa * d;
        if (!aa || !d)
            return nullptr;
        if (smaller_magnitude(d, tiny))
            d = tiny;
        c = one + aa / c;
        if (!c)
            return nullptr;
        if (smaller_magnitude(c, tiny))
            c = tiny;
        d = one / d;
        h = h * d * c;
        if (!d || !h)
            return nullptr;

        // Odd step of the recurrence
        aa = -((a + mm) * (apb + mm) * x / ((a + m2) * (ap1 + m2)));
        d = one + aa * d;
        if (!aa || !d)
            return nullptr;
        if (smaller_magnitude(d, tiny))
            d = tiny;
        c = one + aa / c;
        if (!c)
            return nullptr;
        if (smaller_magnitude(c, tiny))
            c = tiny;
        d = one / d;
        algebraic_g del = d * c;
        h = h * del;
        if (!d || !del || !h)
            return nullptr;
        if (smaller_magnitude(del - one, eps))
            return h;
    }
    rt.precision_loss_error();
    return nullptr;
}


NFUNCTION_BODY(GammaP)
// ----------------------------------------------------------------------------
//   Regularised lower incomplete gamma, given a then x
// ----------------------------------------------------------------------------
{
    algebraic_g &x = args[0];
    algebraic_g &a = args[1];
    if (x->is_symbolic() || a->is_symbolic())
        return expression::make(ID_GammaP, args, 2, ID_expression, true);

    settings::SaveNumericalResults snr(true);
    algebraic_g zero = integer::make(0);
    algebraic_g one  = integer::make(1);
    if (!zero || !one)
        return nullptr;
    if (a->is_negative(false) || a->is_zero(false) || x->is_negative(false))
    {
        rt.domain_error();
        return nullptr;
    }
    if (x->is_zero(false))
        return zero;

    algebraic_g lga = lgamma::run(a);
    algebraic_g cut = x - (a + one);
    if (!lga || !cut)
        return nullptr;
    if (cut->is_negative(false))
        return gamma_p_series(a, x, lga);
    algebraic_g q = gamma_q_fraction(a, x, lga);
    return q ? one - q : nullptr;
}


NFUNCTION_BODY(BetaI)
// ----------------------------------------------------------------------------
//   Regularised incomplete beta, given a then b then x
// ----------------------------------------------------------------------------
{
    algebraic_g &x = args[0];
    algebraic_g &b = args[1];
    algebraic_g &a = args[2];
    if (x->is_symbolic() || a->is_symbolic() || b->is_symbolic())
        return expression::make(ID_BetaI, args, 3, ID_expression, true);

    settings::SaveNumericalResults snr(true);
    algebraic_g zero = integer::make(0);
    algebraic_g one  = integer::make(1);
    algebraic_g two  = integer::make(2);
    if (!zero || !one || !two)
        return nullptr;
    algebraic_g omx = one - x;
    if (!omx)
        return nullptr;
    if (a->is_negative(false) || a->is_zero(false) ||
        b->is_negative(false) || b->is_zero(false) ||
        x->is_negative(false) || omx->is_negative(false))
    {
        rt.domain_error();
        return nullptr;
    }
    if (x->is_zero(false))
        return zero;
    if (omx->is_zero(false))
        return one;

    algebraic_g bt = exp::run(lgamma::run(a + b) - lgamma::run(a)
                              - lgamma::run(b)
                              + a * ln::run(x) + b * ln::run(omx));
    algebraic_g cut = x - (a + one) / (a + b + two);
    if (!bt || !cut)
        return nullptr;

    // Use the symmetry of the function where the fraction converges slowly
    if (cut->is_negative(false))
    {
        algebraic_g cf = beta_fraction(a, b, x);
        return cf ? bt * cf / a : nullptr;
    }
    algebraic_g cf = beta_fraction(b, a, omx);
    return cf ? one - bt * cf / b : nullptr;
}


// ============================================================================
//
//   Upper tail probabilities
//
// ============================================================================
//
//   The four functions of the HP50G, built on the two primitives above.
//   Each returns the probability that the variable exceeds the value given.

NFUNCTION_BODY(UTPC)
// ----------------------------------------------------------------------------
//   Upper tail of the chi-square law, given the degrees of freedom then x
// ----------------------------------------------------------------------------
{
    algebraic_g &x = args[0];
    algebraic_g &n = args[1];
    if (x->is_symbolic() || n->is_symbolic())
        return expression::make(ID_UTPC, args, 2, ID_expression, true);

    settings::SaveNumericalResults snr(true);
    algebraic_g one = integer::make(1);
    algebraic_g two = integer::make(2);
    if (!one || !two)
        return nullptr;
    if (n->is_negative(false) || n->is_zero(false))
    {
        rt.domain_error();
        return nullptr;
    }
    if (x->is_negative(false) || x->is_zero(false))
        return one;
    algebraic_g ga[2] = { x / two, n / two };
    if (!ga[0] || !ga[1])
        return nullptr;
    algebraic_g p = GammaP::evaluate(ID_GammaP, ga, 2);
    return p ? one - p : nullptr;
}


NFUNCTION_BODY(UTPN)
// ----------------------------------------------------------------------------
//   Upper tail of the normal law, given the mean, the variance, then x
// ----------------------------------------------------------------------------
{
    algebraic_g &x = args[0];
    algebraic_g &v = args[1];
    algebraic_g &m = args[2];
    if (x->is_symbolic() || v->is_symbolic() || m->is_symbolic())
        return expression::make(ID_UTPN, args, 3, ID_expression, true);

    settings::SaveNumericalResults snr(true);
    algebraic_g two  = integer::make(2);
    algebraic_g half = decimal::make(5, -1);
    if (!two || !half)
        return nullptr;
    if (v->is_negative(false) || v->is_zero(false))
    {
        rt.domain_error();
        return nullptr;
    }
    algebraic_g z = (x - m) / sqrt::run(two * v);
    return z ? half * erfc::run(z) : nullptr;
}


NFUNCTION_BODY(UTPT)
// ----------------------------------------------------------------------------
//   Upper tail of the Student law, given the degrees of freedom then t
// ----------------------------------------------------------------------------
{
    algebraic_g &t = args[0];
    algebraic_g &n = args[1];
    if (t->is_symbolic() || n->is_symbolic())
        return expression::make(ID_UTPT, args, 2, ID_expression, true);

    settings::SaveNumericalResults snr(true);
    algebraic_g one  = integer::make(1);
    algebraic_g two  = integer::make(2);
    algebraic_g half = decimal::make(5, -1);
    if (!one || !two || !half)
        return nullptr;
    if (n->is_negative(false) || n->is_zero(false))
    {
        rt.domain_error();
        return nullptr;
    }
    algebraic_g ba[3] = { n / (n + t * t), half, n / two };
    if (!ba[0] || !ba[2])
        return nullptr;
    algebraic_g i = BetaI::evaluate(ID_BetaI, ba, 3);
    if (!i)
        return nullptr;
    if (t->is_negative(false))
        return one - half * i;
    return half * i;
}


NFUNCTION_BODY(UTPF)
// ----------------------------------------------------------------------------
//   Upper tail of the Fisher law, numerator then denominator then x
// ----------------------------------------------------------------------------
{
    algebraic_g &x = args[0];
    algebraic_g &d = args[1];
    algebraic_g &n = args[2];
    if (x->is_symbolic() || n->is_symbolic() || d->is_symbolic())
        return expression::make(ID_UTPF, args, 3, ID_expression, true);

    settings::SaveNumericalResults snr(true);
    algebraic_g one = integer::make(1);
    algebraic_g two = integer::make(2);
    if (!one || !two)
        return nullptr;
    if (n->is_negative(false) || n->is_zero(false) ||
        d->is_negative(false) || d->is_zero(false))
    {
        rt.domain_error();
        return nullptr;
    }
    if (x->is_negative(false) || x->is_zero(false))
        return one;
    algebraic_g ba[3] = { n * x / (n * x + d), d / two, n / two };
    if (!ba[0] || !ba[1] || !ba[2])
        return nullptr;
    algebraic_g i = BetaI::evaluate(ID_BetaI, ba, 3);
    return i ? one - i : nullptr;
}
