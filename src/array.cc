// ****************************************************************************
//  array.cc                                                      DB48X project
// ****************************************************************************
//
//   File Description:
//
//     Implementation of arrays (vectors, matrices and maybe tensors)
//
//
//
//
//
//
//
//
// ****************************************************************************
//   (C) 2023 Christophe de Dinechin <christophe@dinechin.org>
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

#include "array.h"

#include "arithmetic.h"
#include "compare.h"
#include "expression.h"
#include "functions.h"
#include "grob.h"
#include "polynomial.h"
#include "settings.h"
#include "stack-cmds.h"
#include "stats.h"
#include "tag.h"
#include "unit.h"
#include "variables.h"


RECORDER(matrix, 16, "Determinant computation");
RECORDER(matrix_error, 16, "Errors in matrix computations");
RECORDER(echelon, 16, "Row echelon elimination (REF/RREF/RREFP)");



// ============================================================================
//
//    Array
//
// ============================================================================

PARSE_BODY(array)
// ----------------------------------------------------------------------------
//    Try to parse this as a program
// ----------------------------------------------------------------------------
{
    return list::list_parse(ID_array, p, '[', ']');
}


RENDER_BODY(array)
// ----------------------------------------------------------------------------
//   Render the program into the given program buffer
// ----------------------------------------------------------------------------
{
    return o->list_render(r, '[', ']');
}


HELP_BODY(array)
// ----------------------------------------------------------------------------
//   Help topic for arrays
// ----------------------------------------------------------------------------
{
    return utf8("Vectors and matrices");
}


GRAPH_BODY(array)
// ----------------------------------------------------------------------------
//   Render an array graphically
// ----------------------------------------------------------------------------
{
    using pixsize   = grob::pixsize;
    array_g a       = o;
    if (!a)
        return nullptr;

    size_t rows = 0;
    size_t cols = 0;
    bool   mat  = false;
    bool   vec  = false;
    if (a->is_matrix(&rows, &cols, true, false))
    {
        mat = rows > 0 && cols > 0;
    }
    else if (a->is_vector(&cols, true, false))
    {
        vec = true;
        rows = 1;
        if (Settings.VerticalVectors())
        {
            rows = cols;
            cols = 1;
        }
    }

    // Fallback if we don't have a proper matrix or vector, e.g. non-rect
    if (!mat && !vec)
        return object::do_graph(a, g);

    grob_g result = a->graph(g, rows, cols, mat);
    if (!result)
        return nullptr;
    grob::surface rs = result->pixels();
    pixsize gw = rs.width();
    pixsize gh = rs.height();

    // Dimensions of border and adjust
    coord   xl = 0;
    coord   xr = coord(gw) - 2;
    coord   yt = 0;
    coord   yb = coord(gh) - 4;
    pixsize bw = mat ? 4 : 2;


    // Add the borders
    for (coord y = 1; y < yb; y++)
    {
        rs.fill(xl,    y, xl+bw,   y, g.foreground);
        rs.fill(xr-bw, y, xr,      y, g.foreground);
    }
    rs.fill(xl,      yt, xl+2*bw, yt+1, g.foreground);
    rs.fill(xr-2*bw, yt, xr,      yt+1, g.foreground);
    rs.fill(xl,      yb, xl+2*bw, yb+1, g.foreground);
    rs.fill(xr-2*bw, yb, xr,      yb+1, g.foreground);

    return result;
}



// ============================================================================
//
//   Checking if a given array is a vector or a matrix
//
// ============================================================================
//
//   When they return true, these operations push all elements on the stack
//

bool array::is_vector(size_t *size, bool push, bool stripped) const
// ----------------------------------------------------------------------------
//   Check if this is a vector, and if so, push all elements on stack
// ----------------------------------------------------------------------------
{
    bool result = type() == ID_array;
    if (result)
    {
        size_t count = 0;
        for (object_p obj : *this)
        {
            object_p tagged = obj;
            obj = strip(obj);

            id oty = obj->type();
            if (is_array_or_list(oty))
                result = false;
            else if (!obj->is_algebraic())
                result = false;
            else if (push && !rt.push(stripped ? obj : tagged))
                result = false;
            if (!result)
                break;
            count++;
        }
        if (!result && push)
            rt.drop(count);
        else if (size)
            *size = count;
    }
    return result;
}


object::id array::is_2Dor3D(bool push) const
// ----------------------------------------------------------------------------
//   Check if this is a 2D or 3D vector, returns an ID of its structure
// ----------------------------------------------------------------------------
{
    id r = type() == ID_array ? ID_array : ID_object;
    if (r)
    {
        size_t count  = 0;
        uint   angles = 0;
        for (object_p obj : *this)
        {
            obj = strip(obj);

            id oty = obj->type();
            if (is_array_or_list(oty))
                r = ID_object;
            else if (!obj->is_algebraic())
                r = ID_object;
            else if (push && !rt.push(obj))
                r = ID_object;
            if (!r)
                break;

            algebraic_g x = algebraic_p(obj);
            if (x->is_symbolic())
                r = ID_object;
            else if (algebraic::adjust_angle(x))
                angles |= (1<<count);
            count++;
        }

        if (count != 2 && count != 3)
            r = ID_object;

        if (r)
        {
            r = (count == 2   ? (angles == 0 || angles == 3 ? ID_To2DVector
                                 : angles == 2              ? ID_ToPolar
                                                            : ID_object)
                 : count == 3 ? (angles == 0 || angles == 7 ? ID_To3DVector
                                 : angles == 2              ? ID_ToCylindrical
                                 : angles == 6              ? ID_ToSpherical
                                                            : ID_object)
                              : ID_object);
        }

        if (!r && push)
            rt.drop(count);
    }
    return r;
}


bool array::is_matrix(size_t *rows, size_t *cols, bool push, bool strip) const
// ----------------------------------------------------------------------------
//   Check if this is a vector, and if so, push all elements on stack
// ----------------------------------------------------------------------------
{
    bool result = type() == ID_array;
    if (result)
    {
        size_t depth = rt.depth();
        size_t r = 0;
        size_t c = 0;
        bool first = true;

        for (object_p robj : *this)
        {
            id oty = robj->type();
            result = oty == ID_array;
            if (result)
            {
                size_t rcol = 0;
                result = array_p(robj)->is_vector(&rcol, push, strip);
                if (result && first)
                    c = rcol;
                else if (rcol != c)
                    result = false;
                first = false;
            }
            if (!result)
                break;
            r++;
        }
        if (!result)
        {
            rt.drop(rt.depth() - depth);
        }
        else
        {
            if (rows)
                *rows = r;
            if (cols)
                *cols = c;
        }
    }
    return result;
}


bool array::is_matrix_or_vector(size_t *rows, size_t *cols,
                                bool push, bool strip) const
// ----------------------------------------------------------------------------
//   Return true if this is a matrix or vector
// ----------------------------------------------------------------------------
{
    return (is_matrix(rows, cols, push, strip) ||
            is_vector(rows, push, strip));
}


list_p array::dimensions(bool expand) const
// ----------------------------------------------------------------------------
//   Return the dimensions of the array
// ----------------------------------------------------------------------------
{
    size_t rows = 0, columns = 0;
    size_t depth = rt.depth();
    if (is_vector(&columns, expand))
    {
        integer_g cobj = integer::make(columns);
        if (cobj)
            return list::make(cobj);
    }
    else if (is_matrix(&rows, &columns, expand))
    {
        integer_g robj = integer::make(rows);
        integer_g cobj = integer::make(columns);
        if (robj && cobj)
            return list::make(robj, cobj);
    }
    rt.drop(rt.depth() - depth);
    return nullptr;
}


bool array::expand() const
// ----------------------------------------------------------------------------
//   Expand the array
// ----------------------------------------------------------------------------
{
    if (list_p dims = dimensions(true))
        if (rt.push(dims))
            return true;
    return false;
}


array_p array::wrap(object_p o)
// ----------------------------------------------------------------------------
//   Wrap object in a single-item arrray
// ----------------------------------------------------------------------------
{
    return array_p(list::make(ID_array, byte_p(o), o->size()));
}


bool array::size_from_stack(size_t *rows, size_t *columns, uint level)
// ----------------------------------------------------------------------------
//   Take the given level of the stack and interpret that as array size
// ----------------------------------------------------------------------------
{
    if (object_g dims = rt.stack(level))
        return size_from_object(rows, columns, dims);
    return false;
}


bool array::size_from_object(size_t *rows, size_t *columns, object_r dims)
// ----------------------------------------------------------------------------
//   Take the given object and interpret that as array size
// ----------------------------------------------------------------------------
{
    id ty = dims->type();
    if (is_array_or_list(ty))
    {
        object_g robj = list_p(+dims)->at(0);
        object_g cobj = list_p(+dims)->at(1);
        if (list_p(+dims)->at(2))
        {
            rt.dimension_error();
        }
        else
        {
            if (robj && rows)
                *rows = robj->as_uint32(0, true);
            if (cobj && columns)
                *columns = cobj->as_uint32(0, true);
            return !rt.error();
        }
    }
    else
    {
        if (rows)
            *rows = dims->as_uint32(0, true);
        if (columns)
            *columns = 0;
        return !rt.error();
    }
    return false;
}


static object_p item_from_stack(size_t rows, size_t columns,
                                size_t r, size_t c, void *)
// ----------------------------------------------------------------------------
//   Return an item from the stack
// ----------------------------------------------------------------------------
{
    if (!columns)
        columns = 1;
    size_t nitems = rows * columns;
    size_t idx = r * columns + c;
    if (object_p obj = rt.stack(nitems + ~idx))
        return obj;
    return nullptr;
}


static object_p transpose_from_stack(size_t rows, size_t columns,
                                     size_t r, size_t c, void *)
// ----------------------------------------------------------------------------
//   Return an item from the stack
// ----------------------------------------------------------------------------
{
    if (!rows)
        rows = 1;
    size_t nitems = rows * columns;
    size_t idx = c * rows + r;
    if (object_p obj = rt.stack(nitems + ~idx))
        return obj;
    return nullptr;
}


array_p array::from_stack(size_t rows, size_t columns, bool transpose)
// ----------------------------------------------------------------------------
//   Build an array from items on the stack
// ----------------------------------------------------------------------------
{
    array_p result = transpose
        ? build(columns, rows, transpose_from_stack)
        : build(rows, columns, item_from_stack);

    if (result)
        rt.drop(rows * (columns ? columns : 1));
    return result;
}


array_p array::build(size_t rows, size_t columns, item_fn items, void *data)
// ----------------------------------------------------------------------------
//   Build an a matrix or vector (columns == 0) from items in function
// ----------------------------------------------------------------------------
{
    scribble scr;
    if (rows)
    {
        if (columns)
        {
            list_g row = nullptr;
            for (size_t r = 0; r < rows; r++)
            {
                {
                    scribble srow;
                    for (size_t c = 0; c < columns; c++)
                    {
                        object_g it = items(rows, columns, r, c, data);
                        if (program::interrupted() || !scr.append(it))
                            return nullptr;
                    }
                    row = list::make(ID_array, srow.scratch(), srow.growth());
                }
                if (program::interrupted() || !scr.append(row))
                    return nullptr;
            }
        }
        else
        {
            for (size_t r = 0; r < rows; r++)
            {
                object_g it = items(rows, columns, r, 0, data);
                if (program::interrupted() || !scr.append(it))
                    return nullptr;
            }
        }
    }
    list_p result = list::make(ID_array, scr.scratch(), scr.growth());
    return array_p(result);
}



// ============================================================================
//
//    Additive operations
//
// ============================================================================

array_p operator-(array_r x)
// ----------------------------------------------------------------------------
//   Negate all elements in an array
// ----------------------------------------------------------------------------
{
    return array::map(neg::evaluate, x);
}



// ============================================================================
//
//    Determinant
//
// ============================================================================

static algebraic_p laplace_determinant(size_t n, size_t row, ularge used)
// ----------------------------------------------------------------------------
//   Division-free cofactor expansion for the rows from 'row' downwards
// ----------------------------------------------------------------------------
//   The n x n matrix elements are on the stack, accessed as in determinant()
//   'used' is the bit mask of columns already consumed by upper rows.
//   This is O(n!) but only used for symbolic matrices, which are small,
//   and avoids leaving uncancelled divisors in the symbolic result.
{
    algebraic_g det;
    bool        neg = false;
    size_t      nn  = n * n;
    for (size_t c = 0; c < n; c++)
    {
        if (used & (ularge(1) << c))
            continue;
        if (program::interrupted())
            return nullptr;

        bool     tneg = neg;
        size_t   ix   = row * n + c;
        object_p e    = rt.stack(nn + ~ix);
        neg = !neg;
        if (!e)
            return nullptr;
        if (e->is_zero(false))
            continue;
        algebraic_g term = e->as_algebraic();
        if (!term)
            return nullptr;
        if (row + 1 < n)
        {
            algebraic_g minor =
                laplace_determinant(n, row + 1, used | (ularge(1) << c));
            if (!minor)
                return nullptr;
            if (minor->is_zero(false))
                continue;
            term = term * minor;
        }
        if (det)
            det = tneg ? det - term : det + term;
        else
            det = tneg ? -term : term;
        if (!det)
            return nullptr;
    }
    if (!det)
        det = integer::make(0);
    return det;
}


algebraic_p array::determinant() const
// ----------------------------------------------------------------------------
//   Compute the determinant of a square matrix
// ----------------------------------------------------------------------------
{
    size_t cx, rx;
    size_t depth = rt.depth();
    algebraic_g det = this;
    if (is_matrix(&rx, &cx))
    {
        if (rx != cx)
        {
            rt.dimension_error();
            goto err;
        }

        size_t      n   = cx;
        size_t      pt  = n;    // n temporary elements to save diagonal
        size_t      px  = n * n + n;
        bool        neg = false;
        algebraic_g tot;

        // Symbolic matrices: use division-free cofactor expansion
        bool symbolic = false;
        for (size_t i = 0; !symbolic && i < n * n; i++)
            if (object_p e = rt.stack(i))
                symbolic = e->is_symbolic();
        if (symbolic && n < 8 * sizeof(ularge))
        {
            record(matrix, "Symbolic determinant of %ux%u matrix", n, n);
            det = laplace_determinant(n, 0, 0);
            rt.drop(rt.depth() - depth);
            return det;
        }

        // Make space for temporary elements
        for (size_t j = 0; j < n; j++)
            if (!rt.push(+det))
                goto err;
        det = nullptr;

#if SIMULATOR
        record(matrix, "Determinant of %ux%u matrix", n, n);
        for (uint j = 0; j < n; j++)
        {
            for (uint k = 0; k < n; k++)
            {
                size_t ixjk = j * n + k;
                object_p mjk = rt.stack(px + ~ixjk);
                record(matrix, "m[%u, %u] = %t", j, k, mjk);
            }
        }
#endif // SIMULATOR

        // Loop across the diagonal
        for (size_t i = 0; i < n; i++)
        {
            // Find the index of first non-zero element
            bool zero = true;
            size_t index;

            if (program::interrupted())
                goto err;

            record(matrix, " Row %u", i);
            for (index = i; zero && index < n; index++)
            {
                size_t ix = index * n + i;
                object_p xij = rt.stack(px + ~ix);
                if (!xij)
                    goto err;
                zero = xij->is_zero(false);
                record(matrix, "  Index %u xij=%t %+s",
                       index, xij, zero ? "zero" : "non-zero");
                if (!zero)
                    break;
            }

            // If only zeroes, determinant is zero
            if (zero)
            {
                record(matrix, "Determinant is zero");
                rt.drop(rt.depth() - depth);
                return integer::make(0);
            }

            // Check if need to swap diagonal element row and index rows
            record(matrix, " Row %u index %u", i, index);
            if (index != i)
            {
                record(matrix, " Swapping %u and %u", index, i);

                // Swap diagonal element row and index row
                for (size_t j = 0; j < n; j++)
                {
                    size_t ia = index * n + j;
                    size_t ib = i * n + j;
                    rt.swap(px + ~ia, px + ~ib);
                }

#if SIMULATOR
                record(matrix, " After swapping %u and %u");
                for (uint j = 0; j < n; j++)
                {
                    for (uint k = 0; k < n; k++)
                    {

                        size_t ixjk = j * n + k;
                        object_p mjk = rt.stack(px + ~ixjk);
                        record(matrix, "  m[%u, %u] = %t", j, k, mjk);
                    }
                }
#endif // SIMULATOR
                if ((index - i) & 1)
                {
                    neg = !neg;
                    record(matrix, " Determinant is now %+s",
                           neg ? "negative" : "positive");
                }
            }

            // Store value for diagonal row elements
            record(matrix, " Saving row %u", i);
            for (size_t j = 0; j < n; j++)
            {
                size_t ixij = i * n + j;
                object_p matij = rt.stack(px + ~ixij);
                rt.stack(pt + ~j, matij);
                record(matrix, "  t[%u]=%t", j, matij);
            }

            // Traverse every row below the diagonal
            for (size_t j = i + 1; j < n; j++)
            {
                // Fetch value on diagonal and in next row
                size_t ixij = j * n + i;
                object_p a = rt.stack(pt + ~i);
                object_p b = rt.stack(px + ~ixij);
                if (!a || !b)
                    goto err;
                algebraic_g aa = a->as_algebraic();
                algebraic_g ba = b->as_algebraic();
                if (!aa || !ba)
                    goto err;

                record(matrix, "  m[%u,%u] a=%t", j, i, a);
                record(matrix, "  m[%u,%u] b=%t", j, i, b);

                // Traverse columns in this row
                for (size_t k = 0; k < n; k++)
                {
                    if (program::interrupted())
                        goto err;

                    size_t ixjk = j * n + k;
                    object_p mjk = rt.stack(px + ~ixjk);
                    object_p tk = rt.stack(pt + ~k);
                    if (!mjk || !tk)
                        goto err;
                    algebraic_g mjka = mjk->as_algebraic();
                    algebraic_g tka = tk->as_algebraic();
                    if (!mjka || !tka)
                        goto err;
                    mjka = aa * mjka - ba * tka;
                    record(matrix, "  m[%u,%u] is now %t", j, k, mjk);
                    rt.stack(px + ~ixjk, +mjka);
                }

                // Compute total
                tot = tot ? tot * aa : aa;
                record(matrix, " tot[%u]=%t", j, +tot);
            }

#if SIMULATOR
            record(matrix, " After diagonalization of row %u", i);
            for (uint j = 0; j < n; j++)
            {
                for (uint k = 0; k < n; k++)
                {

                    size_t ixjk = j * n + k;
                    object_p mjk = rt.stack(px + ~ixjk);
                    record(matrix, "m[%u, %u] = %t", j, k, mjk);
                }
            }
#endif // SIMULATOR
        }

        // Multiply diagonal elements to get determinant
        for (size_t i = 0; i < n; i++)
        {
            size_t ixii = i * n + i;
            object_p diag = rt.stack(px + ~ixii);
            if (!diag)
                goto err;
            algebraic_g diaga = diag->as_algebraic();
            if (!diaga)
                goto err;
            det = det ? det * diaga : diaga;
            record(matrix, "Diag %u det=%t", i, +det);
            if (!det)
                goto err;
        }

        // Return result
        rt.drop(rt.depth() - depth);
        if (tot)
            det = det / tot;
        if (neg)
            det = -det;
        record(matrix, "Result det=%t", +det);
        return det;
    }
    else
    {
        rt.type_error();
    }
    return nullptr;

err:
    rt.drop(rt.depth() - depth);
    return nullptr;
}


#if SIMULATOR
static void dump_matrix_internal(size_t n, size_t pm, size_t pt)
// ----------------------------------------------------------------------------
//    Dump a matricx for debugging purpose
// ----------------------------------------------------------------------------
{
    for (uint j = 0; j < n; j++)
    {
        for (uint k = 0; k < n; k++)
        {
            size_t ojk = j * n + k;
            object_p mjk = rt.stack(pm + ~ojk);
            record(matrix, "    m[%u, %u] = %t", j, k, mjk);
        }
    }
    for (uint j = 0; j < n; j++)
    {
        for (uint k = 0; k < n; k++)
        {
            size_t ojk = j * n + k;
            object_p mjk = rt.stack(pt + ~ojk);
            record(matrix, "    i[%u, %u] = %t", j, k, mjk);
        }
    }
}
#define dump_matrix(...)                        \
do                                              \
{                                               \
    record(matrix, __VA_ARGS__);                \
    dump_matrix_internal(n, pm, pt);            \
} while (0)

#else

#define dump_matrix(msg, ...)

#endif // SIMULATOR


static size_t echelon_index(size_t row, size_t col, size_t cols)
// ----------------------------------------------------------------------------
//   Index in row-major flat matrix layout
// ----------------------------------------------------------------------------
{
    return row * cols + col;
}


static bool echelon_swap_rows(size_t a, size_t b, size_t cols, size_t base)
// ----------------------------------------------------------------------------
//   Swap two rows in a stack-backed matrix
// ----------------------------------------------------------------------------
{
    if (a == b)
        return true;
    for (size_t c = 0; c < cols; c++)
    {
        size_t ia = echelon_index(a, c, cols);
        size_t ib = echelon_index(b, c, cols);
        if (!rt.swap(base + ~ia, base + ~ib))
            return false;
    }
    return true;
}


#if SIMULATOR
static void echelon_dump_matrix(cstring label, size_t rows, size_t cols,
                                  size_t base, size_t stack_depth)
// ----------------------------------------------------------------------------
//   Log every stack-backed matrix coefficient (temporary debug aid)
// ----------------------------------------------------------------------------
{
    record(echelon, "=== %s depth=%u (saved=%u) base=%u %zux%zu ===",
           label, rt.depth(), stack_depth, base, rows, cols);
    if (RECORDER_TRACE(echelon) > 1)
    {
        for (size_t r = 0; r < rows; r++)
        {
            for (size_t c = 0; c < cols; c++)
            {
                size_t ix   = echelon_index(r, c, cols);
                size_t slot = base + ~ix;
                object_p v  = rt.stack(slot);
                record(echelon, "  m[%zu,%zu] ix=%zu slot=%zu -> %t",
                       r, c, ix, slot, v);
            }
        }
    }
}
#else
#define echelon_dump_matrix(label, rows, cols, base, stack_depth)
#endif // SIMULATOR


static inline object_p echelon_element(size_t row, size_t col,
                                       size_t cols, size_t base)
// ----------------------------------------------------------------------------
//   Fetch one coefficient from stack-backed matrix
// ----------------------------------------------------------------------------
{
    size_t ix = echelon_index(row, col, cols);
    return rt.stack(base + ~ix);
}


static bool echelon_combine_row(size_t target, size_t pivot, size_t col,
                                size_t cols, size_t base, size_t k_start)
// ----------------------------------------------------------------------------
//   Replace target row with reduced row
// ----------------------------------------------------------------------------
//   This compute pivot*target - lead*pivot_row (fraction-free)
{
    object_p lead_obj = echelon_element(target, col, cols, base);
    object_p piv_obj = echelon_element(pivot, col, cols, base);
    if (!lead_obj || !piv_obj)
        return false;

    algebraic_p lead = lead_obj->as_algebraic();
    algebraic_p piv  = piv_obj->as_algebraic();
    if (!lead || !piv)
        return false;

    if (lead->is_zero(false))
        return true;

    record(echelon,
           "combine target=%zu pivot=%zu col=%zu lead=%t pivot=%t",
           target, pivot, col, +lead, +piv);

    algebraic_g aa = piv;
    algebraic_g ca = lead;
    for (size_t k = k_start; k < cols; k++)
    {
        cleaner     purge;
        object_p t_obj = echelon_element(target, k, cols, base);
        object_p p_obj = echelon_element(pivot, k, cols, base);
        if (!t_obj || !p_obj)
            return false;
        algebraic_p t_val = t_obj->as_algebraic();
        algebraic_p p_val = p_obj->as_algebraic();
        if (!t_val || !p_val)
            return false;
        algebraic_g mjka = t_val;
        algebraic_g mika = p_val;
        mjka = aa * mjka - ca * mika;
        if (!mjka)
            return false;
        record(echelon,
               "  k=%zu: %t * %t - %t * %t -> %t",
               k, +aa, +t_val, +ca, +p_val, +mjka);
        mjka = purge(mjka);
        size_t ix = echelon_index(target, k, cols);
        if (!rt.stack(base + ~ix, +mjka))
            return false;
    }
    return true;
}


static bool echelon_scale_row(size_t row, size_t col, size_t end_col,
                              size_t cols, size_t base, algebraic_r divisor)
// ----------------------------------------------------------------------------
//   Divide one row by the pivot value for columns col..end_col-1
// ----------------------------------------------------------------------------
{
    for (size_t k = col; k < end_col; k++)
    {
        cleaner purge;
        object_p v_obj = echelon_element(row, k, cols, base);
        if (!v_obj)
            return false;
        algebraic_p val = v_obj->as_algebraic();
        if (!val)
            return false;
        algebraic_g result = val / divisor;
        if (!result)
            return false;
        result = purge(result);
        size_t ix = echelon_index(row, k, cols);
        if (!rt.stack(base + ~ix, +result))
            return false;
    }
    return true;
}


static array_p echelon_build_array(size_t rows, size_t cols,
                                   size_t base, object::id atype)
// ----------------------------------------------------------------------------
//   Pack stack-backed matrix into a new array object
// ----------------------------------------------------------------------------
{
    scribble scr;
    for (size_t r = 0; r < rows; r++)
    {
        object_p vec;
        {
            scribble sv;
            for (size_t c = 0; c < cols; c++)
            {
                if (program::interrupted())
                    return nullptr;
                size_t ix = echelon_index(r, c, cols);
                object_p elt = rt.stack(base + ~ix);
                if (!elt || !scr.append(elt))
                    return nullptr;
            }
            vec = list::make(atype, sv.scratch(), sv.growth());
        }
        if (!vec || !scr.append(vec))
            return nullptr;
    }
    object_p result = list::make(atype, scr.scratch(), scr.growth());
    return array_p(result);
}


echelon_result array::row_echelon(array_r m, echelon_options opt)
// ----------------------------------------------------------------------------
//   Shared Gauss / Gauss-Jordan elimination kernel
// ----------------------------------------------------------------------------
{
    echelon_result result;

    if (opt.mode == echelon_mode::RREFMOD)
    {
        rt.error("RREFMOD Not implemented");
        return result;
    }

    size_t     rows     = 0;
    size_t     cols     = 0;
    size_t     depth    = rt.depth();
    object::id atype    = m->type();
    size_t     end_col  = 0;
    size_t     norm_end = 0;
    size_t     base     = 0;
    size_t     row      = 0;
    size_t     col      = 0;
    list_g     pivots;

    if (!m->is_matrix(&rows, &cols, true))
    {
        rt.type_error();
    err:
        rt.drop(rt.depth() - depth);
        return result;
    }

    size_t pivot_col[rows];
    for (size_t i = 0; i < rows; i++)
        pivot_col[i] = SIZE_MAX;

    end_col = cols;
    if (!opt.reduce_last_col && cols > 0)
        end_col = cols - 1;

    norm_end = opt.reduce_last_col ? cols : end_col;
    base     = rows * cols;

    record(echelon, "Echelon %zux%zu mode %u end_col %zu reduce_last %u",
           rows, cols, unsigned(opt.mode), end_col, opt.reduce_last_col);
    echelon_dump_matrix("loaded", rows, cols, base, depth);

    while (row < rows && col < end_col)
    {
        if (program::interrupted())
            goto err;

        // Find a row with a non-zero pivot in this column, and exchange rows
        object_p pivot_obj = nullptr;
        size_t   pivot_row = row;
        while (pivot_row < rows)
        {
            pivot_obj = echelon_element(pivot_row, col, cols, base);
            if (!pivot_obj)
                goto err;
            if (!pivot_obj->is_zero(false))
                break;
            pivot_row++;
        }
        if (pivot_row >= rows)
        {
            record(echelon, "skip zero pivot at row=%zu col=%zu", row, col);
            col++;
            continue;
        }
        if (pivot_row != row)
        {
            record(echelon, "exchange rows %zu and %zu", row, pivot_row);
            if (!echelon_swap_rows(row, pivot_row, cols, base))
                goto err;
            pivot_obj = echelon_element(row, col, cols, base);
            if (!pivot_obj)
                goto err;
        }

        algebraic_p pivot = pivot_obj->as_algebraic();
        if (!pivot)
            goto err;

        record(echelon, "pivot row=%zu col=%zu slot=%zu value=%t",
               row, col, base + ~echelon_index(row, col, cols), +pivot);

        pivot_col[row] = col;
        for (size_t j = row + 1; j < rows; j++)
        {
            if (program::interrupted())
                goto err;
            record(echelon,
                   "forward eliminate row %zu using pivot row %zu", j, row);
            if (!echelon_combine_row(j, row, col, cols, base, col))
                goto err;
        }
        echelon_dump_matrix("after forward", rows, cols, base, depth);

        if (opt.mode == echelon_mode::REF)
        {
            row++;
            col++;
            continue;
        }

        if (opt.mode == echelon_mode::RREF)
        {
            record(echelon, "scale pivot row %zu by %t", row, +pivot);
            if (!echelon_scale_row(row, col, norm_end, cols, base, pivot))
                goto err;
            echelon_dump_matrix("after scale", rows, cols, base, depth);
        }

        for (size_t j = 0; j < row; j++)
        {
            if (program::interrupted())
                goto err;
            record(echelon, "back-sub row %zu using pivot row %zu", j, row);
            size_t k0 = opt.mode == echelon_mode::RREFP ? 0 : col;
            if (!echelon_combine_row(j, row, col, cols, base, k0))
                goto err;
        }
        echelon_dump_matrix("after back-sub", rows, cols, base, depth);

        row++;
        col++;
    }

    if (opt.mode == echelon_mode::RREFP)
    {
        scribble sc;
        for (size_t r = 0; r < rows; r++)
        {
            if (pivot_col[r] < cols)
            {
                object_p diag = echelon_element(r, pivot_col[r], cols, base);
                record(echelon, "RREFP final pivot [%zu,%zu] = %t",
                       r, pivot_col[r], diag);
                if (!diag || !sc.append(diag))
                    goto err;
            }
        }
        pivots = list::make(object::ID_list, sc.scratch(), sc.growth());
        if (!pivots)
            goto err;
    }

    echelon_dump_matrix("final", rows, cols, base, depth);
    result.matrix = echelon_build_array(rows, cols, base, atype);
    if (!result.matrix)
        goto err;
    result.pivots = pivots;
    rt.drop(rt.depth() - depth);
    record(echelon,
           "Echelon result %t pivots %t", +result.matrix, +result.pivots);
    return result;
}


object::result array::echelon_command(echelon_mode mode)
// ----------------------------------------------------------------------------
//   Shared command wrapper for REF / RREF / RREFP / RREFMOD
// ----------------------------------------------------------------------------
{
    if (object_p obj = rt.top())
    {
        if (array_p m = obj->as<array>())
        {
            echelon_options opt;
            opt.mode            = mode;
            opt.reduce_last_col = Settings.EchelonFormReduceLastColumn();
            echelon_result er   = row_echelon(m, opt);
            rt.drop(1);
            if (mode == echelon_mode::RREFP)
            {
                if (!er.pivots)
                    er.pivots = list::make(ID_list, nullptr, 0);
                if (!er.pivots || !rt.push(+er.pivots))
                    return ERROR;
            }
            if (!er.matrix || !rt.push(+er.matrix))
                return ERROR;
            return OK;
        }
        rt.type_error();
    }
    return ERROR;
}


COMMAND_BODY(REF)
// ----------------------------------------------------------------------------
//   Reduce matrix to echelon form (forward elimination only)
// ----------------------------------------------------------------------------
{
    return array::echelon_command(echelon_mode::REF);
}


COMMAND_BODY(RREF)
// ----------------------------------------------------------------------------
//   Reduce matrix to row-reduced echelon form
// ----------------------------------------------------------------------------
{
    return array::echelon_command(echelon_mode::RREF);
}


COMMAND_BODY(RREFP)
// ----------------------------------------------------------------------------
//   Row-reduced echelon form with pivot list (HP50G rref)
// ----------------------------------------------------------------------------
{
    return array::echelon_command(echelon_mode::RREFP);
}


COMMAND_BODY(RREFMOD)
// ----------------------------------------------------------------------------
//   Modular row-reduced echelon form
// ----------------------------------------------------------------------------
{
    return array::echelon_command(echelon_mode::RREFMOD);
}


enum class lu_matrix_part : uint8_t
// ----------------------------------------------------------------------------
//   Identify which part of the matrix we are looking at
// ----------------------------------------------------------------------------
{
    L,
    U,
    P,
};


struct lu_pack_ctx
// ----------------------------------------------------------------------------
//  LU packing context
// ----------------------------------------------------------------------------
{
    lu_matrix_part part;
    size_t         n;
    size_t         base;
    size_t        *row_perm;
};


static object_p lu_pack_item(size_t rows, size_t cols, size_t r, size_t c,
                             void *data)
// ----------------------------------------------------------------------------
//   One matrix coefficient for array::build during LU pack
// ----------------------------------------------------------------------------
{
    lu_pack_ctx *ctx = (lu_pack_ctx *) data;
    size_t       n    = ctx->n;
    size_t       base = ctx->base;

    if (program::interrupted())
        return nullptr;

    switch (ctx->part)
    {
    case lu_matrix_part::L:
        if (c > r)
            return +integer::make(0);
        if (c < r)
        {
            object_p wrc = echelon_element(r, c, n, base);
            object_p dcc = echelon_element(c, c, n, base);
            if (!wrc || !dcc)
                return nullptr;
            algebraic_p wp = wrc->as_algebraic();
            algebraic_p dp = dcc->as_algebraic();
            if (!wp || !dp)
                return nullptr;
            cleaner     purge;
            algebraic_g v = algebraic_g(wp) * algebraic_g(dp);
            if (!v)
                return nullptr;
            return +purge(v);
        }
        return echelon_element(r, r, n, base);

    case lu_matrix_part::U:
        if (c < r)
            return +integer::make(0);
        if (c == r)
            return +integer::make(1);
        {
            object_p wrc = echelon_element(r, c, n, base);
            object_p drr = echelon_element(r, r, n, base);
            if (!wrc || !drr)
                return nullptr;
            algebraic_p wp = wrc->as_algebraic();
            algebraic_p dr = drr->as_algebraic();
            if (!wp || !dr)
                return nullptr;
            cleaner     purge;
            algebraic_g v = algebraic_g(wp) / algebraic_g(dr);
            if (!v)
                return nullptr;
            return +purge(v);
        }

    case lu_matrix_part::P:
        return +integer::make(ctx->row_perm[r] == c ? 1 : 0);
    }
    return nullptr;
}


static array_p lu_pack_matrix(size_t n, size_t base, object::id UNUSED atype,
                              lu_matrix_part part, size_t *row_perm)
// ----------------------------------------------------------------------------
//   Build L, U, or P from LU workspace and row permutation
// ----------------------------------------------------------------------------
{
    lu_pack_ctx ctx = { part, n, base, row_perm };
    return array::build(n, n, lu_pack_item, &ctx);
}


lu_result array::lu_factorization(array_r m)
// ----------------------------------------------------------------------------
//   Crout LU decomposition with partial pivoting (P·A = L·U)
// ----------------------------------------------------------------------------
{
    lu_result result;

    size_t     n      = 0;
    size_t     cols   = 0;
    size_t     depth  = rt.depth();
    object::id atype = m->type();
    size_t     base  = 0;

    if (!m->is_matrix(&n, &cols, true))
    {
        rt.type_error();
        rt.drop(rt.depth() - depth);
        return result;
    }
    if (n != cols)
    {
        rt.dimension_error();
        rt.drop(rt.depth() - depth);
        return result;
    }

    size_t row_perm[n];
    for (size_t i = 0; i < n; i++)
        row_perm[i] = i;

    base = n * n;

    for (size_t k = 0; k < n; k++)
    {
        if (program::interrupted())
            goto err;

        size_t     pivot = k;
        object_p   best_obj = echelon_element(pivot, k, n, base);
        if (!best_obj)
            goto err;
        algebraic_p best = best_obj->as_algebraic();
        if (!best)
            goto err;

        for (size_t i = k + 1; i < n; i++)
        {
            object_p cand_obj = echelon_element(i, k, n, base);
            if (!cand_obj)
                goto err;
            algebraic_p cand = cand_obj->as_algebraic();
            if (!cand)
                goto err;
            if (best->is_zero(false))
            {
                if (!cand->is_zero(false))
                {
                    pivot = i;
                    best  = cand;
                }
            }
            else if (!cand->is_zero(false) && smaller_magnitude(best, cand))
            {
                pivot = i;
                best  = cand;
            }
        }

        if (best->is_zero(false))
        {
            rt.zero_divide_error();
            goto err;
        }

        if (pivot != k)
        {
            if (!echelon_swap_rows(pivot, k, n, base))
                goto err;
            std::swap(row_perm[k], row_perm[pivot]);
        }

        object_p piv_obj = echelon_element(k, k, n, base);
        if (!piv_obj)
            goto err;
        algebraic_p piv = piv_obj->as_algebraic();
        if (!piv)
            goto err;

        for (size_t i = k + 1; i < n; i++)
        {
            object_p lead_obj = echelon_element(i, k, n, base);
            if (!lead_obj)
                goto err;
            algebraic_p lead = lead_obj->as_algebraic();
            if (!lead)
                goto err;

            cleaner     purge;
            algebraic_g mult = algebraic_g(lead) / algebraic_g(piv);
            if (!mult)
                goto err;
            mult = purge(mult);
            if (!rt.stack(base + ~echelon_index(i, k, n), +mult))
                goto err;

            for (size_t j = k + 1; j < n; j++)
            {
                cleaner purge2;
                object_p t_obj = echelon_element(i, j, n, base);
                object_p p_obj = echelon_element(k, j, n, base);
                if (!t_obj || !p_obj)
                    goto err;
                algebraic_p t_val = t_obj->as_algebraic();
                algebraic_p p_val = p_obj->as_algebraic();
                if (!t_val || !p_val)
                    goto err;
                algebraic_g nj = algebraic_g(t_val) - mult * algebraic_g(p_val);
                if (!nj)
                    goto err;
                nj = purge2(nj);
                if (!rt.stack(base + ~echelon_index(i, j, n), +nj))
                    goto err;
            }
        }
    }

    result.L = lu_pack_matrix(n, base, atype, lu_matrix_part::L, row_perm);
    if (!result.L)
        goto err;
    result.U = lu_pack_matrix(n, base, atype, lu_matrix_part::U, row_perm);
    if (!result.U)
        goto err;
    result.P = lu_pack_matrix(n, base, atype, lu_matrix_part::P, row_perm);
    if (!result.P)
        goto err;

    rt.drop(rt.depth() - depth);
    return result;

err:
    rt.drop(rt.depth() - depth);
    return result;
}


COMMAND_BODY(LU)
// ----------------------------------------------------------------------------
//   LU factorization (HP50G: P·A = L·U, stack order L U P)
// ----------------------------------------------------------------------------
{
    if (object_p obj = rt.top())
    {
        if (array_p m = obj->as<array>())
        {
            lu_result lr = array::lu_factorization(m);
            if (!lr.L || !lr.U || !lr.P)
                return ERROR;
            rt.drop(1);
            if (!rt.push(+lr.L) || !rt.push(+lr.U) || !rt.push(+lr.P))
                return ERROR;
            return OK;
        }
        rt.type_error();
    }
    return ERROR;
}


// ============================================================================
//
//   Cholesky, QR and LQ factorizations, condition number
//
// ============================================================================
//   Numerical matrix algorithms work on matrices stored on the RPL stack, so
//   that intermediate values survive garbage collection without allocating
//   arrays. The methods favor small code and stability at variable precision:
//   Householder reflections for QR, LQ and real Hessenberg reduction, Givens
//   rotations for complex matrices, Francis double-shift QR iterations as in
//   EISPACK hqr2 for real Schur forms, and the one-sided Jacobi method for SVD.
//   Reference: G. H. Golub and C. F. Van Loan, Matrix Computations, 4th ed.
//   The user-visible rationale is in the "Matrix algorithms" section of
//   doc/commands/matrix.md.

struct stack_matrix
// ----------------------------------------------------------------------------
//   A matrix stored on the RPL stack, in row-major order
// ----------------------------------------------------------------------------
//   The base is the distance from the top of stack to the first element, plus
//   one, like for the echelon_element function
{
    size_t rows;
    size_t cols;
    size_t base;

    algebraic_p get(size_t r, size_t c) const
    {
        if (object_p obj = rt.stack(base + ~echelon_index(r, c, cols)))
            return obj->as_algebraic();
        return nullptr;
    }
    bool set(size_t r, size_t c, algebraic_r value) const
    {
        return value && rt.stack(base + ~echelon_index(r, c, cols), +value);
    }
};


static bool push_integers(size_t count, size_t ones_every = 0)
// ----------------------------------------------------------------------------
//   Push zeroes on the stack, with ones every N items (identity matrix)
// ----------------------------------------------------------------------------
{
    for (size_t i = 0; i < count; i++)
    {
        uint value = ones_every && i % ones_every == 0;
        if (!rt.push(+integer::make(value)))
            return false;
    }
    return true;
}


static algebraic_p cholesky_element(const stack_matrix &w, size_t i, size_t j)
// ----------------------------------------------------------------------------
//   Compute one coefficient of the Cholesky factor
// ----------------------------------------------------------------------------
//   We compute the upper triangular U so that A = Uᴴ·U, in place:
//     U[i,i] = sqrt(A[i,i] - Σ(k<i) conj(U[k,i])·U[k,i])
//     U[i,j] = (A[i,j] - Σ(k<i) conj(U[k,i])·U[k,j]) / U[i,i]
{
    cleaner     purge;
    algebraic_g sum = w.get(i, j);
    for (size_t k = 0; k < i && sum; k++)
    {
        algebraic_g uki = w.get(k, i);
        algebraic_g ukj = w.get(k, j);
        if (!uki || !ukj)
            return nullptr;
        if (uki->is_complex())
            uki = conj::run(uki);
        sum = sum - uki * ukj;
    }
    if (!sum)
        return nullptr;
    if (i == j)
    {
        // Diagonal must be strictly positive for positive-definite matrices
        if (sum->is_real())
        {
            if (sum->is_zero(false) || sum->is_negative(false))
            {
                rt.domain_error();
                return nullptr;
            }
        }
        sum = sqrt::run(sum);
    }
    else
    {
        algebraic_g uii = w.get(i, i);
        sum = sum / uii;
    }
    return purge(sum);
}


static object_p upper_triangular_item(size_t, size_t,
                                      size_t r, size_t c, void *data)
// ----------------------------------------------------------------------------
//   Return an item from a stack matrix, zeroing below the diagonal
// ----------------------------------------------------------------------------
{
    stack_matrix *w = (stack_matrix *) data;
    if (c < r)
        return +integer::make(0);
    return w->get(r, c);
}


static object_p stack_matrix_item(size_t, size_t,
                                  size_t r, size_t c, void *data)
// ----------------------------------------------------------------------------
//   Return an item from a stack matrix
// ----------------------------------------------------------------------------
{
    stack_matrix *w = (stack_matrix *) data;
    return w->get(r, c);
}


static bool is_approximate(algebraic_r x)
// ----------------------------------------------------------------------------
//   Check if a value contains floating-point data
// ----------------------------------------------------------------------------
{
    if (complex_p z = x->as_complex())
    {
        algebraic_g re = z->re();
        algebraic_g im = z->im();
        return (re && re->is_fp()) || (im && im->is_fp());
    }
    return x->is_fp();
}


static bool is_hermitian(const stack_matrix &w)
// ----------------------------------------------------------------------------
//   Check if a square matrix is symmetric, or Hermitian if it is complex
// ----------------------------------------------------------------------------
//   The diagonal is checked too, since it must be real in a Hermitian matrix.
//   Integer, fraction and symbolic values must match exactly.
//   Floating-point values may differ by rounding errors, the tolerance being
//   relative to the magnitude of the two values being compared.
{
    algebraic_g eps = +decimal::make(1, 3 - large(Settings.Precision()));
    for (size_t i = 0; i < w.rows; i++)
    {
        for (size_t j = i; j < w.cols; j++)
        {
            cleaner     purge;
            algebraic_g x = w.get(i, j);
            algebraic_g y = w.get(j, i);
            if (!x || !y)
                return false;
            if (y->is_complex())
                y = conj::run(y);
            if (!y)
                return false;
            if (x->is_same_as(+y))
                continue;
            bool        approx = is_approximate(x) || is_approximate(y);
            algebraic_g diff   = x - y;
            if (!diff)
                return false;
            if (diff->is_zero(false))
                continue;
            if (approx)
            {
                algebraic_g scale = abs::run(x) + abs::run(y);
                scale = scale * eps;
                if (scale && !smaller_magnitude(scale, diff))
                    continue;
            }
            if (!rt.error())
                rt.domain_error();
            return false;
        }
    }
    return true;
}


array_p array::cholesky() const
// ----------------------------------------------------------------------------
//   Cholesky factorization of a positive-definite matrix, A = Uᴴ·U
// ----------------------------------------------------------------------------
//   Like on HP calculators, this returns the upper-triangular factor.
//   The matrix must be symmetric, or Hermitian if it is complex.
{
    size_t  n     = 0;
    size_t  cols  = 0;
    size_t  depth = rt.depth();
    array_g result;

    if (!is_matrix(&n, &cols, true))
    {
        rt.type_error();
    }
    else if (n != cols)
    {
        rt.dimension_error();
    }
    else
    {
        stack_matrix w  = { n, n, n * n };
        bool         ok = is_hermitian(w);
        for (size_t i = 0; ok && i < n; i++)
        {
            for (size_t j = i; ok && j < n; j++)
            {
                algebraic_g uij = cholesky_element(w, i, j);
                ok = !program::interrupted() && w.set(i, j, uij);
            }
        }
        if (ok)
            result = build(n, n, upper_triangular_item, &w);
    }

    rt.drop(rt.depth() - depth);
    return result;
}


static array_p array_argument()
// ----------------------------------------------------------------------------
//   Return the array on the first level of the stack, or emit a type error
// ----------------------------------------------------------------------------
{
    if (object_p obj = rt.top())
    {
        if (array_p m = obj->as<array>())
            return m;
        rt.type_error();
    }
    return nullptr;
}


COMMAND_BODY(Cholesky)
// ----------------------------------------------------------------------------
//   Cholesky factorization (HP50G: A = Uᵀ·U, returns U)
// ----------------------------------------------------------------------------
{
    if (object_p obj = rt.top())
    {
        if (array_p m = obj->as<array>())
        {
            array_g u = m->cholesky();
            if (u && rt.top(+u))
                return OK;
            return ERROR;
        }
        rt.type_error();
    }
    return ERROR;
}


struct stack_line
// ----------------------------------------------------------------------------
//   Part of a row or column of a stack matrix, starting at a given position
// ----------------------------------------------------------------------------
{
    const stack_matrix &matrix;
    bool                row;
    size_t              index;
    size_t              first;

    algebraic_p get(size_t i) const
    {
        return row ? matrix.get(index, first + i)
                   : matrix.get(first + i, index);
    }
    bool set(size_t i, algebraic_r value) const
    {
        return row ? matrix.set(index, first + i, value)
                   : matrix.set(first + i, index, value);
    }
};


static algebraic_p line_dot(const stack_line &a, const stack_line &b,
                            size_t count, bool hermitian = false)
// ----------------------------------------------------------------------------
//   Dot product of the first elements of two lines
// ----------------------------------------------------------------------------
//   This is shared by all algorithms that need a norm or a projection.
//   When `hermitian` is set, this is the Hermitian product, where the values
//   of the first line are conjugated, and we emit a type error for values
//   that are neither real nor complex.
{
    cleaner     purge;
    algebraic_g sum;
    for (size_t i = 0; i < count; i++)
    {
        algebraic_g x = a.get(i);
        algebraic_g y = b.get(i);
        if (!x || !y)
            return nullptr;
        if (hermitian)
        {
            if (x->is_complex())
            {
                x = conj::run(x);
            }
            else if (!x->is_real())
            {
                rt.type_error();
                return nullptr;
            }
        }
        x = x * y;
        sum = sum ? sum + x : x;
        if (!sum)
            return nullptr;
    }
    if (!sum)
        return integer::make(0);
    return purge(sum);
}


static bool line_subtract(const stack_line &x, algebraic_r scale,
                          const stack_line &u, size_t count,
                          bool hermitian = false)
// ----------------------------------------------------------------------------
//   Compute x = x - scale·u for the first elements of two lines
// ----------------------------------------------------------------------------
//   This is shared by all Householder reflections.
//   When `hermitian` is set, the values of u are conjugated.
{
    for (size_t i = 0; i < count; i++)
    {
        cleaner     purge;
        algebraic_g xi = x.get(i);
        algebraic_g ui = u.get(i);
        if (hermitian && ui && ui->is_complex())
            ui = conj::run(ui);
        xi = xi - scale * ui;
        xi = purge(xi);
        if (!x.set(i, xi))
            return false;
    }
    return true;
}


static bool reflect(const stack_matrix &w, bool rows,
                    size_t pos, size_t count,
                    const stack_line &a, const stack_line &b,
                    algebraic_r divisor, bool twice,
                    size_t first, size_t last, bool hermitian = false)
// ----------------------------------------------------------------------------
//   Apply the reflector I - b·aᵀ·factor to `count` rows or columns of w
// ----------------------------------------------------------------------------
//   When `hermitian` is set, the reflector is I - b·aᴴ·factor for columns
//   and I - bᴴ·a·factor for rows, as required for complex matrices.
//   For each line x across rows or columns pos..pos+count-1, computes
//   p = factor·(a·x) and then x = x - p·b. The factor is 2/divisor if `twice`
//   is set, 1/divisor if there is a divisor, and 1 otherwise.
//   This is used for the QR and LQ factorizations, for the reduction to
//   Hessenberg form and for the QR iterations of the Schur decomposition.
{
    for (size_t j = first; j < last; j++)
    {
        stack_line  x = { w, !rows, j, pos };
        algebraic_g p = line_dot(a, x, count, hermitian && rows);
        if (twice)
        {
            algebraic_g two = +integer::make(2);
            p = two * p;
        }
        if (divisor)
            p = p / divisor;
        if (!p || !line_subtract(x, p, b, count, hermitian && !rows))
            return false;
    }
    return true;
}


static algebraic_p real_part(algebraic_r x)
// ----------------------------------------------------------------------------
//   Real part of the result of a Hermitian product
// ----------------------------------------------------------------------------
{
    if (x && x->is_complex())
        return re::run(x);
    return x;
}


static bool householder_step(const stack_matrix &r,
                             const stack_matrix &q,
                             const stack_matrix &v,
                             size_t k)
// ----------------------------------------------------------------------------
//   Apply one Householder reflection to zero column k below the diagonal
// ----------------------------------------------------------------------------
//   With x the column k of R from row k down, we build v = x - α·e1,
//   where α = -sign(Re(x1))·‖x‖, and apply H = I - 2·v·vᵀ/(vᵀ·v) to get
//   R ← Hᴴ·R and Q ← Q·H. When x1 is complex, H is not Hermitian.
{
    size_t      m     = r.rows;
    size_t      n     = r.cols;
    algebraic_g zero  = +integer::make(0);

    // Copy column k of R in v
    for (size_t i = k; i < m; i++)
    {
        algebraic_g x = r.get(i, k);
        if (!x || !v.set(i - k, 0, x))
            return false;
    }

    // Compute the norm of x, nothing to do if the column is already zero
    size_t      count = m - k;
    stack_line  vl    = { v, false, 0, 0 };
    stack_line  rk    = { r, false, k, k };
    algebraic_g norm2 = real_part(line_dot(rk, vl, count, true));
    if (!norm2)
        return false;
    if (norm2->is_zero(false))
        return true;
    algebraic_g alpha = sqrt::run(norm2);
    algebraic_g xk    = v.get(0, 0);
    if (!alpha || !xk)
        return false;
    bool        cplx  = xk->is_complex();
    algebraic_g xre   = real_part(xk);
    if (!xre)
        return false;
    if (!xre->is_negative(false))
        alpha = zero - alpha;

    // Compute v = x - α·e1
    xk = xk - alpha;
    if (!v.set(0, 0, xk))
        return false;

    // Update the remaining columns of R and accumulate the reflection in Q
    if (cplx)
    {
        // Like LAPACK and the HP50G, use Hᴴ = I - v·vᴴ/(α·(α-x1)) so that
        // the diagonal of R is real, which makes H unitary but not Hermitian
        algebraic_g dr = (zero - alpha) * xk;
        algebraic_g dq = conj::run(dr);
        if (!dr || !dq)
            return false;
        if (dr->is_zero(false))
            return true;
        if (!reflect(r, true, k, count, vl, vl, dr, false, k + 1, n, true) ||
            !reflect(q, false, k, count, vl, vl, dq, false, 0, m, true)    ||
            program::interrupted())
            return false;
    }
    else
    {
        algebraic_g vnorm2 = real_part(line_dot(vl, vl, count, true));
        if (!vnorm2)
            return false;
        if (vnorm2->is_zero(false))
            return true;
        if (!reflect(r, true, k, count, vl, vl, vnorm2, true, k + 1, n, true) ||
            !reflect(q, false, k, count, vl, vl, vnorm2, true, 0, m, true)    ||
            program::interrupted())
            return false;
    }

    // Column k of R is now α followed by zeroes
    if (!r.set(k, k, alpha))
        return false;
    for (size_t i = k + 1; i < m; i++)
        if (!r.set(i, k, zero))
            return false;
    return true;
}


static bool swap_columns(const stack_matrix &w, size_t a, size_t b)
// ----------------------------------------------------------------------------
//   Swap two columns in a stack matrix
// ----------------------------------------------------------------------------
{
    for (size_t r = 0; r < w.rows; r++)
        if (!rt.swap(w.base + ~echelon_index(r, a, w.cols),
                     w.base + ~echelon_index(r, b, w.cols)))
            return false;
    return true;
}


static bool pivot_column(const stack_matrix &r, size_t k, size_t *perm)
// ----------------------------------------------------------------------------
//   Bring the remaining column with the largest norm in position k
// ----------------------------------------------------------------------------
{
    size_t      best = k;
    size_t      rows = r.rows - k;
    stack_line  lk   = { r, false, k, k };
    algebraic_g top  = real_part(line_dot(lk, lk, rows, true));
    for (size_t j = k + 1; top && j < r.cols; j++)
    {
        stack_line  lj   = { r, false, j, k };
        algebraic_g norm = real_part(line_dot(lj, lj, rows, true));
        if (!norm)
            return false;
        if (algebraic::compare(top, norm) < 0)
        {
            best = j;
            top  = norm;
        }
    }
    if (!top)
        return false;
    if (best != k)
    {
        std::swap(perm[k], perm[best]);
        return swap_columns(r, k, best);
    }
    return true;
}


struct permutation_context
// ----------------------------------------------------------------------------
//   Context for building a permutation matrix
// ----------------------------------------------------------------------------
{
    size_t *perm;
    bool    transpose;
};


static object_p permutation_item(size_t, size_t, size_t r, size_t c, void *data)
// ----------------------------------------------------------------------------
//   Return an item of the matrix moving column perm[c] to column c
// ----------------------------------------------------------------------------
{
    permutation_context *ctx = (permutation_context *) data;
    if (ctx->transpose)
        std::swap(r, c);
    return +integer::make(uint(ctx->perm[c] == r));
}


static array_p conjugate_transpose(array_r a)
// ----------------------------------------------------------------------------
//   Transpose a matrix, conjugating its elements
// ----------------------------------------------------------------------------
{
    algebraic_g t = +a->transpose();
    return array_p(conj::evaluate(t));
}


qr_result array::qr_factorization(array_r a, bool lq)
// ----------------------------------------------------------------------------
//   QR factorization using Householder reflections with column pivoting
// ----------------------------------------------------------------------------
//   For QR, we return Q, R and P such that A·P = Q·R, where Q is an m×m
//   orthogonal (unitary) matrix and R is an m×n upper-triangular matrix.
//   For LQ, we return L, Q and P such that P·A = L·Q, which is obtained by
//   transposing the QR factorization of the conjugate transpose of A.
//   For complex matrices, the reflections are those of LAPACK, so that the
//   diagonal of R is real like on the HP50G.
//   Like on the HP50G, at each step, we select the remaining column with the
//   largest norm, so that the diagonal of R has decreasing magnitude, and
//   we also apply a reflection to the last diagonal element.
{
    qr_result result;
    size_t    m     = 0;
    size_t    n     = 0;
    size_t    depth = rt.depth();
    array_g   src   = lq ? conjugate_transpose(a) : +a;

    if (!src)
        return result;
    if (!src->is_matrix(&m, &n, true) || m == 0 || n == 0)
    {
        rt.type_error();
        rt.drop(rt.depth() - depth);
        return result;
    }

    // Workspace on the stack: R (m×n), then Q (m×m), then v (m)
    if (push_integers(m * m, m + 1) && push_integers(m))
    {
        stack_matrix v     = { m, 1, m };
        stack_matrix q     = { m, m, m + m * m };
        stack_matrix r     = { m, n, m + m * m + m * n };
        size_t       steps = m < n ? m : n;
        bool         ok    = true;
        size_t       perm[n];

        for (size_t k = 0; k < n; k++)
            perm[k] = k;
        for (size_t k = 0; ok && k < steps; k++)
            ok = pivot_column(r, k, perm) && householder_step(r, q, v, k);

        if (ok)
        {
            array_g Q = build(m, m, stack_matrix_item, &q);
            array_g R = build(m, n, upper_triangular_item, &r);
            permutation_context ctx = { perm, lq };
            array_g P = build(n, n, permutation_item, &ctx);
            if (lq && Q && R)
            {
                Q = conjugate_transpose(Q);
                R = conjugate_transpose(R);
            }
            if (Q && R && P)
            {
                result.Q = Q;
                result.R = R;
                result.P = P;
            }
        }
    }

    rt.drop(rt.depth() - depth);
    return result;
}


static object::result qr_command(bool lq)
// ----------------------------------------------------------------------------
//   Shared code for the QR and LQ commands
// ----------------------------------------------------------------------------
{
    if (object_p obj = rt.top())
    {
        if (array_g m = obj->as<array>())
        {
            qr_result qr = array::qr_factorization(m, lq);
            if (!qr.Q || !qr.R || !qr.P)
                return object::ERROR;
            rt.drop(1);
            array_g first  = lq ? qr.R : qr.Q;
            array_g second = lq ? qr.Q : qr.R;
            if (rt.push(+first) && rt.push(+second) && rt.push(+qr.P))
                return object::OK;
            return object::ERROR;
        }
        rt.type_error();
    }
    return object::ERROR;
}


COMMAND_BODY(QRFactorization)
// ----------------------------------------------------------------------------
//   QR factorization (HP50G: A·P = Q·R, stack order Q R P)
// ----------------------------------------------------------------------------
//   This cannot be spelled QR like on the HP50G, because `qr` is the name of
//   a variable in the heat transfer equations of the equation library
// ----------------------------------------------------------------------------
{
    return qr_command(false);
}


COMMAND_BODY(LQ)
// ----------------------------------------------------------------------------
//   LQ factorization (HP50G: P·A = L·Q, stack order L Q P)
// ----------------------------------------------------------------------------
{
    return qr_command(true);
}


COMMAND_BODY(COND)
// ----------------------------------------------------------------------------
//   Condition number (HP50G: column norm of A times column norm of A⁻¹)
// ----------------------------------------------------------------------------
{
    array_g m = array_argument();
    if (!m)
        return ERROR;
    size_t rows = 0, cols = 0;
    if (!m->is_matrix(&rows, &cols, false))
    {
        rt.type_error();
        return ERROR;
    }
    if (rows != cols)
    {
        rt.dimension_error();
        return ERROR;
    }
    array_g     inv   = m->invert();
    algebraic_g ma    = +m;
    algebraic_g mi    = +inv;
    if (!inv)
        return ERROR;
    algebraic_g norm  = array::one_norm(ma, true);
    algebraic_g inorm = array::one_norm(mi, true);
    norm = norm * inorm;
    if (norm && rt.top(+norm))
        return OK;
    return ERROR;
}


#if CONFIG_MATRIX_DIAGONAL
// ============================================================================
//
//   Diagonal of a matrix
//
// ============================================================================

struct diagonal_context
// ----------------------------------------------------------------------------
//   Context for building a matrix from its diagonal, or the reverse
// ----------------------------------------------------------------------------
{
    stack_matrix source;
    size_t       count;
};


static object_p diagonal_matrix_item(size_t, size_t,
                                     size_t r, size_t c, void *data)
// ----------------------------------------------------------------------------
//   Return an item of a diagonal matrix built from a vector on the stack
// ----------------------------------------------------------------------------
{
    diagonal_context *ctx = (diagonal_context *) data;
    if (r != c || r >= ctx->count)
        return +integer::make(0);
    return ctx->source.get(0, r);
}


static object_p diagonal_vector_item(size_t, size_t,
                                     size_t r, size_t, void *data)
// ----------------------------------------------------------------------------
//   Return an item on the diagonal of a matrix on the stack
// ----------------------------------------------------------------------------
{
    diagonal_context *ctx = (diagonal_context *) data;
    return ctx->source.get(r, r);
}


COMMAND_BODY(ToDiagonal)
// ----------------------------------------------------------------------------
//   Extract the main diagonal of a matrix as a vector (HP50G: →DIAG)
// ----------------------------------------------------------------------------
{
    array_g m = array_argument();
    if (!m)
        return ERROR;
    size_t  rows = 0, cols = 0;
    size_t  depth = rt.depth();
    array_g result;
    if (m->is_matrix(&rows, &cols, true))
    {
        size_t           count = rows < cols ? rows : cols;
        diagonal_context ctx   = { { rows, cols, rows * cols }, count };
        result = array::build(count, 0, diagonal_vector_item, &ctx);
    }
    else
    {
        rt.type_error();
    }
    rt.drop(rt.depth() - depth);
    if (result && rt.top(+result))
        return OK;
    return ERROR;
}


COMMAND_BODY(FromDiagonal)
// ----------------------------------------------------------------------------
//   Build a matrix with the given vector on its diagonal (HP50G: DIAG→)
// ----------------------------------------------------------------------------
//   The dimensions are given either as a single number for a square matrix,
//   or as a list containing the number of rows and columns.
//   Extra elements in the vector are ignored, missing ones are set to zero.
{
    object_g dims = rt.stack(0);
    object_g obj  = rt.stack(1);
    if (!dims || !obj)
        return ERROR;
    array_g vec = obj->as<array>();
    if (!vec)
    {
        rt.type_error();
        return ERROR;
    }

    size_t rows = 0, cols = 0;
    if (!array::size_from_object(&rows, &cols, dims))
        return ERROR;
    if (!cols)
        cols = rows;
    if (!rows)
    {
        rt.dimension_error();
        return ERROR;
    }

    size_t  count = 0;
    size_t  depth = rt.depth();
    array_g result;
    if (vec->is_vector(&count, true))
    {
        diagonal_context ctx = { { 1, count, count }, count };
        result = array::build(rows, cols, diagonal_matrix_item, &ctx);
    }
    else
    {
        rt.type_error();
    }
    rt.drop(rt.depth() - depth);
    if (result && rt.drop() && rt.top(+result))
        return OK;
    return ERROR;
}
#endif // CONFIG_MATRIX_DIAGONAL


// ============================================================================
//
//   Jacobi rotations: symmetric eigenvalues and singular value decomposition
//
// ============================================================================

static bool load_real_matrix(array_r a, size_t &rows, size_t &cols)
// ----------------------------------------------------------------------------
//   Push a matrix on the stack, converting all elements to decimal
// ----------------------------------------------------------------------------
{
    if (!a->is_matrix(&rows, &cols, true) || !rows || !cols)
    {
        rt.type_error();
        return false;
    }
    size_t count = rows * cols;
    for (size_t i = 0; i < count; i++)
    {
        object_p obj = rt.stack(i);
        algebraic_g x = obj ? obj->as_algebraic() : nullptr;
        if (!x || !(x->is_real() || x->is_complex()))
        {
            rt.type_error();
            return false;
        }
        if (!algebraic::to_decimal(x) || !rt.stack(i, +x))
            return false;
    }
    return true;
}


static algebraic_p matrix_tolerance(const stack_matrix &w)
// ----------------------------------------------------------------------------
//   Value under which a coefficient is negligible for the current precision
// ----------------------------------------------------------------------------
{
    stack_line  all = { w, true, 0, 0 };
    algebraic_g sum = real_part(line_dot(all, all, w.rows * w.cols, true));
    algebraic_g eps = +decimal::make(1, 2 - large(Settings.Precision()));
    sum = sqrt::run(sum) * eps;
    return sum;
}


static algebraic_p rotated(algebraic_r c, algebraic_r x,
                           algebraic_r s, algebraic_r y)
// ----------------------------------------------------------------------------
//   Compute c·x + s·y
// ----------------------------------------------------------------------------
{
    cleaner     purge;
    algebraic_g r = c * x + s * y;
    return purge(r);
}


static bool jacobi_rotation(algebraic_r zeta, algebraic_g &c, algebraic_g &s)
// ----------------------------------------------------------------------------
//   Compute cosine and sine of the Jacobi rotation for cot(2θ) = zeta
// ----------------------------------------------------------------------------
{
    algebraic_g one = +integer::make(1);
    c = +integer::make(0);
    algebraic_g t   = abs::run(zeta) + sqrt::run(zeta * zeta + one);
    t = one / t;
    if (zeta->is_negative(false))
        t = c - t;
    c = one / sqrt::run(t * t + one);
    s = t * c;
    return c && s;
}


static const uint JACOBI_MAX_SWEEPS = 60;


// ============================================================================
//
//   Schur decomposition and eigenvalues of general matrices
//
// ============================================================================

static bool load_complex_matrix(array_r a, size_t &rows, size_t &cols,
                                bool &real)
// ----------------------------------------------------------------------------
//   Push a matrix on the stack, converting all elements to decimal
// ----------------------------------------------------------------------------
{
    if (!a->is_matrix(&rows, &cols, true) || !rows || !cols)
    {
        rt.type_error();
        return false;
    }
    size_t count = rows * cols;
    real = true;
    for (size_t i = 0; i < count; i++)
    {
        object_p obj = rt.stack(i);
        algebraic_g x = obj ? obj->as_algebraic() : nullptr;
        if (x && x->is_complex())
        {
            real = false;
            algebraic_g re = re::run(x);
            algebraic_g im = im::run(x);
            if (!re || !im || !re->is_real() || !im->is_real())
            {
                rt.type_error();
                return false;
            }
            if (!algebraic::to_decimal(re) || !algebraic::to_decimal(im))
                return false;
            x = +rectangular::make(re, im);
        }
        else if (!x || !x->is_real())
        {
            rt.type_error();
            return false;
        }
        else if (!algebraic::to_decimal(x))
        {
            return false;
        }
        if (!x || !rt.stack(i, +x))
            return false;
    }
    return true;
}


static algebraic_p conjugate(algebraic_r x)
// ----------------------------------------------------------------------------
//   Complex conjugate, leaving real values alone
// ----------------------------------------------------------------------------
{
    if (x && x->is_complex())
        return conj::run(x);
    return x;
}


static algebraic_p complex_sqrt(algebraic_r x)
// ----------------------------------------------------------------------------
//   Square root giving complex results irrespective of settings
// ----------------------------------------------------------------------------
{
    if (x && x->is_real() && x->is_negative(false))
    {
        algebraic_g zero = +integer::make(0);
        algebraic_g im   = sqrt::run(zero - x);
        return rectangular::make(zero, im);
    }
    return sqrt::run(x);
}


static bool combine(const stack_matrix &w, size_t p, size_t q,
                    algebraic_r xx, algebraic_r xy,
                    algebraic_r yx, algebraic_r yy,
                    bool rows, size_t first, size_t last)
// ----------------------------------------------------------------------------
//   Linear combination of two columns (or rows) p and q of a stack matrix
// ----------------------------------------------------------------------------
//   Computes x' = xx·x + xy·y and y' = yx·x + yy·y, where x and y are the
//   elements of columns (or rows) p and q in rows (or columns) first..last-1
{
    for (size_t k = first; k < last; k++)
    {
        algebraic_g x  = rows ? w.get(p, k) : w.get(k, p);
        algebraic_g y  = rows ? w.get(q, k) : w.get(k, q);
        algebraic_g xr = rotated(xx, x, xy, y);
        algebraic_g yr = rotated(yx, x, yy, y);
        if (!(rows ? w.set(p, k, xr) : w.set(k, p, xr)) ||
            !(rows ? w.set(q, k, yr) : w.set(k, q, yr)))
            return false;
    }
    return true;
}


struct givens
// ----------------------------------------------------------------------------
//   Complex Givens rotation G = [[conj(a) conj(b)][-b a]] zeroing (x,y)
// ----------------------------------------------------------------------------
//   With r = sqrt(|x|²+|y|²), a = x/r and b = y/r, we have G·[x;y] = [r;0]
{
    algebraic_g a, b, ca, cb, mb, mcb;

    bool set(algebraic_r sa, algebraic_r sb)
    {
        algebraic_g zero = +integer::make(0);
        a   = sa;
        b   = sb;
        ca  = conjugate(a);
        cb  = conjugate(b);
        mb  = zero - b;
        mcb = zero - cb;
        return a && b && ca && cb && mb && mcb;
    }
    bool compute(algebraic_r x, algebraic_r y)
    {
        algebraic_g ax = abs::run(x);
        algebraic_g ay = abs::run(y);
        algebraic_g r  = sqrt::run(ax * ax + ay * ay);
        algebraic_g sa = x / r;
        algebraic_g sb = y / r;
        return set(sa, sb);
    }
    bool left(const stack_matrix &w, size_t p, size_t q,
              size_t first, size_t last) const
    {
        // Compute G·W on rows p and q
        return combine(w, p, q, ca, cb, mb, a, true, first, last);
    }
    bool right(const stack_matrix &w, size_t p, size_t q,
               size_t first, size_t last) const
    {
        // Compute W·Gᴴ on columns p and q
        return combine(w, p, q, a, b, mcb, ca, false, first, last);
    }
};


static bool hessenberg(const stack_matrix &h, const stack_matrix &q)
// ----------------------------------------------------------------------------
//   Reduce a matrix to upper Hessenberg form H, with A = Q·H·Qᴴ
// ----------------------------------------------------------------------------
{
    size_t      n    = h.rows;
    algebraic_g zero = +integer::make(0);
    for (size_t k = 0; k + 2 < n; k++)
    {
        for (size_t i = k + 2; i < n; i++)
        {
            algebraic_g x = h.get(k + 1, k);
            algebraic_g y = h.get(i, k);
            if (!x || !y || program::interrupted())
                return false;
            if (y->is_zero(false))
                continue;
            givens g;
            if (!g.compute(x, y)                ||
                !g.left(h, k + 1, i, k, n)      ||
                !g.right(h, k + 1, i, 0, n)     ||
                !g.right(q, k + 1, i, 0, n)     ||
                !h.set(i, k, zero))
                return false;
        }
    }
    return true;
}


static algebraic_p wilkinson_shift(const stack_matrix &h, size_t hi)
// ----------------------------------------------------------------------------
//   Eigenvalue of the trailing 2x2 block that is closest to the last element
// ----------------------------------------------------------------------------
{
    cleaner     purge;
    algebraic_g a    = h.get(hi - 1, hi - 1);
    algebraic_g b    = h.get(hi - 1, hi);
    algebraic_g c    = h.get(hi, hi - 1);
    algebraic_g d    = h.get(hi, hi);
    algebraic_g two  = +integer::make(2);
    algebraic_g half = (a - d) / two;
    algebraic_g root = complex_sqrt(half * half + b * c);
    algebraic_g plus = half + root;
    algebraic_g minus = half - root;
    if (!plus || !minus)
        return nullptr;
    d = d + (smaller_magnitude(plus, minus) ? plus : minus);
    return purge(d);
}


static bool shift_diagonal(const stack_matrix &h, size_t lo, size_t hi,
                           algebraic_r shift, bool add)
// ----------------------------------------------------------------------------
//   Add or subtract the shift on the diagonal of the active window
// ----------------------------------------------------------------------------
{
    for (size_t k = lo; k <= hi; k++)
    {
        cleaner     purge;
        algebraic_g d = h.get(k, k);
        d = add ? d + shift : d - shift;
        d = purge(d);
        if (!h.set(k, k, d))
            return false;
    }
    return true;
}


static const uint SCHUR_MAX_ITERATIONS = 40;


static bool schur_iterations(const stack_matrix &h,
                             const stack_matrix &q,
                             const stack_matrix &rot)
// ----------------------------------------------------------------------------
//   Shifted QR iterations turning a Hessenberg matrix into a triangular one
// ----------------------------------------------------------------------------
//   On exit, h contains the upper-triangular T, and q contains the unitary
//   matrix Q such that A = Q·T·Qᴴ. This is the complex Schur form, including
//   for real matrices that have complex eigenvalues.
{
    size_t      n    = h.rows;
    algebraic_g zero = +integer::make(0);
    algebraic_g one  = +integer::make(1);
    algebraic_g tol  = matrix_tolerance(h);
    size_t      hi   = n - 1;
    uint        iter = 0;
    if (!tol)
        return false;

    while (hi > 0)
    {
        // Look for a negligible subdiagonal element to split the problem
        size_t lo = hi;
        while (lo > 0)
        {
            algebraic_g sub = h.get(lo, lo - 1);
            if (!sub)
                return false;
            if (!smaller_magnitude(tol, sub))
            {
                if (!h.set(lo, lo - 1, zero))
                    return false;
                break;
            }
            lo--;
        }
        if (lo == hi)
        {
            hi--;
            iter = 0;
            continue;
        }
        if (++iter > SCHUR_MAX_ITERATIONS || program::interrupted())
        {
            if (!rt.error())
                rt.domain_error();
            return false;
        }

        // Compute the shift, with an exceptional shift if we stagnate
        algebraic_g shift = wilkinson_shift(h, hi);
        if (iter % 10 == 0)
        {
            algebraic_g sub = h.get(hi, hi - 1);
            shift = shift + abs::run(sub);
        }
        if (!shift || !shift_diagonal(h, lo, hi, shift, false))
            return false;

        // QR factorization of the active window using Givens rotations
        for (size_t k = lo; k < hi; k++)
        {
            algebraic_g x = h.get(k, k);
            algebraic_g y = h.get(k + 1, k);
            givens g;
            if (!x || !y)
                return false;
            if (y->is_zero(false))
            {
                if (!rot.set(k, 0, one) || !rot.set(k, 1, zero))
                    return false;
                continue;
            }
            if (!g.compute(x, y)                        ||
                !g.left(h, k, k + 1, k, n)              ||
                !h.set(k + 1, k, zero)                  ||
                !rot.set(k, 0, g.a) || !rot.set(k, 1, g.b))
                return false;
        }

        // Compute R·Q and accumulate the rotations in Q
        for (size_t k = lo; k < hi; k++)
        {
            algebraic_g a = rot.get(k, 0);
            algebraic_g b = rot.get(k, 1);
            givens g;
            if (!a || !b)
                return false;
            if (b->is_zero(false))
                continue;
            if (!g.set(a, b)                            ||
                !g.right(h, k, k + 1, 0, k + 2)         ||
                !g.right(q, k, k + 1, 0, n))
                return false;
        }

        if (!shift_diagonal(h, lo, hi, shift, true))
            return false;
    }
    return true;
}


static bool isolate_eigenvalues(const stack_matrix &h,
                                const stack_matrix &q,
                                size_t &lo, size_t &hi)
// ----------------------------------------------------------------------------
//   Permute a matrix to move isolated eigenvalues out of rows lo..hi
// ----------------------------------------------------------------------------
//   A row or column that is zero outside of the diagonal gives an eigenvalue.
//   Like on the HP50G and in the LAPACK balancing step, such rows are moved
//   to the bottom of the matrix, and such columns are moved to the left.
//   The permutations are recorded in q.
{
    size_t n = h.rows;
    lo = 0;
    hi = n - 1;
    for (uint columns = 0; columns < 2; columns++)
    {
        bool found = true;
        while (found && lo < hi)
        {
            found = false;
            for (size_t k = 0; !found && k <= hi - lo; k++)
            {
                size_t j = columns ? lo + k : hi - k;
                found = true;
                for (size_t i = lo; found && i <= hi; i++)
                {
                    algebraic_g x = columns ? h.get(i, j) : h.get(j, i);
                    if (!x)
                        return false;
                    found = i == j || x->is_zero(false);
                }
                if (found)
                {
                    size_t t = columns ? lo++ : hi--;
                    if (j != t)
                    {
                        for (size_t c = 0; c < n; c++)
                            if (!rt.swap(h.base + ~echelon_index(j, c, n),
                                         h.base + ~echelon_index(t, c, n)))
                                return false;
                        if (!swap_columns(h, j, t) || !swap_columns(q, j, t))
                            return false;
                    }
                }
            }
        }
    }
    return true;
}


static bool real_hessenberg(const stack_matrix &h,
                            const stack_matrix &q,
                            const stack_matrix &u,
                            size_t lo, size_t hi)
// ----------------------------------------------------------------------------
//   Reduce a real matrix to upper Hessenberg form H, with A = Q·H·Qᵀ
// ----------------------------------------------------------------------------
//   This uses Householder reflectors with the same sign conventions as the
//   EISPACK `orthes` routine, which gives the same results as the HP50G.
//   Only rows and columns lo..hi need to be reduced.
{
    size_t      n    = h.rows;
    size_t      end  = hi + 1;
    algebraic_g zero = +integer::make(0);
    for (size_t m = lo + 1; m + 1 < end; m++)
    {
        algebraic_g scale = zero;
        for (size_t i = m; i < end; i++)
        {
            algebraic_g x = h.get(i, m - 1);
            scale = scale + x * x;
            if (!u.set(i, 0, x))
                return false;
        }
        if (!scale || program::interrupted())
            return false;
        if (scale->is_zero(false))
            continue;
        algebraic_g g = sqrt::run(scale);
        algebraic_g x = u.get(m, 0);
        if (!g || !x)
            return false;
        if (!x->is_negative(false) && !x->is_zero(false))
            g = zero - g;
        scale = scale - x * g;
        x = x - g;
        stack_line ul = { u, false, 0, m };
        if (!scale || !u.set(m, 0, x)                           ||
            !reflect(h, true, m, end - m, ul, ul, scale, false, m, n)    ||
            !reflect(h, false, m, end - m, ul, ul, scale, false, 0, end) ||
            !reflect(q, false, m, end - m, ul, ul, scale, false, 0, n)   ||
            !h.set(m, m - 1, g))
            return false;
        for (size_t i = m + 1; i < end; i++)
            if (!h.set(i, m - 1, zero))
                return false;
    }
    return true;
}


static bool real_schur_iterations(const stack_matrix &h, const stack_matrix &v,
                                  const stack_matrix &u, size_t lo, size_t hi)
// ----------------------------------------------------------------------------
//   Francis double-shift QR iterations on a real Hessenberg matrix
// ----------------------------------------------------------------------------
//   On exit, h contains the real Schur form T, which is upper triangular
//   except for 2x2 diagonal blocks holding complex conjugate eigenvalues,
//   and v contains the orthogonal matrix Q such that A = Q·T·Qᵀ.
//   This follows the classical EISPACK `hqr2` algorithm, except that pairs of
//   real eigenvalues are ordered like on the HP50G.
//   The iterations only apply to rows and columns low..hi.
{
    int         nn      = int(h.rows);
    int         low     = int(lo);
    int         n       = int(hi);
    uint        iter    = 0;
    algebraic_g zero    = +integer::make(0);
    algebraic_g one     = +integer::make(1);
    algebraic_g two     = +integer::make(2);
    algebraic_g eps     = +decimal::make(1, -large(Settings.Precision()));
    algebraic_g tol     = matrix_tolerance(h);
    algebraic_g exshift = zero;
    algebraic_g p, q, r, s, w, x, y, z;

    while (n >= low)
    {
        if (rt.error() || program::interrupted())
            return false;

        // Look for a negligible subdiagonal element to split the problem
        int l = n;
        while (l > low)
        {
            x = h.get(l - 1, l - 1);
            y = h.get(l, l);
            s = abs::run(x) + abs::run(y);
            if (!s)
                return false;
            if (s->is_zero(false))
                s = tol;
            else
                s = s * eps;
            x = h.get(l, l - 1);
            if (!s || !x)
                return false;
            if (x->is_zero(false) || smaller_magnitude(x, s))
            {
                if (!h.set(l, l - 1, zero))
                    return false;
                break;
            }
            l--;
        }

        if (l == n)
        {
            // One real eigenvalue found
            x = h.get(n, n);
            x = x + exshift;
            if (!h.set(n, n, x))
                return false;
            n--;
            iter = 0;
            continue;
        }

        x = h.get(n, n);
        y = h.get(n - 1, n - 1);
        w = h.get(n, n - 1);
        z = h.get(n - 1, n);
        w = w * z;

        if (l == n - 1)
        {
            // Two eigenvalues found, check if real or complex conjugate
            algebraic_g a = y + exshift;
            algebraic_g d = x + exshift;
            p = (y - x) / two;
            q = p * p + w;
            x = h.get(n, n - 1);
            if (!q || !x || !h.set(n, n, d) || !h.set(n - 1, n - 1, a))
                return false;
            bool real = !q->is_negative(false);
            bool neg  = x->is_negative(false);
            if (real)
            {
                // Real pair: rotate to make the block upper triangular.
                // Like the HP50G, pick the root from the sign of the lower
                // element, where EISPACK and LAPACK use the sign of p
                z = sqrt::run(q);
                if (neg)
                    z = zero - z;
                if (p->is_zero(false) || p->is_negative(false) == neg)
                    z = p + z;
                else
                    z = (zero - w) / (p - z);
                r = sqrt::run(x * x + z * z);
                if (neg)
                    r = zero - r;
                p = x / r;
                q = z / r;
            }
            else if (!p->is_zero(false))
            {
                // Complex pair: rotate to make the diagonal elements equal,
                // which is the standard form used by LAPACK and the HP50G
                z = h.get(n - 1, n);
                s = z + x;
                r = sqrt::run(s * s + two * two * p * p);
                q = sqrt::run((one + abs::run(s) / r) / two);
                p = p / (r * q);
                if (!s->is_negative(false))
                    p = zero - p;
            }
            else
            {
                p = nullptr;
            }
            if (p)
            {
                r = zero - p;
                if (!q || !r ||
                    !combine(h, n - 1, n, q, p, r, q, true, n - 1, nn)   ||
                    !combine(h, n - 1, n, q, p, r, q, false, 0, n + 1)   ||
                    !combine(v, n - 1, n, q, p, r, q, false, 0, nn))
                    return false;
                if (real)
                {
                    if (!h.set(n, n - 1, zero))
                        return false;
                }
                else
                {
                    a = (a + d) / two;
                    if (!h.set(n, n, a) || !h.set(n - 1, n - 1, a))
                        return false;
                }
            }
            if (rt.error())
                return false;
            n -= 2;
            iter = 0;
            continue;
        }

        if (++iter > SCHUR_MAX_ITERATIONS)
        {
            rt.domain_error();
            return false;
        }
        if (iter % 10 == 0)
        {
            // Exceptional shift when we stagnate
            exshift = exshift + x;
            if (!shift_diagonal(h, low, n, x, false))
                return false;
            x = h.get(n, n - 1);
            y = h.get(n - 1, n - 2);
            s = abs::run(x) + abs::run(y);
            x = s * +decimal::make(75, -2);
            y = x;
            w = s * s * +decimal::make(-4375, -4);
        }

        // Look for two consecutive small sub-diagonal elements
        int m = n - 2;
        while (m >= l)
        {
            algebraic_g hmm = h.get(m, m);
            algebraic_g h10 = h.get(m + 1, m);
            algebraic_g h01 = h.get(m, m + 1);
            algebraic_g h11 = h.get(m + 1, m + 1);
            r = x - hmm;
            s = y - hmm;
            p = (r * s - w) / h10 + h01;
            q = h11 - hmm - r - s;
            r = h.get(m + 2, m + 1);
            s = abs::run(p) + abs::run(q) + abs::run(r);
            if (!s)
                return false;
            if (!s->is_zero(false))
            {
                p = p / s;
                q = q / s;
                r = r / s;
            }
            if (m == l)
                break;
            algebraic_g sub = h.get(m, m - 1);
            algebraic_g up  = h.get(m - 1, m - 1);
            sub = abs::run(sub) * (abs::run(q) + abs::run(r));
            up  = eps * abs::run(p)
                * (abs::run(up) + abs::run(hmm) + abs::run(h11));
            if (!sub || !up)
                return false;
            if (smaller_magnitude(sub, up))
                break;
            m--;
        }
        for (int i = m + 2; i <= n; i++)
            if (!h.set(i, i - 2, zero) || (i > m + 2 && !h.set(i, i - 3, zero)))
                return false;

        // Double QR step involving rows l:n and columns m:n
        for (int k = m; k < n; k++)
        {
            bool three = k != n - 1;
            if (k != m)
            {
                p = h.get(k, k - 1);
                q = h.get(k + 1, k - 1);
                r = three ? h.get(k + 2, k - 1) : +zero;
                x = abs::run(p) + abs::run(q) + abs::run(r);
                if (!x)
                    return false;
                if (x->is_zero(false))
                    continue;
                p = p / x;
                q = q / x;
                r = r / x;
            }
            s = sqrt::run(p * p + q * q + r * r);
            if (!s)
                return false;
            if (s->is_zero(false))
                continue;
            if (p->is_negative(false))
                s = zero - s;
            if (k != m)
            {
                z = zero - s * x;
                if (!h.set(k, k - 1, z) || !h.set(k + 1, k - 1, zero) ||
                    (three && !h.set(k + 2, k - 1, zero)))
                    return false;
            }
            else if (l != m)
            {
                z = h.get(k, k - 1);
                z = zero - z;
                if (!h.set(k, k - 1, z))
                    return false;
            }
            p = p + s;
            algebraic_g a[3] = { one, q / p, r / p };
            algebraic_g b[3] = { p / s, q / s, r / s };
            size_t      last  = size_t(n < k + 3 ? n : k + 3) + 1;
            size_t      count = three ? 3 : 2;
            stack_line  al    = { u, false, 0, 0 };
            stack_line  bl    = { u, false, 1, 0 };
            for (size_t i = 0; i < 3; i++)
                if (!al.set(i, a[i]) || !bl.set(i, b[i]))
                    return false;
            if (!reflect(h, true, k, count, al, bl, nullptr, false, k, nn)  ||
                !reflect(h, false, k, count, bl, al, nullptr, false, 0, last) ||
                !reflect(v, false, k, count, bl, al, nullptr, false, 0, nn))
                return false;
        }
    }
    return true;
}


static object_p diagonal_item(size_t, size_t, size_t r, size_t, void *data)
// ----------------------------------------------------------------------------
//   Return an item on the diagonal of a stack matrix
// ----------------------------------------------------------------------------
{
    stack_matrix *w = (stack_matrix *) data;
    return w->get(r, r);
}


static algebraic_p chop(algebraic_r x, algebraic_r tol)
// ----------------------------------------------------------------------------
//   Replace negligible real and imaginary parts of a value with zero
// ----------------------------------------------------------------------------
{
    if (!x || !tol)
        return nullptr;
    algebraic_g zero = +decimal::make(0);
    if (x->is_complex())
    {
        algebraic_g re = re::run(x);
        algebraic_g im = im::run(x);
        if (!re || !im)
            return nullptr;
        if (smaller_magnitude(im, tol))
            return smaller_magnitude(re, tol) ? +zero : +re;
        if (smaller_magnitude(re, tol))
            return rectangular::make(zero, im);
    }
    else if (smaller_magnitude(x, tol))
    {
        return zero;
    }
    return x;
}


schur_result array::schur(array_r a, schur_mode mode)
// ----------------------------------------------------------------------------
//   Schur decomposition of a square matrix, eigenvalues and eigenvectors
// ----------------------------------------------------------------------------
//   In SCHUR mode, return Q and T such that A = Q·T·Qᴴ.
//   In VALUES mode, return the eigenvalues in T as a vector.
//   In VECTORS mode, return the eigenvectors in Q and the eigenvalues in T.
//   Real matrices give the real Schur form, where T has 2x2 diagonal blocks
//   for complex conjugate eigenvalues, like on the HP50G. Eigenvalues are
//   given in the order in which they appear on the diagonal of T.
{
    schur_result result;
    size_t       n     = 0;
    size_t       cols  = 0;
    size_t       depth = rt.depth();
    bool         real  = true;

    if (load_complex_matrix(a, n, cols, real))
    {
        if (n != cols)
        {
            rt.dimension_error();
        }
        else if (push_integers(n * n, n + 1) &&
                 push_integers(2 * n * n + 2 * n))
        {
            // Stack matrices: H, Q, rotations, Y (triangular eigenvectors), V
            size_t       nn  = n * n;
            stack_matrix v   = { n, n, nn };
            stack_matrix y   = { n, n, 2 * nn };
            stack_matrix rot = { n, 2, 2 * nn + 2 * n };
            stack_matrix q   = { n, n, 3 * nn + 2 * n };
            stack_matrix h   = { n, n, 4 * nn + 2 * n };
            algebraic_g  tol = matrix_tolerance(h);
            size_t       lo  = 0;
            size_t       hi  = n - 1;
            if (tol && tol->is_zero(false))
                tol = +decimal::make(1, -large(Settings.Precision()));
            bool         ok  = tol &&
                (real
                 ? (isolate_eigenvalues(h, q, lo, hi) &&
                    real_hessenberg(h, q, rot, lo, hi) &&
                    real_schur_iterations(h, q, rot, lo, hi))
                 : hessenberg(h, q) && schur_iterations(h, q, rot));

            if (ok && mode == schur_mode::SCHUR)
            {
                array_g Q = build(n, n, stack_matrix_item, &q);
                array_g T = build(n, n, stack_matrix_item, &h);
                if (Q && T)
                {
                    result.Q = Q;
                    result.T = T;
                }
                ok = false;
            }

            // Turn 2x2 blocks of the real Schur form into complex eigenvalues
            for (size_t k = 0; ok && real && k + 1 < n; k++)
            {
                algebraic_g c = h.get(k + 1, k);
                if (c && !c->is_zero(false))
                {
                    algebraic_g a    = h.get(k, k);
                    algebraic_g b    = h.get(k, k + 1);
                    algebraic_g d    = h.get(k + 1, k + 1);
                    algebraic_g two  = +integer::make(2);
                    algebraic_g zero = +integer::make(0);
                    algebraic_g half = (a - d) / two;
                    algebraic_g x    = complex_sqrt(half * half + b * c);
                    x = half + x;
                    givens      g;
                    ok = g.compute(x, c)                    &&
                         g.left(h, k, k + 1, k, n)          &&
                         g.right(h, k, k + 1, 0, k + 2)     &&
                         g.right(q, k, k + 1, 0, n)         &&
                         h.set(k + 1, k, zero);
                }
            }

            // Replace negligible real and imaginary parts with zero
            for (size_t k = 0; ok && k < n; k++)
            {
                algebraic_g d = h.get(k, k);
                d = chop(d, tol);
                ok = h.set(k, k, d);
            }

            if (ok && mode == schur_mode::VECTORS)
            {
                // Eigenvectors of T by back-substitution, in columns of Y
                algebraic_g one = +integer::make(1);
                for (size_t k = 0; ok && k < n; k++)
                {
                    algebraic_g lambda = h.get(k, k);
                    ok = y.set(k, k, one);
                    for (size_t i = k; ok && i-- > 0; )
                    {
                        cleaner     purge;
                        algebraic_g sum = +integer::make(0);
                        for (size_t j = i + 1; j <= k; j++)
                        {
                            algebraic_g t  = h.get(i, j);
                            algebraic_g yj = y.get(j, k);
                            sum = sum - t * yj;
                        }
                        algebraic_g den = h.get(i, i);
                        den = den - lambda;
                        if (den && !smaller_magnitude(tol, den))
                            den = tol;
                        sum = sum / den;
                        sum = purge(sum);
                        ok = y.set(i, k, sum) && !program::interrupted();
                    }
                }

                // Compute V = Q·Y, scaled so that the largest component is 1
                large prec = Settings.Precision();
                for (size_t c = 0; ok && c < n; c++)
                {
                    algebraic_g largest;
                    algebraic_g eps = +decimal::make(1, 2 - prec);
                    for (size_t r = 0; ok && r < n; r++)
                    {
                        cleaner     purge;
                        algebraic_g sum = +integer::make(0);
                        for (size_t j = 0; j <= c; j++)
                        {
                            algebraic_g qrj = q.get(r, j);
                            algebraic_g yjc = y.get(j, c);
                            sum = sum + qrj * yjc;
                        }
                        sum = purge(sum);
                        ok = v.set(r, c, sum);
                        if (ok && (!largest || smaller_magnitude(largest, sum)))
                            largest = sum;
                    }
                    for (size_t r = 0; ok && r < n; r++)
                    {
                        cleaner     purge;
                        algebraic_g x = v.get(r, c);
                        x = x / largest;
                        x = chop(x, eps);
                        x = purge(x);
                        ok = v.set(r, c, x);
                    }
                }
            }

            if (ok)
            {
                array_g values = build(n, 0, diagonal_item, &h);
                array_g vecs   = values;
                if (mode == schur_mode::VECTORS)
                    vecs = build(n, n, stack_matrix_item, &v);
                if (values && vecs)
                {
                    result.T = values;
                    result.Q = vecs;
                }
            }
        }
    }
    rt.drop(rt.depth() - depth);
    return result;
}


#if CONFIG_MATRIX_SCHUR
COMMAND_BODY(Schur)
// ----------------------------------------------------------------------------
//   Schur decomposition (HP50G: A → Q T with A = Q·T·Qᴴ)
// ----------------------------------------------------------------------------
{
    array_g m = array_argument();
    if (!m)
        return ERROR;
    schur_result r = array::schur(m, schur_mode::SCHUR);
    if (r.Q && r.T && rt.top(+r.Q) && rt.push(+r.T))
        return OK;
    return ERROR;
}


COMMAND_BODY(SRAD)
// ----------------------------------------------------------------------------
//   Spectral radius, the largest magnitude of the eigenvalues
// ----------------------------------------------------------------------------
{
    array_g m = array_argument();
    if (!m)
        return ERROR;
    schur_result r = array::schur(m, schur_mode::VALUES);
    if (!r.T)
        return ERROR;
    algebraic_g radius;
    for (object_p item : *r.T)
    {
        algebraic_g x = item->as_algebraic();
        x = abs::run(x);
        if (!x)
            return ERROR;
        if (!radius || algebraic::compare(radius, x) < 0)
            radius = x;
    }
    if (radius && rt.top(+radius))
        return OK;
    return ERROR;
}
#endif // CONFIG_MATRIX_SCHUR


static object_p stack_matrix_item_vector(size_t, size_t,
                                         size_t r, size_t, void *data)
// ----------------------------------------------------------------------------
//   Return an item from a stack matrix containing a single row
// ----------------------------------------------------------------------------
{
    stack_matrix *w = (stack_matrix *) data;
    return w->get(0, r);
}


static object_p transposed_item(size_t, size_t, size_t r, size_t c, void *data)
// ----------------------------------------------------------------------------
//   Return an item from the transpose of a stack matrix
// ----------------------------------------------------------------------------
{
    stack_matrix *w = (stack_matrix *) data;
    return w->get(c, r);
}


eigen_result array::eigen(array_r m, bool vectors)
// ----------------------------------------------------------------------------
//   Compute eigenvalues and eigenvectors of a matrix
// ----------------------------------------------------------------------------
{
    eigen_result result;
    schur_mode   mode = vectors ? schur_mode::VECTORS : schur_mode::VALUES;
    schur_result sr   = schur(m, mode);
    result.values  = sr.T;
    result.vectors = sr.Q;
    return result;
}


COMMAND_BODY(EGV)
// ----------------------------------------------------------------------------
//   Eigenvectors and eigenvalues (HP50G: A → EVec EVal)
// ----------------------------------------------------------------------------
{
    array_g m = array_argument();
    if (!m)
        return ERROR;
    eigen_result eig = array::eigen(m, true);
    if (eig.values && eig.vectors &&
        rt.top(+eig.vectors) && rt.push(+eig.values))
        return OK;
    return ERROR;
}


COMMAND_BODY(EGVL)
// ----------------------------------------------------------------------------
//   Eigenvalues of a matrix
// ----------------------------------------------------------------------------
{
    array_g m = array_argument();
    if (!m)
        return ERROR;
    eigen_result eig = array::eigen(m, false);
    if (eig.values && rt.top(+eig.values))
        return OK;
    return ERROR;
}


static bool one_sided_jacobi(const stack_matrix &g, const stack_matrix &v)
// ----------------------------------------------------------------------------
//   One-sided Jacobi (Hestenes) method, making columns of g orthogonal
// ----------------------------------------------------------------------------
//   On exit, g contains U·Σ and v contains V such that A·V = U·Σ
//   Two columns are orthogonal when their product is below what rounding
//   gives for it, i.e. half a unit in the last place for each of the rows.
//   A tighter bound would keep rotating on noise until the last sweep.
{
    size_t      n   = g.cols;
    algebraic_g two = +integer::make(2);
    large       exp = 1 - large(Settings.Precision());
    algebraic_g eps = +decimal::make(large(g.rows), exp);
    eps = eps * eps;

    for (uint sweep = 0; sweep < JACOBI_MAX_SWEEPS; sweep++)
    {
        bool rotations = false;
        for (size_t p = 0; p + 1 < n; p++)
        {
            for (size_t q = p + 1; q < n; q++)
            {
                stack_line  gp    = { g, false, p, 0 };
                stack_line  gq    = { g, false, q, 0 };
                algebraic_g alpha = real_part(line_dot(gp, gp, g.rows, true));
                algebraic_g beta  = real_part(line_dot(gq, gq, g.rows, true));
                algebraic_g gamma = line_dot(gp, gq, g.rows, true);
                if (!alpha || !beta || !gamma || program::interrupted())
                    return false;
                algebraic_g limit = alpha * beta * eps;
                algebraic_g gsq   = real_part(gamma * conjugate(gamma));
                if (!limit || !gsq)
                    return false;
                if (algebraic::compare(gsq, limit) <= 0)
                    continue;
                rotations = true;

                // For a complex matrix, rotate column q by the phase of
                // the Hermitian product to get back to a real rotation
                algebraic_g phase;
                if (gamma->is_complex())
                {
                    phase = abs::run(gamma);
                    algebraic_g tmp = conjugate(gamma) / phase;
                    gamma = phase;
                    phase = tmp;
                }
                algebraic_g zeta = (beta - alpha) / (two * gamma);
                algebraic_g c, s;
                if (!zeta || !jacobi_rotation(zeta, c, s))
                    return false;
                algebraic_g ms = +integer::make(0);
                algebraic_g cq = c;
                ms = ms - s;
                if (phase)
                {
                    ms = ms * phase;
                    cq = cq * phase;
                }
                if (!combine(g, p, q, c, ms, s, cq, false, 0, g.rows) ||
                    !combine(v, p, q, c, ms, s, cq, false, 0, v.rows))
                    return false;
            }
        }
        if (!rotations)
            break;
    }
    return true;
}


struct completion_context
// ----------------------------------------------------------------------------
//   Context for completing a set of orthonormal columns using QR
// ----------------------------------------------------------------------------
{
    stack_matrix q;
    stack_matrix r;
    stack_matrix p;
};


static object_p completion_item(size_t, size_t, size_t r, size_t c, void *data)
// ----------------------------------------------------------------------------
//   Return an item of Q, with the sign of the diagonal of R
// ----------------------------------------------------------------------------
//   Since U1·P = Q·R, where R is diagonal with values 1 or -1 for the
//   columns of U1 that are not null, we need to undo the column pivoting
{
    completion_context *ctx = (completion_context *) data;
    size_t              n   = ctx->r.cols;
    if (c < n)
    {
        for (size_t j = 0; j < n; j++)
        {
            algebraic_g pcj = ctx->p.get(c, j);
            if (pcj && !pcj->is_zero(false))
            {
                c = j;
                break;
            }
        }
    }
    algebraic_g x = ctx->q.get(r, c);
    if (x && c < n)
    {
        algebraic_g d = ctx->r.get(c, c);
        if (d && d->is_complex() && !d->is_zero(false))
        {
            x = x * d;
        }
        else if (d && d->is_negative(false))
        {
            d = +integer::make(0);
            x = d - x;
        }
    }
    return +x;
}


static array_p complete_orthonormal(array_r u1)
// ----------------------------------------------------------------------------
//   Complete the m×n matrix u1 into an m×m orthogonal matrix
// ----------------------------------------------------------------------------
{
    qr_result qr = array::qr_factorization(u1, false);
    if (!qr.Q || !qr.R || !qr.P)
        return nullptr;
    size_t  depth = rt.depth();
    size_t  m     = 0, n = 0, mq = 0;
    array_g result;
    if (qr.Q->is_matrix(&m, &mq, true) &&
        qr.R->is_matrix(&m, &n, true)  &&
        qr.P->is_matrix(&n, &n, true))
    {
        completion_context ctx =
        {
            { m, m, m * m + m * n + n * n },
            { m, n, m * n + n * n },
            { n, n, n * n }
        };
        result = array::build(m, m, completion_item, &ctx);
    }
    rt.drop(rt.depth() - depth);
    return result;
}


svd_result array::svd(array_r a, bool vectors)
// ----------------------------------------------------------------------------
//   Singular value decomposition of a real matrix
// ----------------------------------------------------------------------------
//   Returns U, V and S such that A = U·diag(S)·V, like on the HP50G.
//   Note that V is what is often noted Vᵀ in the litterature.
//   U is m×m, V is n×n, S has min(m,n) elements in decreasing order.
{
    svd_result result;
    size_t     m       = 0;
    size_t     n       = 0;
    size_t     depth   = rt.depth();
    size_t     rows    = 0, cols = 0;
    bool       wide    = a->is_matrix(&rows, &cols, false) && rows < cols;
    array_g    src     = wide ? a->transpose() : +a;
    array_g    u1, vt, sv;
    bool       complete = false;

    if (src && load_real_matrix(src, m, n) &&
        push_integers(n * n, n + 1) && push_integers(n))
    {
        stack_matrix s = { 1, n, n };
        stack_matrix v = { n, n, n + n * n };
        stack_matrix g = { m, n, n + n * n + m * n };
        algebraic_g  tol = matrix_tolerance(g);
        bool         ok  = tol && one_sided_jacobi(g, v);

        // Compute singular values
        for (size_t j = 0; ok && j < n; j++)
        {
            stack_line  gj    = { g, false, j, 0 };
            algebraic_g sigma = real_part(line_dot(gj, gj, g.rows, true));
            sigma = sqrt::run(sigma);
            ok = s.set(0, j, sigma);
        }

        // Sort them in decreasing order
        for (size_t i = 0; ok && i + 1 < n; i++)
        {
            size_t      best = i;
            algebraic_g top  = s.get(0, i);
            for (size_t j = i + 1; j < n; j++)
            {
                algebraic_g x = s.get(0, j);
                if (algebraic::compare(top, x) < 0)
                {
                    best = j;
                    top  = x;
                }
            }
            if (best != i)
                ok = swap_columns(s, i, best) &&
                     swap_columns(g, i, best) &&
                     swap_columns(v, i, best);
        }

        // Normalize the columns of U, zero negligible singular values
        complete = m > n;
        for (size_t j = 0; ok && j < n; j++)
        {
            algebraic_g sigma = s.get(0, j);
            if (!smaller_magnitude(tol, sigma))
            {
                complete = true;
                sigma = +decimal::make(0);
                ok = s.set(0, j, sigma);
                for (size_t i = 0; ok && i < m; i++)
                    ok = g.set(i, j, sigma);
            }
            else if (vectors)
            {
                for (size_t i = 0; ok && i < m; i++)
                {
                    cleaner     purge;
                    algebraic_g x = g.get(i, j);
                    x = x / sigma;
                    x = purge(x);
                    ok = g.set(i, j, x);
                }
            }
        }

        if (ok)
        {
            sv = build(n, 0, stack_matrix_item_vector, &s);
            if (vectors)
            {
                u1 = build(m, n, stack_matrix_item, &g);
                vt = build(n, n, transposed_item, &v);
                if (vt)
                    vt = array_p(conj::evaluate(+vt));
            }
        }
    }
    rt.drop(rt.depth() - depth);

    if (sv && !vectors)
    {
        result.S = sv;
    }
    else if (sv && u1 && vt)
    {
        if (complete)
            u1 = complete_orthonormal(u1);
        if (wide && u1)
        {
            array_g tmp = u1->transpose();
            u1 = vt->transpose();
            vt = tmp;
        }
        if (u1 && vt)
        {
            result.U = u1;
            result.V = vt;
            result.S = sv;
        }
    }
    return result;
}


COMMAND_BODY(SVD)
// ----------------------------------------------------------------------------
//   Singular value decomposition (HP50G: A → U V S with A = U·diag(S)·V)
// ----------------------------------------------------------------------------
{
    array_g m = array_argument();
    if (!m)
        return ERROR;
    svd_result r = array::svd(m, true);
    if (r.U && r.V && r.S &&
        rt.top(+r.U) && rt.push(+r.V) && rt.push(+r.S))
        return OK;
    return ERROR;
}


COMMAND_BODY(SVL)
// ----------------------------------------------------------------------------
//   Singular values of a matrix
// ----------------------------------------------------------------------------
{
    array_g m = array_argument();
    if (!m)
        return ERROR;
    svd_result r = array::svd(m, false);
    if (r.S && rt.top(+r.S))
        return OK;
    return ERROR;
}


#if CONFIG_MATRIX_ANALYSIS
COMMAND_BODY(SNRM)
// ----------------------------------------------------------------------------
//   Spectral norm, the largest singular value (HP50G: SNRM)
// ----------------------------------------------------------------------------
//   For a vector, this is the Euclidean norm
{
    array_g m = array_argument();
    if (!m)
        return ERROR;
    algebraic_g result;
    if (m->is_vector())
    {
        result = m->norm();
    }
    else
    {
        svd_result r = array::svd(m, false);
        if (r.S)
            for (object_p item : *r.S)
                if (!result)
                    result = item->as_algebraic();
    }
    if (result && rt.top(+result))
        return OK;
    return ERROR;
}


COMMAND_BODY(RANK)
// ----------------------------------------------------------------------------
//   Rank of a matrix, the number of non-zero singular values (HP50G: RANK)
// ----------------------------------------------------------------------------
{
    array_g m = array_argument();
    if (!m)
        return ERROR;
    svd_result r = array::svd(m, false);
    if (!r.S)
        return ERROR;
    uint rank = 0;
    for (object_p item : *r.S)
        if (!item->is_zero(false))
            rank++;
    if (rt.top(integer::make(rank)))
        return OK;
    return ERROR;
}
#endif // CONFIG_MATRIX_ANALYSIS


#if CONFIG_MATRIX_ANALYSIS || CONFIG_MATRIX_OPERATIONS ||                      \
    CONFIG_MATRIX_ISOMETRIES
static algebraic_p matrix_trace(array_r m)
// ----------------------------------------------------------------------------
//   Trace of a square matrix, the sum of its diagonal
// ----------------------------------------------------------------------------
{
    size_t      rows  = 0;
    size_t      cols  = 0;
    size_t      depth = rt.depth();
    algebraic_g sum;
    if (!m->is_matrix(&rows, &cols, true))
    {
        rt.type_error();
    }
    else if (rows != cols)
    {
        rt.dimension_error();
    }
    else
    {
        stack_matrix w = { rows, cols, rows * cols };
        sum = w.get(0, 0);
        for (size_t i = 1; sum && i < rows; i++)
        {
            algebraic_g x = w.get(i, i);
            sum = sum + x;
        }
    }
    rt.drop(rt.depth() - depth);
    return sum;
}
#endif // CONFIG_MATRIX_ANALYSIS || OPERATIONS || ISOMETRIES


#if CONFIG_MATRIX_ANALYSIS
COMMAND_BODY(TRACE)
// ----------------------------------------------------------------------------
//   Trace of a square matrix, the sum of its diagonal (HP50G: TRACE)
// ----------------------------------------------------------------------------
{
    array_g m = array_argument();
    if (!m)
        return ERROR;
    algebraic_g sum = matrix_trace(m);
    if (sum && rt.top(+sum))
        return OK;
    return ERROR;
}
#endif // CONFIG_MATRIX_ANALYSIS


static object_p pseudo_inverse_item(size_t, size_t,
                                    size_t r, size_t c, void *data)
// ----------------------------------------------------------------------------
//   Return an item of the pseudo-inverse of a diagonal matrix
// ----------------------------------------------------------------------------
{
    if (r == c)
    {
        array_g *values = (array_g *) data;
        size_t   index  = 0;
        for (object_p item : **values)
        {
            if (index++ == r)
            {
                algebraic_g x = item->as_algebraic();
                if (x && !x->is_zero(false))
                {
                    algebraic_g one = +integer::make(1);
                    x = one / x;
                    return +x;
                }
                break;
            }
        }
    }
    return integer::make(0);
}


COMMAND_BODY(LSQ)
// ----------------------------------------------------------------------------
//   Minimum norm least squares solution of A·X = B (HP50G: B A → X)
// ----------------------------------------------------------------------------
//   We use the singular value decomposition A = U·diag(S)·V to compute the
//   pseudo-inverse, so that X = Vᵀ·diag(S)⁺·Uᵀ·B
{
    object_p bo = rt.stack(1);
    object_p ao = rt.top();
    if (!ao || !bo)
        return ERROR;
    array_g a = ao->as<array>();
    array_g b = bo->as<array>();
    if (!a || !b)
    {
        rt.type_error();
        return ERROR;
    }
    size_t m = 0, n = 0, bm = 0, bn = 0;
    if (!a->is_matrix(&m, &n, false) ||
        !b->is_matrix_or_vector(&bm, &bn, false) || bm != m)
    {
        rt.dimension_error();
        return ERROR;
    }

    svd_result r = array::svd(a, true);
    if (!r.U || !r.V || !r.S)
        return ERROR;
    array_g     ut = conjugate_transpose(r.U);
    array_g     vt = conjugate_transpose(r.V);
    array_g     sp = array::build(n, m, pseudo_inverse_item, &r.S);
    algebraic_g x  = +b;
    algebraic_g f  = +ut;
    x = f * x;
    f = +sp;
    x = f * x;
    f = +vt;
    x = f * x;
    if (ut && vt && sp && x && rt.drop() && rt.top(+x))
        return OK;
    return ERROR;
}


#if CONFIG_MATRIX_ANALYSIS
COMMAND_BODY(RSD)
// ----------------------------------------------------------------------------
//   Residual B - A·Z of a linear system (HP50G: B A Z → B-A·Z)
// ----------------------------------------------------------------------------
{
    object_p bo = rt.stack(2);
    object_p ao = rt.stack(1);
    object_p zo = rt.top();
    if (!ao || !bo || !zo)
        return ERROR;
    array_g ba = bo->as<array>();
    array_g aa = ao->as<array>();
    array_g za = zo->as<array>();
    if (!aa || !ba || !za)
    {
        rt.type_error();
        return ERROR;
    }
    algebraic_g b = +ba;
    algebraic_g a = +aa;
    algebraic_g z = +za;
    b = b - a * z;
    if (b && rt.drop(2) && rt.top(+b))
        return OK;
    return ERROR;
}
#endif // CONFIG_MATRIX_ANALYSIS



#if CONFIG_MATRIX_OPERATIONS
// ============================================================================
//
//   Special matrices, element-wise and row operations, redimension
//
// ============================================================================

static object_p hilbert_item(size_t, size_t, size_t r, size_t c, void *)
// ----------------------------------------------------------------------------
//   Coefficient of the Hilbert matrix, 1/(i+j-1) with indices starting at 1
// ----------------------------------------------------------------------------
{
    return fraction::make(1, r + c + 1);
}


COMMAND_BODY(HILBERT)
// ----------------------------------------------------------------------------
//   Build the Hilbert matrix of the given order
// ----------------------------------------------------------------------------
{
    if (object_p arg = rt.top())
    {
        size_t n = arg->as_uint32(0, true);
        if (!rt.error())
        {
            if (!n)
                rt.domain_error();
            else if (array_p h = array::build(n, n, hilbert_item))
                if (rt.top(h))
                    return OK;
        }
    }
    return ERROR;
}


struct row_operation
// ----------------------------------------------------------------------------
//   Data for commands building an array from one or two arrays on the stack
// ----------------------------------------------------------------------------
{
    stack_matrix a;             // First array
    stack_matrix b;             // Second array for element-wise operations
    size_t       source;        // Row being added in RCIJ, ~0 for RCI
    size_t       target;        // Row being modified
    algebraic_g  factor;        // Multiplication factor
};


static list_p list_as(list_r src, object::id ty);


static object_p vandermonde_item(size_t, size_t, size_t r, size_t c, void *data)
// ----------------------------------------------------------------------------
//   Coefficient of the Vandermonde matrix, x[i]^(j-1)
// ----------------------------------------------------------------------------
{
    stack_matrix *w = (stack_matrix *) data;
    if (!c)
        return integer::make(1);
    algebraic_g x = w->get(0, r);
    x = pow(x, ularge(c));
    return x;
}


COMMAND_BODY(VANDERMONDE)
// ----------------------------------------------------------------------------
//   Build the Vandermonde matrix from a vector or list of values
// ----------------------------------------------------------------------------
{
    object_p arg = rt.top();
    if (!arg)
        return ERROR;
    size_t  depth = rt.depth();
    size_t  n     = 0;
    array_g result;
    list_g  values = arg->as_array_or_list();
    if (values && values->type() == ID_list)
        values = list_as(values, ID_array);
    if (values && array_p(+values)->is_vector(&n, true) && n)
    {
        stack_matrix w = { 1, n, n };
        result = array::build(n, n, vandermonde_item, &w);
    }
    else if (!rt.error())
    {
        rt.type_error();
    }
    rt.drop(rt.depth() - depth);
    if (result && rt.top(+result))
        return OK;
    return ERROR;
}


static object_p hadamard_item(size_t, size_t, size_t r, size_t c, void *data)
// ----------------------------------------------------------------------------
//   Product of the coefficients of two arrays
// ----------------------------------------------------------------------------
{
    row_operation *op = (row_operation *) data;
    algebraic_g    x  = op->a.get(r, c);
    algebraic_g    y  = op->b.get(r, c);
    x = x * y;
    return x;
}


COMMAND_BODY(HADAMARD)
// ----------------------------------------------------------------------------
//   Element by element product of two arrays with the same dimensions
// ----------------------------------------------------------------------------
{
    array_g b = array_argument();
    if (!b)
        return ERROR;
    array_g a = rt.stack(1)->as<array>();
    if (!a)
    {
        rt.type_error();
        return ERROR;
    }

    size_t  depth = rt.depth();
    size_t  ar = 0, ac = 0, br = 0, bc = 0;
    array_g result;
    if (a->is_matrix_or_vector(&ar, &ac, true) &&
        b->is_matrix_or_vector(&br, &bc, true))
    {
        if (ar != br || ac != bc)
        {
            rt.dimension_error();
        }
        else
        {
            // Vectors are accessed as a single column
            size_t        cols  = ac ? ac : 1;
            size_t        count = ar * cols;
            row_operation op    =
            {
                { ar, cols, 2 * count }, { ar, cols, count }, 0, 0, nullptr
            };
            result = array::build(ar, ac, hadamard_item, &op);
        }
    }
    else if (!rt.error())
    {
        rt.type_error();
    }
    rt.drop(rt.depth() - depth);
    if (result && rt.drop() && rt.top(+result))
        return OK;
    return ERROR;
}


static object_p row_operation_item(size_t, size_t,
                                   size_t r, size_t c, void *data)
// ----------------------------------------------------------------------------
//   Coefficients for RCI (multiply a row) and RCIJ (add a multiple of a row)
// ----------------------------------------------------------------------------
{
    row_operation *op = (row_operation *) data;
    algebraic_g    x  = op->a.get(r, c);
    if (r == op->target)
    {
        if (~op->source)
        {
            algebraic_g y = op->a.get(op->source, c);
            x = x + op->factor * y;
        }
        else
        {
            x = x * op->factor;
        }
    }
    return x;
}


static object::result row_operation_command(bool add)
// ----------------------------------------------------------------------------
//   Shared code for RCI and RCIJ
// ----------------------------------------------------------------------------
//   RCI:  Matrix Factor Row            → Matrix
//   RCIJ: Matrix Factor Source Target  → Matrix
{
    uint     args   = add ? 4 : 3;
    object_p tgtobj = rt.stack(0);
    object_p srcobj = rt.stack(args - 3);
    object_p facobj = rt.stack(args - 2);
    object_p mobj   = rt.stack(args - 1);
    if (!tgtobj || !srcobj || !facobj || !mobj)
        return object::ERROR;

    array_g     m      = mobj->as<array>();
    algebraic_g factor = facobj->as_algebraic();
    size_t      target = tgtobj->as_uint32(0, true);
    size_t      source = srcobj->as_uint32(0, true);
    if (rt.error())
        return object::ERROR;
    if (!m || !factor)
    {
        rt.type_error();
        return object::ERROR;
    }

    size_t  depth = rt.depth();
    size_t  rows = 0, cols = 0;
    array_g result;
    if (m->is_matrix_or_vector(&rows, &cols, true))
    {
        // Like on the HP50G, the components of a vector are its rows
        size_t width = cols ? cols : 1;
        if (!target || target > rows || !source || source > rows)
        {
            rt.value_error();
        }
        else
        {
            row_operation op =
            {
                { rows, width, rows * width }, { 0, 0, 0 },
                add ? source - 1 : ~size_t(0), target - 1, factor
            };
            result = array::build(rows, cols, row_operation_item, &op);
        }
    }
    else if (!rt.error())
    {
        rt.type_error();
    }
    rt.drop(rt.depth() - depth);
    if (result && rt.drop(args - 1) && rt.top(+result))
        return object::OK;
    return object::ERROR;
}


COMMAND_BODY(RCI)
// ----------------------------------------------------------------------------
//   Multiply a row of a matrix by a constant
// ----------------------------------------------------------------------------
{
    return row_operation_command(false);
}


COMMAND_BODY(RCIJ)
// ----------------------------------------------------------------------------
//   Multiply a row of a matrix by a constant and add it to another row
// ----------------------------------------------------------------------------
{
    return row_operation_command(true);
}


static object_p redimension_item(size_t, size_t columns,
                                 size_t r, size_t c, void *data)
// ----------------------------------------------------------------------------
//   Take coefficients in row order, adding zeroes if there are not enough
// ----------------------------------------------------------------------------
{
    stack_matrix *w     = (stack_matrix *) data;
    size_t        index = columns ? r * columns + c : r;
    if (index < w->cols)
        return w->get(0, index);
    return integer::make(0);
}


COMMAND_BODY(RDM)
// ----------------------------------------------------------------------------
//   Change the dimensions of an array
// ----------------------------------------------------------------------------
{
    object_g dims = rt.stack(0);
    object_p aobj = rt.stack(1);
    if (!dims || !aobj)
        return ERROR;
    array_g a = aobj->as<array>();
    if (!a)
    {
        rt.type_error();
        return ERROR;
    }

    // Like on the HP50G, the dimensions must be given as a list
    size_t rows = 0, cols = 0;
    if (!dims->is_array_or_list())
    {
        rt.type_error();
        return ERROR;
    }
    if (!array::size_from_object(&rows, &cols, dims))
        return ERROR;
    if (!rows)
    {
        rt.dimension_error();
        return ERROR;
    }

    size_t  depth = rt.depth();
    size_t  ar = 0, ac = 0;
    array_g result;
    if (a->is_matrix_or_vector(&ar, &ac, true))
    {
        size_t       count = ac ? ar * ac : ar;
        stack_matrix w     = { 1, count, count };
        result = array::build(rows, cols, redimension_item, &w);
    }
    else if (!rt.error())
    {
        rt.type_error();
    }
    rt.drop(rt.depth() - depth);
    if (result && rt.drop() && rt.top(+result))
        return OK;
    return ERROR;
}


static list_p list_as(list_r src, object::id ty)
// ----------------------------------------------------------------------------
//   Convert a list or array to the given type, including items inside it
// ----------------------------------------------------------------------------
{
    scribble scr;
    for (object_p obj : *src)
    {
        object_g item = obj;
        if (item->is_array_or_list())
        {
            size_t  size  = 0;
            gcbytes bytes = byte_p(list_p(+item)->objects(&size));
            item = list::make(ty, bytes, size);
        }
        if (!item || !scr.append(item))
            return nullptr;
    }
    return list::make(ty, scr.scratch(), scr.growth());
}


COMMAND_BODY(AXL)
// ----------------------------------------------------------------------------
//   Convert an array to a list of lists, or a list to an array
// ----------------------------------------------------------------------------
{
    object_p arg = rt.top();
    if (!arg)
        return ERROR;
    id ty = arg->type();
    if (ty == ID_array || ty == ID_list)
    {
        list_g src    = list_p(arg);
        list_g result = list_as(src, ty == ID_array ? ID_list : ID_array);
        if (result && ty == ID_list &&
            !array_p(+result)->is_matrix_or_vector(nullptr, nullptr, false))
        {
            rt.dimension_error();
            return ERROR;
        }
        if (result && rt.top(+result))
            return OK;
    }
    else
    {
        rt.type_error();
    }
    return ERROR;
}


static algebraic_p monomial(algebraic_r x, size_t exponent)
// ----------------------------------------------------------------------------
//   Build a power of the variable for a polynomial expression
// ----------------------------------------------------------------------------
{
    if (exponent == 1)
        return x;
    algebraic_g e = integer::make(exponent);
    return pow(x, e);
}


static void add_term(algebraic_g &poly,
                     algebraic_r c, algebraic_r x, size_t exponent)
// ----------------------------------------------------------------------------
//   Add c·xⁿ to a polynomial expression, subtracting for negative values
// ----------------------------------------------------------------------------
{
    if (c && !c->is_zero(false))
    {
        bool        neg  = c->is_real() && c->is_negative(false);
        algebraic_g term = neg ? -c : c;
        if (exponent)
        {
            if (term->is_one(false))
                term = monomial(x, exponent);
            else
                term = term * monomial(x, exponent);
        }
        if (poly)
            poly = neg ? poly - term : poly + term;
        else
            poly = neg ? -term : term;
    }
}


static object_p fill_item(size_t, size_t, size_t, size_t, void *data)
// ----------------------------------------------------------------------------
//   Fill an array with the same value
// ----------------------------------------------------------------------------
{
    algebraic_g *value = (algebraic_g *) data;
    return +*value;
}


COMMAND_BODY(MAD)
// ----------------------------------------------------------------------------
//   Determinant, inverse, adjoint coefficients and characteristic polynomial
// ----------------------------------------------------------------------------
//   This uses the Faddeev-LeVerrier algorithm, which only needs a division by
//   an integer at each step, and is therefore exact for exact matrices:
//     M[1] = I
//     c[k] = -trace(A·M[k]) / k
//     M[k+1] = A·M[k] + c[k]·I
//   The characteristic polynomial is xⁿ + c[1]·xⁿ⁻¹ + ... + c[n],
//   the determinant is (-1)ⁿ·c[n] and the inverse is -M[n] / c[n].
//   The matrices M[k] are the coefficients of the adjoint of x·I - A.
//   Like on the HP50G, a singular matrix is not an error: the determinant is
//   zero and the inverse is filled with infinities.
{
    array_g a = array_argument();
    if (!a)
        return ERROR;
    size_t n = 0, cols = 0;
    if (!a->is_matrix(&n, &cols, false))
    {
        rt.type_error();
        return ERROR;
    }
    if (n != cols)
    {
        rt.dimension_error();
        return ERROR;
    }

    algebraic_g A    = +a;
    algebraic_g I    = +array::identity(n);
    algebraic_g M    = I;
    algebraic_g x    = +polynomial::main_variable();
    algebraic_g poly = monomial(x, n);
    algebraic_g c, det, inv;
    list_g      mats = list::make(ID_list, nullptr, 0);
    for (size_t k = 1; k <= n && M && mats && poly; k++)
    {
        mats = mats->append(+M);
        algebraic_g AM = A * M;
        if (!AM)
            return ERROR;
        array_g     am = AM->as<array>();
        algebraic_g kk = integer::make(k);
        c = matrix_trace(am);
        c = -c / kk;
        if (!c)
            return ERROR;

        add_term(poly, c, x, n - k);

        if (k < n)
        {
            M = AM + I * c;
        }
        else
        {
            det = (n & 1) ? -c : c;
            if (c->is_zero(false))
            {
                algebraic_g inf = rt.infinity(false);
                inv = +array::build(n, n, fill_item, &inf);
            }
            else
            {
                inv = M / -c;
            }
        }
        if (program::interrupted())
            return ERROR;
    }
    if (det && inv && mats && poly &&
        rt.top(+det) && rt.push(+inv) && rt.push(+mats) && rt.push(+poly))
        return OK;
    return ERROR;
}


#endif // CONFIG_MATRIX_OPERATIONS


#if CONFIG_MATRIX_OPERATIONS || CONFIG_MATRIX_ISOMETRIES
// ============================================================================
//
//   Vector subspaces: KER, IMAGE, BASIS, IBASIS
//
// ============================================================================

struct subspace_data
// ----------------------------------------------------------------------------
//   Data to extract vectors from a row-reduced matrix on the stack
// ----------------------------------------------------------------------------
{
    stack_matrix w;             // Row-reduced matrix
    size_t       index;         // Row for the image, free column for kernel
    bool         kernel;        // Building a vector of the kernel
};


static size_t pivot_column(const stack_matrix &w, size_t row)
// ----------------------------------------------------------------------------
//   Return the column of the first non-zero value in a row, or the width
// ----------------------------------------------------------------------------
{
    size_t col = 0;
    while (col < w.cols)
    {
        algebraic_g x = w.get(row, col);
        if (!x || !x->is_zero(false))
            break;
        col++;
    }
    return col;
}


static size_t pivot_row(const stack_matrix &w, size_t col)
// ----------------------------------------------------------------------------
//   Return the row having its pivot in the given column, or the height
// ----------------------------------------------------------------------------
{
    size_t row = 0;
    while (row < w.rows && pivot_column(w, row) != col)
        row++;
    return row;
}


static object_p subspace_item(size_t, size_t, size_t c, size_t, void *data)
// ----------------------------------------------------------------------------
//   Coefficient of a vector of the image or of the kernel
// ----------------------------------------------------------------------------
//   For the image, this is a non-zero row of the reduced matrix.
//   For the kernel, with a free column f, the vector has -1 at position f,
//   and for each pivot column, the value of column f in the pivot row.
{
    subspace_data *d = (subspace_data *) data;
    if (!d->kernel)
        return d->w.get(d->index, c);
    if (c == d->index)
        return integer::make(-1);
    size_t row = pivot_row(d->w, c);
    if (row < d->w.rows)
        return d->w.get(row, d->index);
    return integer::make(0);
}


static list_p subspace(array_r m, bool kernel)
// ----------------------------------------------------------------------------
//   Return a basis for the row space or for the kernel of a matrix
// ----------------------------------------------------------------------------
{
    echelon_options opt;
    array_g         reduced = array::row_echelon(m, opt).matrix;
    if (!reduced)
        return nullptr;

    size_t   depth = rt.depth();
    size_t   rows = 0, cols = 0;
    list_g   result;
    scribble scr;
    if (reduced->is_matrix(&rows, &cols, true))
    {
        subspace_data d     = { { rows, cols, rows * cols }, 0, kernel };
        size_t        count = kernel ? cols : rows;
        bool          ok    = true;

        // With symbolic values, the reduction may leave expressions that are
        // zero but not simplified in pivot columns. Clear pivot columns.
        algebraic_g   zero  = integer::make(0);
        for (size_t r = 0; ok && r < rows; r++)
        {
            size_t c = pivot_column(d.w, r);
            if (c < cols)
                for (size_t i = 0; ok && i < rows; i++)
                    if (i != r)
                        ok = d.w.set(i, c, zero);
        }
        for (size_t i = 0; ok && i < count; i++)
        {
            bool skip = kernel ? pivot_row(d.w, i) < rows
                               : pivot_column(d.w, i) >= cols;
            if (!skip)
            {
                d.index = i;
                array_g v = array::build(cols, 0, subspace_item, &d);
                ok = v && scr.append(+v);
            }
        }
        if (ok)
            result = list::make(object::ID_list, scr.scratch(), scr.growth());
    }
    rt.drop(rt.depth() - depth);
    return result;
}


#endif // CONFIG_MATRIX_OPERATIONS || CONFIG_MATRIX_ISOMETRIES


#if CONFIG_MATRIX_OPERATIONS
static array_p vectors_argument(uint level)
// ----------------------------------------------------------------------------
//   Return a matrix from a matrix or list of vectors on the stack
// ----------------------------------------------------------------------------
{
    if (object_p obj = rt.stack(level))
    {
        list_g vectors = obj->as_array_or_list();
        if (vectors && vectors->type() == object::ID_list)
            vectors = list_as(vectors, object::ID_array);
        if (vectors && array_p(+vectors)->is_matrix(nullptr, nullptr, false))
            return array_p(+vectors);
        if (!rt.error())
            rt.type_error();
    }
    return nullptr;
}


static object::result subspace_command(bool kernel, bool transpose)
// ----------------------------------------------------------------------------
//   Shared code for KER, IMAGE and BASIS
// ----------------------------------------------------------------------------
{
    array_g m = vectors_argument(0);
    if (m && transpose)
        m = m->transpose();
    if (m)
        if (list_p result = subspace(m, kernel))
            if (rt.top(result))
                return object::OK;
    return object::ERROR;
}


COMMAND_BODY(KER)
// ----------------------------------------------------------------------------
//   Basis of the kernel of a matrix
// ----------------------------------------------------------------------------
{
    return subspace_command(true, false);
}


COMMAND_BODY(IMAGE)
// ----------------------------------------------------------------------------
//   Basis of the image of a matrix, i.e. of the space spanned by its columns
// ----------------------------------------------------------------------------
{
    return subspace_command(false, true);
}


COMMAND_BODY(BASIS)
// ----------------------------------------------------------------------------
//   Basis of the space spanned by a list of vectors
// ----------------------------------------------------------------------------
{
    return subspace_command(false, false);
}


COMMAND_BODY(IBASIS)
// ----------------------------------------------------------------------------
//   Basis of the intersection of two spaces given by lists of vectors
// ----------------------------------------------------------------------------
//   A vector is in both spaces if it can be written as Aᵀ·a and as Bᵀ·b,
//   so that (a, -b) is in the kernel of the matrix with columns from A and B
{
    array_g b = vectors_argument(0);
    array_g a = vectors_argument(1);
    if (!a || !b)
        return ERROR;
    size_t ar = 0, ac = 0, br = 0, bc = 0;
    a->is_matrix(&ar, &ac, false);
    b->is_matrix(&br, &bc, false);
    if (ac != bc)
    {
        rt.dimension_error();
        return ERROR;
    }

    // Build the matrix with the vectors of both spaces as columns
    list_g both = +a;
    for (object_p row : *b)
        if (both)
            both = both->append(row);
    if (!both)
        return ERROR;
    array_g m = array_p(+both)->transpose();
    if (!m)
        return ERROR;

    // Compute its kernel, and keep the coefficients for the first space
    list_g kernel = subspace(m, true);
    if (!kernel)
        return ERROR;
    list_g  result = kernel;
    array_g coeffs = array_p(list_as(kernel, ID_array));
    size_t  depth  = rt.depth();
    size_t  kr = 0, kc = 0;
    if (coeffs && kernel->items() && coeffs->is_matrix(&kr, &kc, true))
    {
        stack_matrix w = { kr, kc, kr * kc };
        coeffs = array::build(kr, ar, stack_matrix_item, &w);
        rt.drop(rt.depth() - depth);
        if (!coeffs)
            return ERROR;
        algebraic_g vectors = +coeffs;
        algebraic_g space   = +a;
        vectors = vectors * space;
        if (!vectors)
            return ERROR;
        array_g v = vectors->as<array>();
        result = subspace(v, false);
    }
    rt.drop(rt.depth() - depth);

    // Like on the HP50G, return nothing if the intersection is null
    if (result && !result->items())
        return rt.drop(2) ? OK : ERROR;
    if (result && rt.drop() && rt.top(+result))
        return OK;
    return ERROR;
}


COMMAND_BODY(PMINI)
// ----------------------------------------------------------------------------
//   Minimal polynomial of a square matrix
// ----------------------------------------------------------------------------
//   The minimal polynomial is the polynomial P of lowest degree such that
//   P(A)=0. We write the successive powers of A as the columns of a matrix
//   with n² rows. The first column that is a linear combination of the
//   previous ones gives the polynomial, and that combination is the first
//   vector in the kernel of that matrix.
{
    array_g a = array_argument();
    if (!a)
        return ERROR;
    size_t n = 0, cols = 0;
    if (!a->is_matrix(&n, &cols, false))
    {
        rt.type_error();
        return ERROR;
    }
    if (n != cols)
    {
        rt.dimension_error();
        return ERROR;
    }

    // Push the coefficients of all the powers of the matrix on the stack
    size_t      depth = rt.depth();
    algebraic_g A     = +a;
    algebraic_g P     = +array::identity(n);
    algebraic_g poly;
    size_t      size  = n * n;
    bool        ok    = true;
    for (size_t k = 0; ok && k <= n; k++)
    {
        array_g p = P ? P->as<array>() : nullptr;
        ok = p && p->is_matrix(nullptr, nullptr, true);
        if (ok && k < n)
            P = P * A;
        ok = ok && !program::interrupted();
    }

    if (ok)
    {
        stack_matrix w      = { n + 1, size, (n + 1) * size };
        array_g      powers = array::build(size, n + 1, transposed_item, &w);
        rt.drop(rt.depth() - depth);
        list_g       kernel = powers ? subspace(powers, true) : nullptr;
        array_g      first  = kernel ? kernel->at(0)->as<array>() : nullptr;
        size_t       count  = 0;
        if (first && first->is_vector(&count, true))
        {
            algebraic_g  x = +polynomial::main_variable();
            stack_matrix v = { 1, count, count };
            for (size_t i = count; i --> 0; )
            {
                algebraic_g c = v.get(0, i);
                c = -c;
                add_term(poly, c, x, i);
            }
        }
    }
    rt.drop(rt.depth() - depth);
    if (poly && rt.top(+poly))
        return OK;
    return ERROR;
}


COMMAND_BODY(SYLVESTER)
// ----------------------------------------------------------------------------
//   Diagonalize the quadratic form of a symmetric matrix, A = Pᵀ·D·P
// ----------------------------------------------------------------------------
//   This applies the same elimination on rows and columns, which keeps the
//   matrix symmetric, while recording in P the inverse of the operations.
//   The variables are taken in the order of the non-zero diagonal values,
//   and each one keeps its row in P. When the diagonal is null, two variables
//   having a product are replaced with their sum and their difference.
{
    array_g a = array_argument();
    if (!a)
        return ERROR;
    size_t  depth = rt.depth();
    size_t  n = 0, cols = 0;
    array_g d, p;
    if (!a->is_matrix(&n, &cols, true))
    {
        rt.type_error();
    }
    else if (n != cols)
    {
        rt.dimension_error();
    }
    else if (push_integers(n * n, n + 1))
    {
        stack_matrix w  = { n, n, 2 * n * n };
        stack_matrix pm = { n, n, n * n };
        bool         ok = is_hermitian(w);
        bool         done[n];
        algebraic_g  zero = integer::make(0);
        algebraic_g  one  = integer::make(1);
        algebraic_g  two  = integer::make(2);
        for (size_t k = 0; k < n; k++)
            done[k] = false;
        for (size_t left = n; ok && left > 0; left--)
        {
            // Like the HP50G, select the first variable that has a square
            size_t p = 0;
            while (p < n && (done[p] || w.get(p, p)->is_zero(false)))
                p++;
            if (p >= n)
            {
                // No square left: look for a product x[i]·x[j], starting
                // from the end, and replace x[i] with u-v and x[j] with u+v
                size_t j = n;
                for (p = n; j >= n && p-- > 0; )
                    if (!done[p])
                        for (j = p + 1; j < n; j++)
                            if (!done[j] && !w.get(p, j)->is_zero(false))
                                break;
                if (j >= n)
                    break;
                for (size_t i = 0; ok && i < n; i++)
                {
                    algebraic_g x = w.get(p, i);
                    algebraic_g y = w.get(j, i);
                    ok = w.set(p, i, x + y) && w.set(j, i, y - x);
                }
                for (size_t i = 0; ok && i < n; i++)
                {
                    algebraic_g x = w.get(i, p);
                    algebraic_g y = w.get(i, j);
                    ok = w.set(i, p, x + y) && w.set(i, j, y - x);
                    x = pm.get(p, i);
                    y = pm.get(j, i);
                    ok = ok && pm.set(p, i, (x + y) / two)
                            && pm.set(j, i, (y - x) / two);
                }
            }
            algebraic_g wpp = w.get(p, p);
            if (ok && (!wpp || wpp->is_zero(false)))
            {
                rt.domain_error();
                ok = false;
            }

            // Complete the square: the row of P for this variable is scaled
            // by the pivot, and D contains the inverse of the pivot, except
            // for the last variable, which is already a square
            done[p] = true;
            if (left == 1 || !ok)
                break;
            if (!wpp->is_one(false))
            {
                for (size_t i = 0; ok && i < n; i++)
                {
                    algebraic_g x = pm.get(p, i);
                    ok = pm.set(p, i, x * wpp);
                }
            }
            for (size_t j = 0; ok && j < n; j++)
            {
                if (done[j])
                    continue;
                algebraic_g wjp = w.get(j, p);
                if (!wjp || wjp->is_zero(false))
                    continue;
                algebraic_g m = wjp / wpp;
                for (size_t i = 0; ok && i < n; i++)
                {
                    if (done[i])
                        continue;
                    algebraic_g x = w.get(j, i);
                    algebraic_g y = w.get(p, i);
                    ok = w.set(j, i, x - m * y);
                }
                algebraic_g mc = conjugate(wjp);
                ok = ok && w.set(j, p, zero);
                for (size_t i = 0; ok && i < n; i++)
                {
                    algebraic_g x = pm.get(p, i);
                    algebraic_g y = pm.get(j, i);
                    ok = pm.set(p, i, x + mc * y);
                }
                ok = ok && !program::interrupted();
            }
            if (ok && !wpp->is_one(false))
                ok = w.set(p, p, one / wpp);
        }
        if (ok)
        {
            d = array::build(n, 0, diagonal_item, &w);
            p = array::build(n, n, stack_matrix_item, &pm);
        }
    }
    rt.drop(rt.depth() - depth);
    if (d && p && rt.top(+d) && rt.push(+p))
        return OK;
    return ERROR;
}


static object_p ldup_item(size_t, size_t, size_t r, size_t c, void *data)
// ----------------------------------------------------------------------------
//   Coefficients of the L and D matrices of the fraction-free factorization
// ----------------------------------------------------------------------------
//   The row operation data is used with source set to ~0 for L.
//   The diagonal D contains p[1], p[1]·p[2], ..., p[n-1]·p[n], where the
//   p[k] are the pivots on the diagonal of the reduced matrix.
{
    row_operation *op = (row_operation *) data;
    if (~op->source ? r != c : c > r)
        return integer::make(0);
    algebraic_g x = op->a.get(r, c);
    if (~op->source && r)
    {
        algebraic_g y = op->a.get(r - 1, r - 1);
        x = x * y;
    }
    return x;
}


COMMAND_BODY(LDUP)
// ----------------------------------------------------------------------------
//   Fraction-free LU factorization, P·A = L·D⁻¹·U
// ----------------------------------------------------------------------------
//   This uses the Bareiss elimination, where the division by the previous
//   pivot is always exact. For a matrix of integers, L, D and U only contain
//   integers. The reduced matrix holds L in its lower triangle and U in its
//   upper triangle, both including the diagonal.
{
    array_g a = array_argument();
    if (!a)
        return ERROR;
    size_t  depth = rt.depth();
    size_t  n = 0, cols = 0;
    array_g L, D, U, P;
    if (!a->is_matrix(&n, &cols, true))
    {
        rt.type_error();
    }
    else if (n != cols)
    {
        rt.dimension_error();
    }
    else
    {
        stack_matrix w = { n, n, n * n };
        size_t       perm[n];
        algebraic_g  prev = integer::make(1);
        bool         ok   = true;
        for (size_t k = 0; ok && k < n; k++)
        {
            // Find the first row with a non-zero pivot and exchange rows
            size_t pivot = k;
            while (pivot < n && w.get(pivot, k)->is_zero(false))
                pivot++;
            if (pivot >= n)
            {
                rt.zero_divide_error();
                ok = false;
                break;
            }
            perm[k] = pivot;
            ok = echelon_swap_rows(k, pivot, n, w.base);

            algebraic_g wkk = w.get(k, k);
            for (size_t i = k + 1; ok && i < n; i++)
            {
                algebraic_g wik = w.get(i, k);
                for (size_t j = k + 1; ok && j < n; j++)
                {
                    cleaner     purge;
                    algebraic_g wij = w.get(i, j);
                    algebraic_g wkj = w.get(k, j);
                    wij = (wkk * wij - wik * wkj) / prev;
                    wij = purge(wij);
                    ok = w.set(i, j, wij);
                }
                ok = ok && !program::interrupted();
            }
            prev = wkk;
        }
        if (ok)
        {
            // Convert the successive row exchanges into a permutation
            size_t rows[n];
            for (size_t k = 0; k < n; k++)
                rows[k] = k;
            for (size_t k = 0; k < n; k++)
                std::swap(rows[k], rows[perm[k]]);
            permutation_context pctx = { rows, true };
            row_operation       op   = { w, w, ~size_t(0), 0, nullptr };
            L = array::build(n, n, ldup_item, &op);
            op.source = 0;
            D = array::build(n, n, ldup_item, &op);
            U = array::build(n, n, upper_triangular_item, &w);
            P = array::build(n, n, permutation_item, &pctx);
        }
    }
    rt.drop(rt.depth() - depth);
    if (L && D && U && P &&
        rt.top(+L) && rt.push(+D) && rt.push(+U) && rt.push(+P))
        return OK;
    return ERROR;
}


#endif // CONFIG_MATRIX_OPERATIONS


#if CONFIG_MATRIX_ISOMETRIES
// ============================================================================
//
//   Gram-Schmidt orthonormalization and isometries
//
// ============================================================================

static bool negligible(algebraic_r x)
// ----------------------------------------------------------------------------
//   Check if a value is zero, or small enough to be a rounding error
// ----------------------------------------------------------------------------
{
    if (!x || x->is_zero(false))
        return x;
    algebraic_g eps = +decimal::make(1, 3 - large(Settings.Precision()));
    return is_approximate(x) && smaller_magnitude(x, eps);
}


static algebraic_p inner_product(program_r prog, algebraic_r x, algebraic_r y)
// ----------------------------------------------------------------------------
//   Evaluate the program computing the inner product of two values
// ----------------------------------------------------------------------------
{
    size_t depth = rt.depth();
    if (!x || !y || !rt.push(+x) || !rt.push(+y) ||
        program::run(+prog) != object::OK)
        return nullptr;
    if (rt.depth() != depth + 1)
    {
        rt.invalid_function_error();
        return nullptr;
    }
    object_p result = rt.pop();
    if (!result->is_extended_algebraic())
    {
        rt.type_error();
        return nullptr;
    }
    return algebraic_p(result);
}


COMMAND_BODY(GRAMSCHMIDT)
// ----------------------------------------------------------------------------
//   Orthonormal basis for an inner product given as a program
// ----------------------------------------------------------------------------
//   The basis is a vector of values or a matrix with one vector per row.
//   This uses the modified Gram-Schmidt process, where the projections are
//   computed from the vector being reduced.
{
    object_p pobj = rt.stack(0);
    object_p bobj = rt.stack(1);
    if (!pobj || !bobj)
        return ERROR;
    program_g prog  = pobj->as_program();
    array_g   basis = bobj->as<array>();
    if (!prog || !basis)
    {
        rt.type_error();
        return ERROR;
    }

    size_t  depth  = rt.depth();
    size_t  count  = basis->items();
    array_g result = array_p(list::make(ID_array, nullptr, 0));
    for (size_t i = 0; result && i < count; i++)
    {
        object_p    obj = basis->at(i);
        algebraic_g w   = obj->is_extended_algebraic() ? algebraic_p(obj)
                                                       : nullptr;
        if (!w)
            rt.type_error();
        for (size_t j = 0; w && j < i; j++)
        {
            algebraic_g e = algebraic_p(result->at(j));
            algebraic_g c = inner_product(prog, w, e);
            w = w - e * c;
        }
        algebraic_g norm = inner_product(prog, w, w);
        if (norm && negligible(norm))
            rt.domain_error();
        else
            norm = sqrt::run(norm);
        w = w / norm;
        if (!w || rt.error() || program::interrupted())
            result = nullptr;
        else
            result = result->append(+w);
    }
    if (rt.depth() > depth)
        rt.drop(rt.depth() - depth);
    if (result && rt.drop() && rt.top(+result))
        return OK;
    return ERROR;
}


struct isometry_data
// ----------------------------------------------------------------------------
//   Data to build the matrix of an isometry from its axis and angle
// ----------------------------------------------------------------------------
{
    stack_matrix u;             // The three coordinates of the axis
    algebraic_g  a;             // Factor for the identity, cos θ
    algebraic_g  b;             // Factor for u·uᵀ, (det - cos θ) / ‖u‖²
    algebraic_g  s;             // Factor for the cross-product, sin θ / ‖u‖
};


static object_p isometry_item(size_t, size_t, size_t r, size_t c, void *data)
// ----------------------------------------------------------------------------
//   Coefficient of a·I + b·u·uᵀ + s·[u]×, which covers all isometries
// ----------------------------------------------------------------------------
//   Rotations use the Rodrigues formula, and reflections have a null angle.
//   In two dimensions, we take the first two rows and columns, with an axis
//   along z for rotations and in the plane for reflections.
{
    isometry_data *d  = (isometry_data *) data;
    algebraic_g    ur = d->u.get(r, 0);
    algebraic_g    uc = d->u.get(c, 0);
    algebraic_g    x  = d->b * ur * uc;
    if (r == c)
        return x + d->a;
    algebraic_g uk = d->u.get(3 - r - c, 0);
    uk = uk * d->s;
    return (c + 3 - r) % 3 == 1 ? x - uk : x + uk;
}


COMMAND_BODY(MKISOM)
// ----------------------------------------------------------------------------
//   Build the matrix of an isometry from its elements, the reverse of ISOM
// ----------------------------------------------------------------------------
//     Angle 1              Rotation in the plane
//     [ Normal ] -1        Reflection in the plane or in space
//     { [ Axis ] Angle } 1 Rotation in space, or rotation-reflection for -1
{
    object_p dobj = rt.stack(0);
    object_g eobj = rt.stack(1);
    if (!dobj || !eobj)
        return ERROR;

    algebraic_g det   = dobj->as_algebraic();
    algebraic_g one   = integer::make(1);
    algebraic_g zero  = integer::make(0);
    algebraic_g angle;
    object_g    axis  = eobj;
    size_t      size  = 0;
    size_t      n     = 3;
    size_t      depth = rt.depth();
    bool        direct = det && det->is_one(false);
    array_g     result;
    if (list_p l = eobj->as<list>())
    {
        axis = l->at(0);
        if (object_p aobj = l->at(1))
        {
            angle = aobj->as_extended_algebraic();
        }
        else if (axis && axis->type() != ID_array)
        {
            // A list without an axis is what ISOM returns for the identity
            axis = nullptr;
            angle = zero;
        }
    }
    else if (eobj->type() != ID_array)
    {
        axis = nullptr;
        angle = eobj->as_extended_algebraic();
        n = 2;
    }
    if (!det || (!direct && !(-det)->is_one(false)))
    {
        rt.value_error();
    }
    else if (axis ? (axis->type() != ID_array ||
                     !array_p(+axis)->is_vector(&size, true) ||
                     (angle ? size != 3 : direct || (size != 2 && size != 3)))
                  : (!angle || !direct))
    {
        if (!rt.error())
            rt.type_error();
    }
    else if (axis ? size == 3 || rt.push(+zero)
                  : rt.push(+zero) && rt.push(+zero) && rt.push(+one))
    {
        isometry_data d    = { { 3, 1, 3 }, one, nullptr, zero };
        algebraic_g   len2 = zero;
        for (size_t i = 0; i < 3; i++)
        {
            algebraic_g x = d.u.get(i, 0);
            len2 = len2 + x * x;
        }
        if (angle)
        {
            d.a = cos::run(angle);
            d.s = sin::run(angle);
            d.s = d.s / sqrt::run(len2);
        }
        else if (size == 2)
        {
            n = 2;
        }
        d.b = (det - d.a) / len2;
        if (d.a && d.b && d.s)
            result = array::build(n, n, isometry_item, &d);
    }
    rt.drop(rt.depth() - depth);
    if (result && rt.drop() && rt.top(+result))
        return OK;
    return ERROR;
}


COMMAND_BODY(ISOM)
// ----------------------------------------------------------------------------
//   Elements of an isometry given by a 2×2 or 3×3 matrix
// ----------------------------------------------------------------------------
//   Like on the HP50G, the last result is 1 for a direct isometry and -1 for an
//   indirect isometry. The first result is the angle of a rotation in the
//   plane, a list with the axis and the angle for a rotation in space, or a
//   vector normal to the line or plane of a reflection.
{
    array_g a = array_argument();
    if (!a)
        return ERROR;

    // Check that the transpose of the matrix is its inverse
    size_t      n = 0, cols = 0;
    algebraic_g A = +a;
    algebraic_g I, tr, det;
    if (a->is_matrix(&n, &cols, false) && n == cols && (n == 2 || n == 3))
    {
        algebraic_g At  = +a->transpose();
        I = +array::identity(n);
        At = At * A - I;
        At = At && At->type() == ID_array ? array_p(+At)->norm() : nullptr;
        tr = matrix_trace(a);
        det = a->determinant();
        if (!At || !tr || !det || !negligible(At))
        {
            rt.clear_error();
            n = 0;
        }
    }
    else
    {
        n = 0;
    }
    if (!n)
    {
        rt.type_error();
        return ERROR;
    }

    size_t      depth  = rt.depth();
    bool        direct = !det->is_negative(false);
    algebraic_g sign   = integer::make(direct ? 1 : -1);
    algebraic_g two    = integer::make(2);
    algebraic_g zero   = integer::make(0);
    object_g    result;
    if (a->is_matrix(&n, &cols, true))
    {
        stack_matrix w = { n, n, n * n };
        if (n == 2 && direct)
        {
            algebraic_g y = w.get(1, 0);
            algebraic_g x = w.get(0, 0);
            result = +atan2::evaluate(y, x);
        }
        else if (!direct && (n == 2 || negligible(tr - sign - two)))
        {
            // Reflection: The columns of A-I are multiples of the normal
            size_t      col = 0;
            algebraic_g scale;
            for (col = 0; col < n; col++)
            {
                for (size_t r = 0; !scale && r < n; r++)
                {
                    algebraic_g x = w.get(r, col);
                    if (r == col)
                        x = x - sign * sign;
                    if (x && !negligible(x))
                        scale = abs::run(x);
                }
                if (scale)
                    break;
            }
            for (size_t r = 0; scale && r < n; r++)
            {
                algebraic_g x = w.get(r, col);
                if (r == col)
                    x = x - sign * sign;
                x = x / scale;
                if (!x || !rt.push(+x))
                    scale = nullptr;
                w.base++;
            }
            if (scale)
            {
                stack_matrix v = { n, 1, n };
                result = +array::build(n, 0, stack_matrix_item, &v);
            }
        }
        else
        {
            // Rotation or rotation-reflection: The axis is in the kernel
            // of A-det·I, or else it is given by the antisymmetric part
            algebraic_g wv[3];
            for (size_t i = 0; i < 3; i++)
            {
                algebraic_g x = w.get((i + 2) % 3, (i + 1) % 3);
                algebraic_g y = w.get((i + 1) % 3, (i + 2) % 3);
                wv[i] = x - y;
            }
            A = A - I * sign;
            array_g  m    = A ? A->as<array>() : nullptr;
            list_g   ker  = m ? subspace(m, true) : nullptr;
            object_g axis = ker ? ker->at(0) : nullptr;
            size_t   size = 0;
            if (axis ? array_p(+axis)->is_vector(&size, true)
                     : rt.push(+wv[0]) && rt.push(+wv[1]) && rt.push(+wv[2]))
            {
                stack_matrix u    = { 3, 1, 3 };
                algebraic_g  dot  = zero;
                algebraic_g  len2 = zero;
                for (size_t i = 0; i < 3; i++)
                {
                    algebraic_g x = u.get(i, 0);
                    dot  = dot + x * wv[i];
                    len2 = len2 + x * x;
                }
                dot = dot / sqrt::run(len2);
                tr = tr - sign;
                algebraic_g angle = atan2::evaluate(dot, tr);
                if (!axis)
                    axis = +array::build(3, 0, stack_matrix_item, &u);
                if (angle && axis)
                {
                    // Like on the HP50G, the identity has no axis
                    result = list::make(ID_list, nullptr, 0);
                    if (!ker || ker->items() < 3)
                        result = list_p(+result)->append(+axis);
                    if (result)
                        result = list_p(+result)->append(+angle);
                }
            }
        }
    }
    rt.drop(rt.depth() - depth);
    if (result && rt.top(+result) && rt.push(+sign))
        return OK;
    return ERROR;
}
#endif // CONFIG_MATRIX_ISOMETRIES


array_p array::invert() const
// ----------------------------------------------------------------------------
//   Compute the inverse of a square matrix
// ----------------------------------------------------------------------------
//
//   We start by creating an identity matrix of the right size
//
//      | .. ..  .. |  | 1          |
//   i  | .. ... .. |  |   1        |
//      | .. ... .. |  |     1      |
//   j  | .. ... .. |  | ..    ...  |
//      | .. ... .. |  |          1 |
//
//   Traverse every row below the diagonal
//   The objective is to have only zeroes on the left of the diagonal
//   and a one on the diagonal. At each step, we will consider a
//   row where the diagonal element a is non-zero:
//
//      | 1  z . .. |
//   i  | 0  a b .. |
//      | 0  ..  .. |
//   j  | 0  c d .. |
//      | 0  ..  .. |
//
//   We first perform r[j] = r[j] * a - r[i] * c, also applying it to
//   the temporary matrix. This gets us to:
//
//      | 1  z . .. |
//   i  | 0  a b .. |
//      | 0  ..  .. |
//   j  | 0  0 x .. |  (where x = ad - bc)
//      | 0  ..  .. |
//
//   When then do another transform r[i] = r[i] / a
//   This gets us to:
//
//      | 1  z . .. |
//   i  | 0  1 y .. |  y = b/a
//      | 0  ..  .. |
//   j  | 0  0 x .. |
//      | 0  ..  .. |
//
//   Finally, for j < i, we perform r[j] = r[j] - z * r[j]
//   This gets us to:
//
//   j  | 1  0 . .. |
//   i  | 0  1 0 .. |
//      | 0  ..  .. |
//      | 0  0 x .. |
//      | 0  ..  .. |
//
//   The last two steps are actually combined into a single one.
//   The same transforms are simulatenously applied to the identity matrix.
//
//   When the process is finished, the identity matrix has become the inverse
//
//   The matrices elements are all pushed to the stack, accessed backwards
//   - pm points to the end of the original matrix
//   - pt points to the end of the temporary area initialized with identity
//   Matrix elements are accessed as rt.stack(p + ~o) where o = r * cols + c
{
    size_t cx, rx;
    size_t depth = rt.depth();
    id     atype = type();

    if (is_matrix(&rx, &cx))
    {
        if (rx != cx)
        {
            rt.dimension_error();
            goto err;
        }

        cleaner     purge;
        size_t      n   = cx;
        size_t      pt  = n * n;    // n temporary elements to save diagonal
        size_t      pm  = 2 * pt;
        bool        neg = false;
        algebraic_g det;
        algebraic_g tot;
        algebraic_g one = integer::make(1);
        algebraic_g zero = integer::make(0);
        algebraic_g aa, ca, mika, mjka;

        // Create an identity matrix of the right size
        for (size_t i = 0; i < n; i++)
            for (size_t j = 0; j < n; j++)
                if (!rt.push(i == j ? +one: +zero))
                    goto err;

        dump_matrix("Inverse of %u x %u matrix", n, n);

        // Loop across the diagonal
        for (size_t i = 0; i < n; i++)
        {
            if (program::interrupted())
                goto err;

            // Find the index of first non-zero element
            bool   zero = true;
            size_t index;

            record(matrix, "Row %u", i);
            for (index = i; zero && index < n; index++)
            {
                size_t   ix  = index * n + i;
                object_p xij = rt.stack(pm + ~ix);
                if (!xij)
                    goto err;
                zero = xij->is_zero(false);
                record(matrix, "Index %u xij=%t %+s",
                       index, xij, zero ? "zero" : "non-zero");
                if (!zero)
                    break;
            }

            // If only zeroes, determinant is zero, matrix is not invertible
            if (zero)
            {
                record(matrix, "Cannot invert matrix with zero determinant");
                rt.drop(rt.depth() - depth);
                rt.zero_divide_error();
                return nullptr;
            }

            // Check if need to swap diagonal element row and index rows
            record(matrix, "Row %u index %u", i, index);
            if (index != i)
            {
                record(matrix, "Swapping %u and %u", index, i);

                // Swap diagonal element row and index row
                for (size_t j = 0; j < n; j++)
                {
                    // Swap rows in source or destination matrix
                    size_t oa = index * n + j;
                    size_t ob = i * n + j;
                    for (uint mat = 0; mat < 2; mat++)
                    {
                        if (program::interrupted())
                            goto err;

                        size_t p = mat ? pt : pm;
                        rt.swap(p + ~oa, p + ~ob);
                    }

                }

                dump_matrix("After swapping %u and %u", index, i);

                if ((index - i) & 1)
                {
                    neg = !neg;
                    record(matrix, "Determinant is now %+s",
                           neg ? "negative" : "positive");
                }
            }

            // Fetch 'a', which we now know to be non-zero
            size_t   oii = i * n + i;
            object_p a   = rt.stack(pm + ~oii);
            record(matrix, "m[%u,%u]     a=%t", i, i, a);
            if (!a)
                goto err;
            aa = a->as_algebraic();
            if (!aa)
                goto err;

            // Loop below row i to compute r[j] = r[j] * a - r[i] * c
            record(matrix, "Zeroing sub-diagonals below %u", i);
            cleaner purge;
            for (size_t j = i + 1; j < n; j++)
            {
                // Fetch value on diagonal and in next row
                size_t oji = j * n + i;
                object_p c = rt.stack(pm + ~oji);
                record(matrix, "m[%u,%u]     c=%t", j, i, c);
                if (!c)
                    goto err;
                ca = c->as_algebraic();
                if (!ca)
                    goto err;

                // Traverse columns in r[j] for the two matrices
                for (uint mat = 0; mat < 2; mat++)
                {
                    size_t p = mat ? pt : pm;
                    record(matrix, "Matrix %+s row %u", mat ? "t" : "m", j);

                    // We don't bother computing r[j] below i, they are 0
                    for (size_t k = mat ? 0 : i; k < n; k++)
                    {
                        cleaner  purge;
                        size_t   ojk = j * n + k;
                        size_t   oik = i * n + k;
                        object_p mjk = rt.stack(p + ~ojk);
                        object_p mik = rt.stack(p + ~oik);
                        if (!mjk || !mik)
                            goto err;
                        mjka = mjk->as_algebraic();
                        mika = mik->as_algebraic();
                        mjka = aa * mjka - ca * mika;
                        if (!mjka)
                            goto err;
                        mjka = purge(mjka);
                        rt.stack(p + ~ojk, +mjka);
                        record(matrix, "%+s[%u,%u] is now %t",
                               mat ? "t" : "m", j, k, +mjka);
                    }
                    record(matrix, "Matrix %+s row %u done", mat?"t":"m", j);
                }
                dump_matrix("After zeroing sub-diagonal below row %u", j);
            }

            // Transform r[i] = r[i] / a
            record(matrix, "Make diagonal %u unity", i);
            for (uint mat = 0; mat < 2; mat++)
            {
                size_t p = mat ? pt : pm;
                for (size_t k = mat ? 0 : i + 1; k < n; k++)
                {
                    cleaner purge;
                    size_t   oik = i * n + k;
                    object_p mik = rt.stack(p + ~oik);
                    if (!mik)
                        goto err;
                    mika = mik->as_algebraic();
                    if (!mika)
                        goto err;
                    mika = mika / aa;
                    mika = purge(mika);
                    rt.stack(p + ~oik, +mika);
                }
            }
            dump_matrix("After making diagonal of row %u unity", i);

            // For j < i, transform r[j] = r[j] - z * r[i]
            for (uint j = 0; j < i; j++)
            {
                size_t oz = n * j + i;
                object_p z = rt.stack(pm + ~oz);
                if (!z)
                    goto err;
                ca = z->as_algebraic();
                if (!ca)
                    goto err;

                // This is only needed on the right matrix
                for (uint mat = 0; mat < 2; mat++)
                {
                    if (program::interrupted())
                        goto err;

                    size_t p = mat ? pt : pm;
                    for (size_t k = mat ? 0 : i; k < n; k++)
                    {
                        cleaner  purge;
                        size_t   oik = i * n + k;
                        size_t   ojk = j * n + k;
                        object_p mik = rt.stack(p + ~oik);
                        object_p mjk = rt.stack(p + ~ojk);
                        if (!mik || !mjk)
                            goto err;
                        mika = mik->as_algebraic();
                        mjka = mjk->as_algebraic();
                        if (!mika || !mjka)
                            goto err;
                        mjka = mjka  - ca * mika;
                        mjka = purge(mjka);
                        rt.stack(p + ~ojk, +mjka);
                    }
                }
            }
            dump_matrix("After creating zeros for row %u", i);
            record(matrix, "Row %u complete", i);
        }

        // Build result
        scribble sr;
        for (uint r = 0; r < n; r++)
        {
            object_p vec;
            {
                scribble sv;
                for (uint c = 0; c < n; c++)
                {
                    if (program::interrupted())
                        goto err;
                    size_t orc = r * n + c;
                    object_p mrc = rt.stack(pt + ~orc);
                    if (!sv.append(mrc))
                        goto err;
                }
                vec = list::make(atype, sv.scratch(), sv.growth());
            }
            if (!sr.append(vec))
                goto err;
        }

        // Return result
        rt.drop(rt.depth() - depth);
        object_p inv = list::make(atype, sr.scratch(), sr.growth());
        sr.clear();
        inv = purge(inv);
        record(matrix, "Result inv=%t", inv);
        return array_p(inv);
    }
    else if (atype == ID_array)
    {
        // Apply component-wise inversion
        return map(inv::evaluate);
    }
    else
    {
        rt.type_error();
    }
    return nullptr;

err:
    rt.drop(rt.depth() - depth);
    return nullptr;
}


algebraic_p array::norm_square() const
// ----------------------------------------------------------------------------
//   Compute the square of the norm of a matrix or vector
// ----------------------------------------------------------------------------
{
    algebraic_g sum;
    for (object_p obj : *this)
    {
        if (program::interrupted())
            return nullptr;
        id oty = obj->type();
        if (oty == ID_array)
        {
            algebraic_g enorm2 = array_p(obj)->norm_square();
            sum = sum ? sum + enorm2 : enorm2;
        }
        else if (algebraic_g elem = obj->as_algebraic())
        {
            if (elem->is_complex())
                elem = abs::evaluate(elem);
            elem = sq::run(elem);
            sum = sum ? sum + elem : elem;
        }
        else
        {
            rt.type_error();
            return nullptr;
        }
    }
    return sum;
}


algebraic_p array::norm() const
// ----------------------------------------------------------------------------
//   Compute the square of the norm of a matrix or vector
// ----------------------------------------------------------------------------
{
    algebraic_g sq = norm_square();
    return sqrt::run(sq);
}


FUNCTION_BODY(det)
// ----------------------------------------------------------------------------
//   Implement the 'det' command
// ----------------------------------------------------------------------------
{
    if (array_p arr = x->as<array>())
        if (algebraic_g det = arr->determinant())
            return det;
    rt.type_error();
    return nullptr;
}


algebraic_p array::dot(array_r &x, array_r &y)
// ----------------------------------------------------------------------------
//   Perform a dot product on the two arrays
// ----------------------------------------------------------------------------
{
    if (!x || !y)
        return nullptr;

    array::iterator xi = x->begin();
    array::iterator yi = y->begin();
    size_t          count  = 0;
    uint            xangles = 0;
    uint            yangles = 0;
    algebraic_g     xa, ya, sum;

    cleaner         purge;
    while (object_p xo = *xi++)
    {
        if (program::interrupted())
            return nullptr;

        object_p yo = *yi++;
        if (!yo)
        {
            rt.dimension_error();
            return nullptr;
        }
        xo = object::strip(xo);
        yo = object::strip(yo);
        xa = xo->as_extended_algebraic();
        ya = yo->as_extended_algebraic();
        if (!xa || !ya)
        {
            rt.type_error();
            return nullptr;
        }

        // Check if we have a 2D or 3D polar, cylindrical or spherical vector
        if (count < 3)
        {
            if (xa->as<unit>())
                if (algebraic::adjust_angle(xa))
                    xangles |= (1 << count);
            if (ya->as<unit>())
                if (algebraic::adjust_angle(ya))
                    yangles |= (1 << count);
        }
        xa = xa * ya;
        sum = sum ? sum + xa : xa;
        if (!sum)
            return nullptr;
        count++;
    }
    sum = purge(sum);

    object_p yo = *yi++;
    if (yo)
    {
        rt.dimension_error();
        return nullptr;
    }

    // Check if we actually deal with polar or cylindrical or spherical vectors
    if (count == 2 && (xangles == 2 || yangles == 2))
    {
        array_g xx = xangles == 2 ? x->to_rectangular() : +x;
        array_g yx = yangles == 2 ? y->to_rectangular() : +y;
        xa = dot(xx, yx);
        return xa;
    }
    else if (count == 3)
    {
        bool xnonrect = (xangles == 2 || xangles == 6);
        bool ynonrect = (yangles == 2 || yangles == 6);
        if (xnonrect || ynonrect)
        {
            array_g xx = xnonrect ? x->to_rectangular() : +x;
            array_g yy = ynonrect ? y->to_rectangular() : +y;
            xa = dot(xx, yy);
            return xa;
        }
    }

    // Normal rectangular case
    return sum;
}


array_p array::cross(array_r &x, array_r &y)
// ----------------------------------------------------------------------------
//   Perform a cross product on the two arrays
// ----------------------------------------------------------------------------
{
    if (!x || !y)
        return nullptr;

    array::iterator xi      = x->begin();
    array::iterator yi      = y->begin();
    size_t          count   = 0;
    size_t          vsize   = 0;
    uint            xangles = 0;
    uint            yangles = 0;
    algebraic_g     xa[3], ya[3];
    id              xty = x->type();

    cleaner         purge;
    while (count < 3)
    {
        if (program::interrupted())
            return nullptr;

        object_p xo = *xi++;
        object_p yo = *yi++;
        bool hadx = xo;
        bool hady = yo;
        if (!hadx)
            xo = integer::make(0);
        if (!hady)
            yo = integer::make(0);
        xo = object::strip(xo);
        yo = object::strip(yo);
        xa[count] = xo->as_extended_algebraic();
        ya[count] = yo->as_extended_algebraic();
        if (!xa[count] || !ya[count])
        {
            rt.type_error();
            return nullptr;
        }

        // Check if we have a 2D or 3D polar, cylindrical or spherical vector
        if (hadx)
            if (xa[count]->as<unit>())
                if (algebraic::adjust_angle(xa[count]))
                    xangles |= (1 << count);
        if (hady)
            if (ya[count]->as<unit>())
                if (algebraic::adjust_angle(ya[count]))
                    yangles |= (1 << count);
        count++;
        if (hadx || hady)
            vsize = count;
    }

    object_p xo = *xi++;
    object_p yo = *yi++;
    if (xo || yo)
    {
        rt.dimension_error();
        return nullptr;
    }

    // Check if we actually deal with polar or cylindrical or spherical vectors
    if (vsize == 2 && (xangles == 2 || yangles == 2))
    {
        array_g xx = xangles == 2 ? x->to_rectangular() : +x;
        array_g yy = yangles == 2 ? y->to_rectangular() : +y;
        xx = cross(xx, yy);
        return xx;
    }
    else if (vsize == 3)
    {
        bool xnonrect = (xangles == 2 || xangles == 6);
        bool ynonrect = (yangles == 2 || yangles == 6);
        if (xnonrect || ynonrect)
        {
            array_g xx = xnonrect ? x->to_rectangular() : +x;
            array_g yy = ynonrect ? y->to_rectangular() : +y;
            xx = cross(xx, yy);
            return xx;
        }
    }

    // Normal rectangular case
    algebraic_g r1 = xa[1] * ya[2] - xa[2] * ya[1];
    algebraic_g r2 = xa[2] * ya[0] - xa[0] * ya[2];
    algebraic_g r3 = xa[0] * ya[1] - xa[1] * ya[0];

    array_g result = array_p(list::make(xty, r1, r2, r3));
    result = purge(result);
    return result;
}


COMMAND_BODY(dot)
// ----------------------------------------------------------------------------
//   Implement a dot product
// ----------------------------------------------------------------------------
{
    if (object_p x = rt.stack(1))
    {
        if (object_p y = rt.stack(0))
        {
            if (array_g xa = x->as<array>())
                if (array_g ya = y->as<array>())
                    if (algebraic_g r = array::dot(xa, ya))
                        if (rt.drop() && rt.top(+r))
                            return OK;
            if (algebraic_g xa = x->as_algebraic())
                if (algebraic_g ya = y->as_algebraic())
                    if (xa->is_symbolic() || ya->is_symbolic())
                        if (expression_g e = expression::make(ID_dot, xa, ya))
                            if (rt.drop() && rt.top(+e))
                                return OK;
            if (!rt.error())
                rt.type_error();
        }
    }
    return ERROR;
}


COMMAND_BODY(cross)
// ----------------------------------------------------------------------------
//   Implement a cross product
// ----------------------------------------------------------------------------
{
    if (object_p x = rt.stack(1))
    {
        if (object_p y = rt.stack(0))
        {
            if (array_g xa = x->as<array>())
                if (array_g ya = y->as<array>())
                    if (algebraic_g r = array::cross(xa, ya))
                        if (rt.drop() && rt.top(r))
                            return OK;
            if (algebraic_g xa = x->as_algebraic())
                if (algebraic_g ya = y->as_algebraic())
                    if (xa->is_symbolic() || ya->is_symbolic())
                        if (expression_g e = expression::make(ID_cross, xa, ya))
                            if (rt.drop() && rt.top(+e))
                                return OK;
            if (!rt.error())
                rt.type_error();
        }
    }
    return ERROR;
}


algebraic_p array::one_norm(algebraic_r ao, bool column)
// ----------------------------------------------------------------------------
//   Compute a row or column 1-norm
// ----------------------------------------------------------------------------
{
    array_g a = ao->as<array>();
    if (!a)
    {
        rt.type_error();
        return nullptr;
    }
    size_t  cx, rx;
    algebraic_g norm, item, sum;
    if (a->is_matrix(&cx, &rx))
    {
        size_t nitems = cx * rx;
        if (column)
        {
            for (size_t c = 0; c < cx; c++)
            {
                for (size_t r = 0; r < rx; r++)
                {
                    size_t i = r * cx + c;
                    item = rt.stack(nitems + ~i)->as_algebraic();
                    item = abs::evaluate(item);
                    sum = sum ? sum + item : item;
                }
                if (!norm || compare(norm, sum) < 0)
                    norm = sum;
                sum = nullptr;
            }
        }
        else
        {
            for (size_t r = 0; r < rx; r++)
            {
                for (size_t c = 0; c < cx; c++)
                {
                    size_t i = r * cx + c;
                    item = rt.stack(nitems + ~i)->as_algebraic();
                    item = abs::evaluate(item);
                    sum = sum ? sum + item : item;
                }
                if (!norm || compare(norm, sum) < 0)
                    norm = sum;
                sum = nullptr;
            }
        }
        rt.drop(rx * cx);
        return norm;
    }
    else if (a->is_vector(&rx))
    {
        // For vectors, sum of the absolute values of vector elements
        for (size_t i = 0; i < rx; i++)
        {
            item = rt.stack(i)->as_algebraic();
            item = abs::evaluate(item);
            if (column)
                norm = norm ? norm + item : item;
            else if (!norm || compare(norm, item) < 0)
                norm = item;
        }
        rt.drop(rx);
        return norm;
    }

    rt.type_error();
    return nullptr;
}


FUNCTION_BODY(ColumnNorm)
// ----------------------------------------------------------------------------
//   Compute the column norm
// ----------------------------------------------------------------------------
{
    return array::one_norm(x, true);
}



FUNCTION_BODY(RowNorm)
// ----------------------------------------------------------------------------
//   Implement a cross product
// ----------------------------------------------------------------------------
{
    return array::one_norm(x, false);
}


COMMAND_BODY(FromArray)
// ----------------------------------------------------------------------------
//   Array to stack
// ----------------------------------------------------------------------------
{
    object_p obj = rt.top();
    if (array_p a = obj->as<array>())
    {
        rt.pop();
        if (a->expand())
            return OK;
    }
    else
    {
        rt.type_error();
    }
    return ERROR;
}


COMMAND_BODY(ToArray)
// ----------------------------------------------------------------------------
//   Stack to array
// ----------------------------------------------------------------------------
{
    if (object_p obj = rt.top())
    {
        if (polynomial_p poly = obj->as<polynomial>())
        {
            if (object_p coeffs = poly->coefficients(true))
                if (rt.top(coeffs))
                    return OK;
            return ERROR;
        }
    }

    size_t rows = 0, columns = 0;
    if (array::size_from_stack(&rows, &columns))
    {
        size_t items = columns ? rows * columns : rows;
        if (rt.args(items+1))
        {
            rt.drop();
            if (array_p a = array::from_stack(rows, columns))
                if (rt.push(a))
                    return OK;
        }
    }

    return ERROR;
}


COMMAND_BODY(MatrixToRows)
// ----------------------------------------------------------------------------
//   Convert matrix to row vectors
// ----------------------------------------------------------------------------
{
    object_p obj = rt.top();
    if (list_g a = obj->as_array_or_list())
    {
        size_t rows  = 0;
        if (rt.pop())
        {
            for (object_p row : *a)
            {
                if (!rt.push(row))
                    goto error;
                rows++;
            }
            integer_p robj = integer::make(rows);
            if (robj && rt.push(+robj))
                return OK;
        }
    error:
        rt.drop(rows);
        rt.push(+a);
    }
    else
    {
        rt.type_error();
    }
    return ERROR;
}


COMMAND_BODY(RowsToMatrix)
// ----------------------------------------------------------------------------
//   Transform individual rows to a matrix
// ----------------------------------------------------------------------------
{
    size_t rows = 0, columns = 0;
    if (array::size_from_stack(&rows, &columns))
    {
        if (columns)
        {
            rt.type_error();
            return ERROR;
        }

        scribble scr;
        for (size_t row = 0; row < rows; row++)
        {
            object_p obj = rt.stack(rows - row);
            if (!obj || !obj->is_extended_algebraic())
                goto type_error;
            if (!scr.append(obj))
                goto error;
        }
        list_p result = list::make(ID_array, scr.scratch(), scr.growth());
        if (result && rt.drop(rows) && rt.top(result))
            return OK;
    }
    else
    {
    type_error:
        rt.type_error();
    }
error:
    return ERROR;
}


COMMAND_BODY(MatrixToColumns)
// ----------------------------------------------------------------------------
//   Convert matrix to column vectors
// ----------------------------------------------------------------------------
{
    object_p obj = rt.top();
    if (list_g a = obj->as_array_or_list())
    {
        size_t rows  = 0, cols = 0;
        if (rt.pop())
        {
            id ty = a->type();
            for (object_p row : *a)
            {
                if (list_p l = row->as_array_or_list())
                    cols = std::max(cols, l->items());
                if (!rt.push(row))
                    goto error;
                rows++;
            }
            if (cols == 0)
            {
                // Vector case
                integer_g robj = integer::make(rows);
                if (robj && rt.push(+robj))
                    return OK;
            }
            for (size_t c = 0; c < cols; c++)
            {
                scribble scr;
                for (size_t r = 0; r < rows; r++)
                {
                    object_p row = rt.stack(c + rows + ~r);
                    if (list_p lrow = row->as_array_or_list())
                    {
                        if (object_p lcol = lrow->at(c))
                            row = lcol;
                        else
                            row = integer::make(0);
                    }
                    if (!row || !scr.append(row))
                    {
                        rows += c;
                        goto error;
                    }
                }
                list_p column = list::make(ty, scr.scratch(), scr.growth());
                if (!column || !rt.push(column))
                {
                    rows += c;
                    goto error;
                }
            }
            for (size_t c = 0; c < cols; c++)
            {
                object_p col = rt.stack(cols + ~c);
                rt.stack(cols + rows + ~c, col);
            }
            rt.drop(rows);
            integer_p cobj = integer::make(cols);
            if (cobj && rt.push(+cobj))
                return OK;
            rows = cols;
        }
    error:
        rt.drop(rows);
        rt.push(+a);
    }
    else
    {
        rt.type_error();
    }
    return ERROR;
}


COMMAND_BODY(ColumnsToMatrix)
// ----------------------------------------------------------------------------
//   Transform individual columns to a matrix
// ----------------------------------------------------------------------------
{
    size_t rows = 0, columns = 0;
    if (array::size_from_stack(&columns, &rows))
    {
        if (rows)
        {
            rt.type_error();
            return ERROR;
        }

        rows = 0;
        for (size_t col = 0; col < columns; col++)
        {
            object_p obj = rt.stack(columns - col);
            if (list_p lobj = obj->as_array_or_list())
                rows = std::max(rows, lobj->items());
        }
        list_p result = nullptr;
        if (!rows)
        {
            rt.drop();
            result = array::from_stack(columns, 0);
            if (result && rt.push(result))
                return OK;
        }
        else
        {
            scribble scr;
            for (size_t row = 0; row < rows; row++)
            {
                list_g robj;
                {
                    scribble rscr;
                    for (size_t col = 0; col < columns; col++)
                    {
                        object_p obj = rt.stack(columns - col);
                        if (list_p lobj = obj->as_array_or_list())
                        {
                            if (object_p lrow = lobj->at(row))
                                obj = lrow;
                            else
                                obj = integer::make(0);
                        }
                        if (!obj || !scr.append(obj))
                        {
                            rt.drop(columns);
                            return ERROR;
                        }
                    }
                    robj = list::make(ID_array, rscr.scratch(), rscr.growth());
                }
                if (!robj || !scr.append(robj))
                {
                    rt.drop(columns);
                    return ERROR;
                }
            }
            result = list::make(ID_array, scr.scratch(), scr.growth());
            if (result && rt.drop(columns) && rt.top(result))
                return OK;
        }

    }
    else
    {
        rt.type_error();
    }
    return ERROR;
}


object::result array::add_row_or_column(bool columnist)
// ----------------------------------------------------------------------------
//   Shared code to add rows or columns (ROW+, COL+)
// ----------------------------------------------------------------------------
{
    // First argument must give the index position
    size_t row = 0, column = 0;
    if (!array::size_from_stack(&row, &column) || column)
    {
    type_error:
        rt.type_error();
        return ERROR;
    }
    row--;

    // Get outer and inner object
    object_g inner = rt.stack(1);
    object_p outer = rt.stack(2);

    // The outer always needs to be an array or vector
    list_g ol = outer->as_array_or_list();
    list_g il = inner->as_array_or_list();
    if (!ol)
        goto type_error;

    // The logic for reproducing HP50G's error is more complicated than
    // the rest of this functoin, which is weird
    if (Settings.StrictArrayResizing())
    {
        array_p oa = outer->as<array>();
        array_p ia = inner->as<array>();
        if (!oa)
            goto type_error;

        size_t orows = 0, ocols = 0;
        if (!oa->is_matrix_or_vector(&orows, &ocols, false))
            goto dimension_error;

        if (ocols)
        {
            size_t irows = 0, icols = 0;
            if (!ia)
                goto type_error;
            if (!ia->is_matrix_or_vector(&irows, &icols, false))
                goto dimension_error;
            if (!icols && !columnist)
            {
                // Inserting a single vector as a row
                if (irows != ocols)
                    goto dimension_error;
                if (row > orows)
                    goto value_error;
                il = ol->insert(inner, row);
                if (il && rt.drop(2) && rt.top(il))
                    return OK;
                return ERROR;
            }
            if (columnist ? (orows != irows) : (ocols != icols))
                goto dimension_error;
            if (row > (columnist ? ocols : orows))
                goto value_error;
        }
        else if (row > orows)
        {
            goto value_error;
        }
        else
        {
            // Single value insert: works the same for rows or columns
            il = il ? ol->insert(il, row) : ol->insert(inner, row);
            if (il && rt.drop(2) && rt.top(il))
                return OK;
            return ERROR;
        }
    }

    // Insert row object
    if (columnist)
    {
        if (il)
        {
            list::iterator oi = ol->begin();
            list::iterator ii = il->begin();
            list::iterator oe = ol->end();
            list::iterator ie = il->end();
            id             ty = ol->type();
            scribble       scr;
            while (oi != oe && ii != ie)
            {
                object_p orow = *oi;
                object_p irow = *ii;
                list_p orl = orow->as_array_or_list();
                if (!orl)
                    goto dimension_error;
                list_p irl = irow->as_array_or_list();
                orl = irl ? orl->insert(irl, row) : orl->insert(irow, row);
                if (!orl || !scr.append(orl))
                    return ERROR;
                ++oi;
                ++ii;
            }
            il = list::make(ty, scr.scratch(), scr.growth());
        }
        else
        {
            il = ol->insert(inner, row);
        }
    }
    else
    {
        // Row case: simply build the outer array
        il = il ? ol->insert(il, row) : ol->insert(inner, row);
    }

    // Put result on stack
    if (il && rt.drop(2) && rt.top(il))
        return OK;

    // Return whatever error failed above
    return ERROR;
dimension_error:
    rt.dimension_error();
    return ERROR;
value_error:
    rt.value_error();
    return ERROR;
}


static object_p removed_items(list_r lst, size_t first, size_t count)
// ----------------------------------------------------------------------------
//   Return the item, or the list of items, removed by ROW- / COL-
// ----------------------------------------------------------------------------
{
    if (count == 1)
        return lst->at(first);

    scribble scr;
    size_t   idx = 0;
    for (object_p item : *lst)
    {
        if (idx >= first && idx < first + count)
            if (!rt.append(item))
                return nullptr;
        idx++;
    }
    return list::make(lst->type(), scr.scratch(), scr.growth());
}


object::result array::delete_row_or_column(bool columnist)
// ----------------------------------------------------------------------------
//   Shared code to delete rows or columns (ROW-, COL-)
// ----------------------------------------------------------------------------
//   Like legacy RPL, this returns the reduced array in level 2 and the
//   removed row, column or element in level 1.
//   When removing multiple rows or columns, level 1 contains the removed
//   sub-matrix (or sub-vector)
{
    // First argument must give the index position
    size_t row = 0, count = 1;
    if (!array::size_from_stack(&row, &count))
    {
    type_error:
        rt.type_error();
        return ERROR;
    }
    if (!count)
        count = 1;
    row--;

    // Get object we want to remove rows / columns from
    object_p outer = rt.stack(1);

    // The input always needs to be an array, list or vector
    list_g   ol = outer->as_array_or_list();
    object_g removed;
    if (!ol)
        goto type_error;

    // Check if we want strict checking that we got rectangular arrays
    if (Settings.StrictArrayResizing())
    {
        array_p oa = outer->as<array>();
        if (!oa)
            goto type_error;

        size_t orows = 0, ocols = 0;
        if (!oa->is_matrix_or_vector(&orows, &ocols, false))
            goto dimension_error;

        size_t max = (ocols && columnist) ? ocols : orows;
        if (row >= max || count > max - row)
            goto value_error;

        if (!ocols)
        {
            // Delete from a vector
            removed = removed_items(ol, row, count);
            ol = ol->remove(row, count);
            if (ol && removed && rt.drop() && rt.top(ol))
                if (rt.push(+removed))
                    return OK;
            return ERROR;
        }
    }

    // Remove row object
    if (columnist)
    {
        id       ty = ol->type();
        {
            scribble scr;
            for (object_p orow : *ol)
            {
                list_g orl = orow->as_array_or_list();
                if (!orl)
                    goto dimension_error;
                object_p item = removed_items(orl, row, count);
                if (!item || !scr.append(item))
                    return ERROR;
            }
            removed = list::make(ty, scr.scratch(), scr.growth());
        }
        {
            scribble scr;
            for (object_p orow : *ol)
            {
                list_p orl = orow->as_array_or_list();
                if (!orl)
                    goto dimension_error;
                orl = orl->remove(row, count);
                if (!orl || !scr.append(orl))
                    return ERROR;
            }
            ol = list::make(ty, scr.scratch(), scr.growth());
        }
    }
    else
    {
        removed = removed_items(ol, row, count);
        ol = ol->remove(row, count);
    }

    // Put result on stack
    if (ol && removed && rt.drop() && rt.top(ol) && rt.push(+removed))
        return OK;

    // Return whatever error failed above, e.g. index out of range
    if (!rt.error())
        rt.value_error();
    return ERROR;
dimension_error:
    rt.dimension_error();
    return ERROR;
value_error:
    rt.value_error();
    return ERROR;
}


object::result array::swap_row_or_column(bool columnist)
// ----------------------------------------------------------------------------
//   Shared code to swap rows or columns (CSWP, RSWP)
// ----------------------------------------------------------------------------
{
    uint i = rt.stack(0)->as_uint32(1, true);
    uint j = rt.stack(1)->as_uint32(1, true);
    if (rt.error())
        return ERROR;
    list_p lst = rt.stack(2)->as_array_or_list();
    if (!lst)
    {
        rt.type_error();
        return ERROR;
    }
    i--;
    j--;
    if (columnist)
    {
        scribble scr;
        id       ty = lst->type();
        bool     vec = true;
        for (object_p row : *lst)
        {
            if (list_p rlst = row->as_array_or_list())
            {
                vec = false;
                row = rlst->swap(i, j);
                if (!row)
                {
                    if (!rt.error())
                        rt.value_error();
                    return ERROR;
                }
            }
            if (!scr.append(row))
                return ERROR;
        }
        if (vec)
            lst = lst->swap(i, j);
        else
            lst = list::make(ty, scr.scratch(), scr.growth());
    }
    else
    {
        lst = lst->swap(i, j);
    }
    if (lst && rt.drop(2) && rt.top(lst))
        return OK;
    if (!rt.error())
        rt.value_error();
    return ERROR;
}


COMMAND_BODY(AddRow)
// ----------------------------------------------------------------------------
//   Add a row in a matrix and returned combined matrix
// ----------------------------------------------------------------------------
{
    return array::add_row_or_column(false);
}


COMMAND_BODY(AddColumn)
// ----------------------------------------------------------------------------
//   Add a column in a matrix and returned combined matrix
// ----------------------------------------------------------------------------
{
    return array::add_row_or_column(true);
}


COMMAND_BODY(DeleteRow)
// ----------------------------------------------------------------------------
//   Add a row in a matrix and returned combined matrix and element
// ----------------------------------------------------------------------------
{
    return array::delete_row_or_column(false);
}


COMMAND_BODY(DeleteColumn)
// ----------------------------------------------------------------------------
//   Delete a column in a matrix and returned reduced matrix
// ----------------------------------------------------------------------------
{
    return array::delete_row_or_column(true);
}


COMMAND_BODY(RowSwap)
// ----------------------------------------------------------------------------
//   Swap two rows in an array
// ----------------------------------------------------------------------------
{
    return array::swap_row_or_column(false);
}


COMMAND_BODY(ColumnSwap)
// ----------------------------------------------------------------------------
//   Swap two columns in an array
// ----------------------------------------------------------------------------
{
    return array::swap_row_or_column(true);
}


static object_p item_from_constant(size_t, size_t,
                                   size_t, size_t, void *data)
// ----------------------------------------------------------------------------
//   Return an item from a constant
// ----------------------------------------------------------------------------
{
    object_g *ptr = (object_g *) data;
    return *ptr;
}


COMMAND_BODY(ConstantArray)
// ----------------------------------------------------------------------------
//   Build a constant array
// ----------------------------------------------------------------------------
{
    if (object_p value = rt.stack(0))
    {
        if (object_g dims = rt.stack(1))
        {
            symbol_g name = dims->as_quoted<symbol>();
            if (name)
            {
                dims = directory::recall_all(name, true);
                if (!dims)
                    return ERROR;
            }

            size_t  rows = 0, columns = 0;
            array_g da = dims->as<array>();
            bool is_array = da && (da->is_matrix(&rows, &columns, false) ||
                                   da->is_vector(&rows, false));
            if (is_array || array::size_from_object(&rows, &columns, dims))
            {
                if (array_g a = array::build(rows, columns,
                                             item_from_constant, &value))
                {
                    if (rt.drop(2))
                    {
                        if (name)
                        {
                            if (directory::store_here(name, a))
                                return OK;
                        }
                        else if (rt.push(+a))
                        {
                            return OK;
                        }
                    }
                }
            }
        }
    }
    if (!rt.error())
        rt.type_error();
    return ERROR;
}


struct random_matrix_range
// ----------------------------------------------------------------------------
//    Random number range
// ----------------------------------------------------------------------------
{
    algebraic_g min;
    algebraic_g max;
};


static object_p item_from_random(size_t, size_t, size_t, size_t, void *rng)
// ----------------------------------------------------------------------------
//   Return a random value between -9 and 9
// ----------------------------------------------------------------------------
{
    random_matrix_range *range = (random_matrix_range *) rng;
    object_g value = random_number(range->min, range->max);
    return value;
}


COMMAND_BODY(RandomMatrix)
// ----------------------------------------------------------------------------
//   Build a random matrix
// ----------------------------------------------------------------------------
{
    if (object_g dims = rt.top())
    {
        symbol_g name = dims->as_quoted<symbol>();
        if (name)
        {
            dims = directory::recall_all(name, true);
            if (!dims)
                return ERROR;
        }

        size_t  rows = 0, columns = 0;
        array_g da = dims->as<array>();
        bool is_array = da && (da->is_matrix(&rows, &columns, false) ||
                               da->is_vector(&rows, false));
        if (is_array || array::size_from_object(&rows, &columns, dims))
        {
            random_matrix_range range =
            {
                .min = integer::make(-9),
                .max = integer::make(9)
            };

            if (array_g a = array::build(rows, columns,
                                         item_from_random, &range))
            {
                if (rt.drop())
                {
                    if (name)
                    {
                        if (directory::store_here(name, a))
                            return OK;
                    }
                    else if (rt.push(+a))
                    {
                        return OK;
                    }
                }
            }
        }
    }
    if (!rt.error())
        rt.type_error();
    return ERROR;
}


static object_p item_from_identity(size_t, size_t,
                                   size_t r, size_t c, void *)
// ----------------------------------------------------------------------------
//   Return an item from a constant
// ----------------------------------------------------------------------------
{
    return integer::make(uint(r == c));
}


array_p array::identity(size_t n)
// ----------------------------------------------------------------------------
//   Build an n x n identity matrix
// ----------------------------------------------------------------------------
{
    return build(n, n, item_from_identity);
}


COMMAND_BODY(IdentityMatrix)
// ----------------------------------------------------------------------------
//   Build an identity matrix
// ----------------------------------------------------------------------------
{
    if (object_g dims = rt.top())
    {
        symbol_g name = dims->as_quoted<symbol>();
        if (name)
        {
            dims = directory::recall_all(name, true);
            if (!dims)
                return ERROR;
        }

        size_t  rows = 0, columns = 0;
        array_g da = dims->as<array>();
        if (da)
        {
            if (da->is_matrix(&rows, &columns, false))
            {
            }
            else if (da->is_vector(&rows, false))
            {
                columns = rows;
            }
            else
            {
                columns = 1;
            }
        }
        else if (array::size_from_object(&rows, &columns, dims))
        {
            if (!columns)
                columns = rows;
        }
        else
        {
            rt.type_error();
            return ERROR;
        }
        if (rows != columns)
        {
            rt.dimension_error();
            return ERROR;
        }
        if (array_g a = array::build(rows, columns, item_from_identity))
        {
            if (rt.drop())
            {
                if (name)
                {
                    if (directory::store_here(name, a))
                        return OK;
                }
                else if (rt.push(+a))
                {
                    return OK;
                }
                }
        }
    }
    if (!rt.error())
        rt.type_error();
    return ERROR;
}



// ============================================================================
//
//   Conversion between coordinate kinds
//
// ============================================================================

array_p array::to_rectangular() const
// ----------------------------------------------------------------------------
//   Convert 2D or 3D vector to rectangular form
// ----------------------------------------------------------------------------
{
    array_g v = this;
    if (id mode = v->is_2Dor3D(false))
    {
        switch (mode)
        {
        case ID_To2DVector:
        case ID_To3DVector:
            // Already in rectangular form
            return v;

        case ID_ToPolar:
        {
            algebraic_g r = algebraic_p(v->at(0));
            algebraic_g a = algebraic_p(v->at(1));
            algebraic_g x = r * cos::evaluate(a);
            algebraic_g y = r * sin::evaluate(a);
            return array_p(list::make(ID_array, x, y));
        }

        case ID_ToCylindrical:
        {
            algebraic_g r = algebraic_p(v->at(0));
            algebraic_g a = algebraic_p(v->at(1));
            algebraic_g h = algebraic_p(v->at(2));
            algebraic_g x = r * cos::evaluate(a);
            algebraic_g y = r * sin::evaluate(a);
            algebraic_g z = h;
            return array_p(list::make(ID_array, x, y, z));
        }

        case ID_ToSpherical:
        {
            algebraic_g r     = algebraic_p(v->at(0));
            algebraic_g theta = algebraic_p(v->at(1));
            algebraic_g phi   = algebraic_p(v->at(2));
            algebraic_g z     = r * cos::evaluate(phi);
            phi               = sin::evaluate(phi);
            algebraic_g x     = r * cos::evaluate(theta) * phi;
            algebraic_g y     = r * sin::evaluate(theta) * phi;
            return array_p(list::make(ID_array, x, y, z));
        }
        default:
            rt.type_error();
        }
    }
    return nullptr;
}


array_p array::to_polar() const
// ----------------------------------------------------------------------------
//   Convert 2D or 3D vector to rectangular form
// ----------------------------------------------------------------------------
{
    array_g v = this;
    if (id mode = v->is_2Dor3D(false))
    {
        switch (mode)
        {
        case ID_To2DVector:
        {
            algebraic_g x = algebraic_p(v->at(0));
            algebraic_g y = algebraic_p(v->at(1));
            algebraic_g r = hypot::evaluate(x, y);
            algebraic_g a = atan2::evaluate(y, x);
            return array_p(list::make(ID_array, r, a));
        }

        case ID_To3DVector:
        {
            // Convert to cylindrical
            algebraic_g x = algebraic_p(v->at(0));
            algebraic_g y = algebraic_p(v->at(1));
            algebraic_g z = algebraic_p(v->at(2));
            algebraic_g r = hypot::evaluate(x, y);
            algebraic_g a = atan2::evaluate(y, x);
            return array_p(list::make(ID_array, r, a, z));
        }

        case ID_ToCylindrical:
        case ID_ToPolar:
            return v;

        case ID_ToSpherical:
        {
            algebraic_g r     = algebraic_p(v->at(0));
            algebraic_g theta = algebraic_p(v->at(1));
            algebraic_g phi   = algebraic_p(v->at(2));
            algebraic_g z = r * cos::evaluate(phi);
            r = r * sin::evaluate(phi);
            return array_p(list::make(ID_array, r, theta, z));
        }
        default:
            rt.type_error();
        }
    }
    return nullptr;
}


array_p array::to_cylindrical() const
// ----------------------------------------------------------------------------
//   Convert 3D vector to cylindrical form
// ----------------------------------------------------------------------------
{
    array_g v = this;
    if (id mode = v->is_2Dor3D(false))
    {
        switch (mode)
        {
        case ID_ToCylindrical:
            return v;

        case ID_To3DVector:
        {
            // Convert to cylindrical
            algebraic_g x = algebraic_p(v->at(0));
            algebraic_g y = algebraic_p(v->at(1));
            algebraic_g z = algebraic_p(v->at(2));
            algebraic_g r = hypot::evaluate(x, y);
            algebraic_g a = atan2::evaluate(y, x);
            return array_p(list::make(ID_array, r, a, z));
        }

        case ID_ToSpherical:
        {
            algebraic_g r     = algebraic_p(v->at(0));
            algebraic_g theta = algebraic_p(v->at(1));
            algebraic_g phi   = algebraic_p(v->at(2));
            algebraic_g z = r * cos::evaluate(phi);
            r = r * sin::evaluate(phi);
            return array_p(list::make(ID_array, r, theta, z));
        }
        default:
            rt.type_error();
        }
    }
    return nullptr;
}


array_p array::to_spherical() const
// ----------------------------------------------------------------------------
//   Convert 3D vector to cylindrical form
// ----------------------------------------------------------------------------
{
    array_g v = this;
    if (id mode = v->is_2Dor3D(false))
    {
        switch (mode)
        {
        case ID_ToSpherical:
            return v;

        case ID_To3DVector:
        {
            // Convert rectangular to cylindrical
            algebraic_g x = algebraic_p(v->at(0));
            algebraic_g y = algebraic_p(v->at(1));
            algebraic_g z = algebraic_p(v->at(2));
            algebraic_g rho2 = x*x + y*y;
            algebraic_g r = sqrt::evaluate(rho2 + z*z);
            algebraic_g theta = acos::evaluate(z / r);
            algebraic_g phi = acos::evaluate(x / sqrt::evaluate(rho2));
            if (y->is_negative(false))
                phi = -phi;
            return array_p(list::make(ID_array, r, phi, theta));
        }

        case ID_ToCylindrical:
        {
            algebraic_g r = algebraic_p(v->at(0));
            algebraic_g theta = algebraic_p(v->at(1));
            algebraic_g z = algebraic_p(v->at(2));
            algebraic_g phi = atan2::evaluate(r, z);
            r = sqrt::evaluate(r*r + z*z);
            return array_p(list::make(ID_array, r, theta, phi));
        }
        default:
            rt.type_error();
        }
    }
    return nullptr;
}


FUNCTION_BODY(ToCylindrical)
// ----------------------------------------------------------------------------
//   Convert vector to cylindrical coordinates
// ----------------------------------------------------------------------------
{
    if (array_p v = x->as<array>())
        if (array_p c = v->to_cylindrical())
            return c;
    if (!rt.error())
        rt.type_error();
    return nullptr;
}



FUNCTION_BODY(ToSpherical)
// ----------------------------------------------------------------------------
//   Convert vector to spherical coordinates
// ----------------------------------------------------------------------------
{
    if (array_p v = x->as<array>())
        if (array_p c = v->to_spherical())
            return c;
    if (!rt.error())
        rt.type_error();
    return nullptr;
}


COMMAND_BODY(To2DVector)
// ----------------------------------------------------------------------------
//  Convert two coordinates to a 2D vector
// ----------------------------------------------------------------------------
{
    algebraic_g x = rt.stack(1)->as_algebraic();
    algebraic_g y = rt.stack(0)->as_algebraic();
    if (x && y)
    {
        if (array_p a = array_p(list::make(ID_array, x, y)))
            if (rt.drop() && rt.top(a))
                return OK;
    }
    if (!rt.error())
        rt.type_error();
    return ERROR;
}


COMMAND_BODY(To3DVector)
// ----------------------------------------------------------------------------
//   Convert three coordinates ot a 3D vector
// ----------------------------------------------------------------------------
{
    algebraic_g x = rt.stack(2)->as_algebraic();
    algebraic_g y = rt.stack(1)->as_algebraic();
    algebraic_g z = rt.stack(0)->as_algebraic();
    if (x && y && z)
    {
        if (array_p a = array_p(list::make(ID_array, x, y, z)))
            if (rt.drop(2) && rt.top(a))
                return OK;
    }
    if (!rt.error())
        rt.type_error();
    return ERROR;
}


COMMAND_BODY(FromVector)
// ----------------------------------------------------------------------------
//   Convert a vector to its stack representation
// ----------------------------------------------------------------------------
{
    if (object_g obj = rt.pop())
    {
        if (array_g v = obj->as<array>())
        {
            if (v->is_2Dor3D(true))
                return OK;
            if (v->is_vector(nullptr, true, false))
                return OK;
        }
        rt.push(obj);
        rt.type_error();
    }
    return ERROR;
}


array_p array::transpose() const
// ----------------------------------------------------------------------------
//   Transpose an array without conjugating elements
// ----------------------------------------------------------------------------
{
    array_g a    = this;
    size_t  rows = 0, columns = 0;
    if (a->is_matrix(&rows, &columns, true))
        return array::from_stack(rows, columns, true);
    return nullptr;
}


FUNCTION_BODY(Transpose)
// ----------------------------------------------------------------------------
//   Convert an array to its transposed version
// ----------------------------------------------------------------------------
{
    if (array_p a = x->as<array>())
        return a->transpose();
    rt.type_error();
    return nullptr;
}


FUNCTION_BODY(TransConjugate)
// ----------------------------------------------------------------------------
//   Convert an array to its transposed / conjugate version
// ----------------------------------------------------------------------------
{
    if (array_p a = x->as<array>())
        return conj::evaluate(a->transpose());
    rt.type_error();
    return nullptr;
}



// ============================================================================
//
//    Arithmetic operations
//
// ============================================================================

array_p array::add_sub(array_r x, array_r y, bool sub)
// ----------------------------------------------------------------------------
//   Perform an addition or a subtraction of two vectors
// ----------------------------------------------------------------------------
{
    if (!x || !y)
        return nullptr;

    stack_depth_restore sdr;
    array::iterator xi = x->begin();
    array::iterator yi = y->begin();
    size_t          count  = 0;
    uint            xangles = 0;
    uint            yangles = 0;
    algebraic_g     xa, ya;
    id              xty = x->type();

    cleaner         purge;
    while (object_p xo = *xi++)
    {
        if (program::interrupted())
            return nullptr;

        object_p yo = *yi++;
        if (!yo)
        {
            rt.dimension_error();
            return nullptr;
        }
        xo = object::strip(xo);
        yo = object::strip(yo);
        xa = xo->as_extended_algebraic();
        ya = yo->as_extended_algebraic();
        if (!xa || !ya)
        {
            rt.type_error();
            return nullptr;
        }

        // Check if we have a 2D or 3D polar, cylindrical or spherical vector
        if (count < 3)
        {
            if (algebraic_g xu = xa->as<unit>())
                if (algebraic::adjust_angle(xu))
                    xangles |= (1 << count);
            if (algebraic_g yu = ya->as<unit>())
                if (algebraic::adjust_angle(yu))
                    yangles |= (1 << count);
        }
        count++;
    }

    object_p yo = *yi++;
    if (yo)
    {
        rt.dimension_error();
        return nullptr;
    }

    // Check if we actually deal with polar or cylindrical or spherical vectors
    if (count == 2 && (xangles == 2 || yangles == 2))
    {
        array_g xx = xangles == 2 ? x->to_rectangular() : +x;
        array_g yy = yangles == 2 ? y->to_rectangular() : +y;
        xx = add_sub(xx, yy, sub);
        if (yangles == 2)
            xx = xx->to_polar();
        return xx;
    }
    else if (count == 3)
    {
        bool xnonrect = (xangles == 2 || xangles == 6);
        bool ynonrect = (yangles == 2 || yangles == 6);
        if (xnonrect || ynonrect)
        {
            array_g xx = xnonrect ? x->to_rectangular() : +x;
            array_g yy = ynonrect ? y->to_rectangular() : +y;
            xx = add_sub(xx, yy, sub);
            if (yangles == 2)
                xx = xx->to_cylindrical();
            else if (yangles == 6)
                xx = xx->to_spherical();
            return xx;
        }
    }

    // Non-cylindrical / rectangular case
    xi = x->begin();
    yi = y->begin();
    for (uint i = 0; i < count; i++)
    {
        if (program::interrupted())
            return nullptr;
        xa = algebraic_p(object::strip(*xi++));
        ya = algebraic_p(object::strip(*yi++));
        xa = sub ? xa - ya : xa + ya;
        if (!xa || !rt.push(+xa))
            return nullptr;
    }

    // Normal rectangular case
    array_p result = array_p(list::list_from_stack(count, xty));
    result = purge(result);
    return result;
}


array_p array::mul(array_r x, array_r y)
// ----------------------------------------------------------------------------
//   Multiply two arrays
// ----------------------------------------------------------------------------
//  [[a b][c d]] * [x y]        = [a*x+b*y c*x+d*y]
//  [[a b][c d]] * [[e f][g h]] = [[a*e+b*g a*f+b*h][c*e+d*g c*f+d*h]]
//  [a*[e f] + b*[g h] c*[e f]+d*[g h]]
//  [[a*e a*f]+[b*g b*h] [c*e c*f]+[d*g d*h]]
//  [[a*e+b*g a*f+b*h][c*e+d*g c*f+d*h]]
//
{
    if (!x || !y)
        return nullptr;

    stack_depth_restore sdr;
    array::iterator xi = x->begin();
    array::iterator yi = y->begin();
    size_t          count  = 0;
    uint            xangles = 0;
    uint            yangles = 0;
    id              xty = x->type();
    algebraic_g     xa, ya;
    array_g         xrow;
    enum { UNKNOWN, MATRIX, VECTOR } matvec = UNKNOWN;

    cleaner         purge;
    while (object_p xo = *xi++)
    {
        if (program::interrupted())
            return nullptr;

        cleaner purge;
        xo = object::strip(xo);
        xa = xo->as_extended_algebraic();
        if (!xa)
        {
            rt.type_error();
            return nullptr;
        }

        xrow = xa->as<array>();
        if (xrow)
        {
            if (matvec == VECTOR)
            {
                rt.dimension_error();
                return nullptr;
            }

            // Need a dot product
            xa = array::dot(xrow, y);
            matvec = MATRIX;
        }
        else
        {
            object_p yo = *yi++;
            if (!yo || matvec == MATRIX)
            {
                rt.dimension_error();
                return nullptr;
            }
            yo = object::strip(yo);
            ya = yo->as_extended_algebraic();
            if (!ya)
            {
                rt.type_error();
                return nullptr;
            }

            // Check if 2D or 3D polar, cylindrical or spherical vector
            if (count < 3)
            {
                if (algebraic_g xu = xa->as<unit>())
                    if (algebraic::adjust_angle(xu))
                        xangles |= (1 << count);
                if (algebraic_g yu = ya->as<unit>())
                    if (algebraic::adjust_angle(yu))
                        yangles |= (1 << count);
            }
            xa = xa * ya;
            matvec = VECTOR;
        }
        xa = purge(xa);
        if (!xa || !rt.push(+xa))
            return nullptr;
        count++;
    }

    if (matvec != MATRIX)
    {
        object_p yo = *yi++;
        if (yo)
        {
            rt.dimension_error();
            return nullptr;
        }
    }

    // Check if we actually deal with polar or cylindrical or spherical vectors
    if (count == 2 && (xangles == 2 || yangles == 2))
    {
        rt.drop(count);
        array_g xx = xangles == 2 ? x->to_rectangular() : +x;
        array_g yy = yangles == 2 ? y->to_rectangular() : +y;
        xx = mul(xx, yy);
        if (yangles == 2)
            xx = xx->to_polar();
        return xx;
    }
    else if (count == 3)
    {
        bool xnonrect = (xangles == 2 || xangles == 6);
        bool ynonrect = (yangles == 2 || yangles == 6);
        if (xnonrect || ynonrect)
        {
            rt.drop(count);
            array_g xx = xnonrect ? x->to_rectangular() : +x;
            array_g yy = ynonrect ? y->to_rectangular() : +y;
            xx = mul(xx, yy);
            if (yangles == 2)
                xx = xx->to_cylindrical();
            else if (yangles == 6)
                xx = xx->to_spherical();
            return xx;
        }
    }

    // Normal rectangular case
    array_p result = array_p(list::list_from_stack(count, xty));
    result = purge(result);
    return result;
}




array_p operator+(array_r x, array_r y)
// ----------------------------------------------------------------------------
//   Add two arrays: do element-wise addition
// ----------------------------------------------------------------------------
//   This also works when adding matrices as vectors of vectors
//   As a result, this works with non-rectangular arrays, or [[[1]]] + [[[2]]]
{
    return array::add_sub(x, y, false);
}


array_p operator-(array_r x, array_r y)
// ----------------------------------------------------------------------------
//   Subtract two arrays: do element-wise subtraction
// ----------------------------------------------------------------------------
{
    return array::add_sub(x, y, true);
}


array_p operator*(array_r x, array_r y)
// ----------------------------------------------------------------------------
//   Multiply two arrays
// ----------------------------------------------------------------------------
//  [[a b][c d]] * [x y]        = [a*x+b*y c*x+d*y]
//  [[a b][c d]] * [[e f][g h]] = [[a*e+b*g a*f+b*h][c*e+d*g c*f+d*h]]
//  [a*[e f] + b*[g h] c*[e f]+d*[g h]]
//  [[a*e a*f]+[b*g b*h] [c*e c*f]+[d*g d*h]]
//  [[a*e+b*g a*f+b*h][c*e+d*g c*f+d*h]]
//
{
    return array::mul(x, y);
}

array_p operator/(array_r x, array_r y)
// ----------------------------------------------------------------------------
//   Divide two arrays
// ----------------------------------------------------------------------------
{
    array_g yi = y->invert();
    if (!yi)
        return nullptr;
    return array::mul(yi, x);
}
