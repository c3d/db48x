#ifndef ARRAY_H
#define ARRAY_H
// ****************************************************************************
//  array.h                                                       DB48X project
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

#include "arithmetic.h"
#include "functions.h"
#include "list.h"
#include "runtime.h"


GCP(array);

enum class echelon_mode : uint8_t
// ----------------------------------------------------------------------------
//   Describe which kind of echelon operation we request
// ----------------------------------------------------------------------------
{
    REF,
    RREF,
    RREFP,
    RREFMOD,
};


struct echelon_options
// ----------------------------------------------------------------------------
//   Parameters for echelon operations
// ----------------------------------------------------------------------------
{
    echelon_mode mode            = echelon_mode::RREF;
    bool         reduce_last_col = true;
};


struct echelon_result
// ----------------------------------------------------------------------------
//   Echelon operations return a matrix and a list of pivot points
// ----------------------------------------------------------------------------
{
    array_g matrix;
    list_g  pivots;
};


struct lu_result
// ----------------------------------------------------------------------------
//   LU decomposition gives three matrices as results
// ----------------------------------------------------------------------------
{
    array_g L;
    array_g U;
    array_g P;
};


struct eigen_result
// ----------------------------------------------------------------------------
//   Eigenvectors (as columns of a matrix) and eigenvalues (as a vector)
// ----------------------------------------------------------------------------
{
    array_g vectors;
    array_g values;
};


struct svd_result
// ----------------------------------------------------------------------------
//   Singular value decomposition, A = U·diag(S)·V
// ----------------------------------------------------------------------------
{
    array_g U;
    array_g V;
    array_g S;
};


enum class schur_mode { SCHUR, VALUES, VECTORS };

struct schur_result
// ----------------------------------------------------------------------------
//   Schur decomposition, A = Q·T·Qᴴ, or eigenvectors and eigenvalues
// ----------------------------------------------------------------------------
{
    array_g Q;
    array_g T;
};


struct qr_result
// ----------------------------------------------------------------------------
//   QR and LQ decompositions give three matrices as results
// ----------------------------------------------------------------------------
{
    array_g Q;
    array_g R;
    array_g P;
};


struct array : list
// ----------------------------------------------------------------------------
//   An array is a list with [ and ] as delimiters
// ----------------------------------------------------------------------------
{
    array(id type, gcbytes bytes, size_t len): list(type, bytes, len) {}

    static array_g map(algebraic_fn fn, array_r x, size_t recurse = SIZE_MAX)
    {
        return x->map(fn, recurse);
    }

    array_p map(algebraic_fn fn, size_t recurse = SIZE_MAX) const
    {
        return array_p(list::map(fn, recurse));
    }

    array_p map(arithmetic_fn fn, algebraic_r y, size_t recurse = SIZE_MAX) const
    {
        return array_p(list::map(fn, y, recurse));
    }

    array_p map(algebraic_r x, arithmetic_fn fn, size_t recurse = SIZE_MAX) const
    {
        return array_p(list::map(x, fn, recurse));
    }

    // Append data
    array_p append(array_p a) const     { return array_p(list::append(a)); }
    array_p append(object_p o) const    { return array_p(list::append(o)); }
    static array_p wrap(object_p o);

    // Check if vector or matrix, and push all elements on stack
    bool is_matrix(size_t *rows, size_t *columns,
                   bool push = true, bool striptags = true) const;
    bool is_vector(size_t *size,
                   bool push = true, bool striptags = true) const;
    bool is_matrix_or_vector(size_t *rows, size_t *columns,
                             bool push = true, bool striptags = true) const;
    id   is_2Dor3D(bool push = true) const;
    bool is_vector() const { return is_vector(nullptr, false); }
    bool is_matrix() const { return is_matrix(nullptr, nullptr, false); }
    list_p dimensions(bool expand = false) const;
    bool expand() const;
    static bool size_from_stack(size_t *rows, size_t *columns, uint level=0);
    static bool size_from_object(size_t *rows, size_t *columns, object_r obj);
    static array_p from_stack(size_t rows, size_t columns, bool transp=false);
    typedef object_p (*item_fn)(size_t rows, size_t columns,
                                size_t row, size_t column,
                                void *data);
    static array_p build(size_t rows, size_t columns,
                         item_fn items, void *data = nullptr);
    static array_p identity(size_t n);

    algebraic_p         determinant() const;
    algebraic_p         norm_square() const;
    algebraic_p         norm() const;
    array_p             invert() const;
    array_p             transpose() const;

    array_p             to_rectangular() const;
    array_p             to_polar() const;
    array_p             to_cylindrical() const;
    array_p             to_spherical() const;

    static bool         is_non_rectangular(id type)
    {
        return (type == ID_ToPolar       ||
                type == ID_ToCylindrical ||
                type == ID_ToSpherical);
    }

    static array_p      add_sub(array_r x, array_r y, bool sub);
    static array_p      mul(array_r x, array_r y);
    static algebraic_p  dot(array_r x, array_r y);
    static array_p      cross(array_r x, array_r y);
    static algebraic_p  one_norm(algebraic_r x, bool column);

    static result       add_row_or_column(bool columnist);
    static result       delete_row_or_column(bool columnist);
    static result       swap_row_or_column(bool columnist);

    static echelon_result row_echelon(array_r m, echelon_options opt);
    static object::result echelon_command(echelon_mode mode);
    static lu_result      lu_factorization(array_r m);
    static qr_result      qr_factorization(array_r m, bool lq);
    static eigen_result   eigen(array_r m, bool vectors);
    static svd_result     svd(array_r m, bool vectors);
    static schur_result   schur(array_r m, schur_mode mode);
    array_p               cholesky() const;

public:
    OBJECT_DECL(array);
    PARSE_DECL(array);
    RENDER_DECL(array);
    GRAPH_DECL(array);
    HELP_DECL(array);
};


array_p operator-(array_r x);
array_p operator+(array_r x, array_r y);
array_p operator-(array_r x, array_r y);
array_p operator*(array_r x, array_r y);
array_p operator/(array_r x, array_r y);

FUNCTION_MAT(det);
COMMAND_DECLARE_SPECIAL(dot,   algebraic, 2, PREC_DECL(MULTIPLICATIVE); );
COMMAND_DECLARE_SPECIAL(cross, algebraic, 2, PREC_DECL(MULTIPLICATIVE); );
COMMAND_DECLARE(ToArray, ~2);
COMMAND_DECLARE(FromArray, 1);
COMMAND_DECLARE(ConstantArray, 2);
COMMAND_DECLARE_FN(IdentityMatrix, 1);
COMMAND_DECLARE_FN(RandomMatrix, 1);
FUNCTION_MAT(Transpose);
FUNCTION_MAT(TransConjugate);
FUNCTION_MAT(ColumnNorm);
FUNCTION_MAT(RowNorm);

COMMAND_DECLARE(MatrixToColumns, 1);
COMMAND_DECLARE(MatrixToRows, 1);
COMMAND_DECLARE(ColumnsToMatrix, ~2);
COMMAND_DECLARE(RowsToMatrix, ~2);
COMMAND_DECLARE(AddColumn, 3);
COMMAND_DECLARE(AddRow, 3);
COMMAND_DECLARE(DeleteColumn, 2);
COMMAND_DECLARE(DeleteRow, 2);
COMMAND_DECLARE(ColumnSwap, 3);
COMMAND_DECLARE(RowSwap, 3);
COMMAND_DECLARE(REF, 1);
COMMAND_DECLARE(RREF, 1);
COMMAND_DECLARE(RREFP, 1);
COMMAND_DECLARE(RREFMOD, 1);
COMMAND_DECLARE(LU, 1);
COMMAND_DECLARE(QRFactorization, 1);
COMMAND_DECLARE(LQ, 1);
COMMAND_DECLARE(Cholesky, 1);
COMMAND_DECLARE(COND, 1);
#if CONFIG_MATRIX_DIAGONAL
COMMAND_DECLARE(FromDiagonal, 2);
COMMAND_DECLARE(ToDiagonal, 1);
#endif // CONFIG_MATRIX_DIAGONAL
COMMAND_DECLARE(EGV, 1);
COMMAND_DECLARE(EGVL, 1);
COMMAND_DECLARE(SVD, 1);
COMMAND_DECLARE(SVL, 1);
#if CONFIG_MATRIX_SCHUR
COMMAND_DECLARE(Schur, 1);
COMMAND_DECLARE(SRAD, 1);
#endif // CONFIG_MATRIX_SCHUR
#if CONFIG_MATRIX_ANALYSIS
COMMAND_DECLARE(SNRM, 1);
COMMAND_DECLARE(RANK, 1);
COMMAND_DECLARE(TRACE, 1);
#endif // CONFIG_MATRIX_ANALYSIS
COMMAND_DECLARE(LSQ, 2);
#if CONFIG_MATRIX_ANALYSIS
COMMAND_DECLARE(RSD, 3);
#endif // CONFIG_MATRIX_ANALYSIS
#if CONFIG_MATRIX_OPERATIONS
COMMAND_DECLARE(HILBERT, 1);
COMMAND_DECLARE(VANDERMONDE, 1);
COMMAND_DECLARE(HADAMARD, 2);
COMMAND_DECLARE(RCI, 3);
COMMAND_DECLARE(RCIJ, 4);
COMMAND_DECLARE(RDM, 2);
COMMAND_DECLARE(AXL, 1);
COMMAND_DECLARE(MAD, 1);
COMMAND_DECLARE(KER, 1);
COMMAND_DECLARE(IMAGE, 1);
COMMAND_DECLARE(BASIS, 1);
COMMAND_DECLARE(IBASIS, 2);
COMMAND_DECLARE(PMINI, 1);
COMMAND_DECLARE(SYLVESTER, 1);
COMMAND_DECLARE(LDUP, 1);
#endif // CONFIG_MATRIX_OPERATIONS
#if CONFIG_MATRIX_ISOMETRIES
COMMAND_DECLARE(GRAMSCHMIDT, 2);
COMMAND_DECLARE(ISOM, 1);
COMMAND_DECLARE(MKISOM, 2);
#endif // CONFIG_MATRIX_ISOMETRIES

COMMAND_DECLARE_FN(To2DVector, 2);
COMMAND_DECLARE_FN(To3DVector, 3);
FUNCTION_MAT(ToCylindrical);
FUNCTION_MAT(ToSpherical);
COMMAND_DECLARE(FromVector, 1);

#endif // ARRAY_H
