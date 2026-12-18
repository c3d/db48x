# Operations with Matrices and vectors

Some of the matrix commands are only built into the firmware of calculators
that have enough flash memory for them. Calculators with 1 MB of flash memory
only have the commands that existed before and the commands for eigenvalues
(`EGV`, `EGVL`), singular values (`SVD`, `SVL`), least squares (`LSQ`), the
Schur decomposition (`Schur`, `SRAD`) and diagonals (`→Diag`, `Diag→`). On
these calculators, the keys for the following commands in the `MatrixMenu`
report a "Not yet implemented" error:

* Matrix analysis: `RANK`, `TRACE`, `SNRM`, `RSD`
* Matrix operations: `HILBERT`, `VANDERMONDE`, `HADAMARD`, `RCI`, `RCIJ`,
  `RDM`, `AXL`, `MAD`, `KER`, `IMAGE`, `BASIS`, `IBASIS`, `PMINI`,
  `SYLVESTER`, `LDUP`
* Orthonormal bases and isometries: `GRAMSCHMIDT`, `ISOM`, `MKISOM`

Calculators with 2 MB of flash memory and the simulators have all the commands.

## →Array

Stack to Array Command: Returns a vector or matrix built from individual
elements placed on the stack and dimensions.

If the argument on the stack is a polynomial, `→Array` returns its
coefficient vector in descending degree order (the same layout `PRoot` and
`PCoef` use in [CompatiblePolynomials](#compatiblepolynomials) mode). This is
the usual way to obtain coefficients from a [NewStylePolynomials](#newstylepolynomials)
`PCoef` result. No stack items are consumed beyond the polynomial.

If the dimension is given as a positive integer, then `→Array` returns a
vector built from the given number of individual items.

```rpl
x y z 3 →Array
@ Expecting [ 'x' 'y' 'z' ]
```

The number of items can also be given as a list or array containing one or two
positive integers. If it contains one item, then `→Array` returns a vector:

```rpl
1.2 3.4 5.6 { 2.5 } →Array
@ Expecting [ 3.4 5.6 ]
```

If the list contains two items, the first one is the number of rows, the second
one the number of columns. Elements of the result array should be entered on the
stack in row order.

```rpl
1 2 3 4 5 6 [ 2 3 ] →Array
@ Expecting [[ 1 2 3 ] [ 4 5 6 ]]
```

## Array→

Array to Stack Command: Takes an array and returns its elements as separate
values. Also returns a list of the dimensions of the array.

If the argument is a vector, elements are placed on the stack with the first one
higher in the stack and the last one on the second level of the stack.

```rpl
[ 1 2 3 ] Array→ + + +
@ Expecting { 1 2 3 3 }
```

If the argument is a matrix, elements are placed on the stack in row order:

```rpl
[[1 2 3][4 5 6]] Array→ + + + + + +
@ Expecting { 1 2 3 4 5 6 2 3 }
```

## →Columns

Split an array into column vectors

If the input is a vector, `→Columns` returns the individual elements.

```rpl
[ 1 2 3 ] →Columns
4 →List
@ Expecting { 1 2 3 3 }
```

If the input is a matrix, `→Columns` returns the individual columns.

```rpl
[[ 1 2 3 ][ 4 5 6 ]] →Columns
4 →List
@ Expecting { [ 1 4 ] [ 2 5 ] [ 3 6 ] 3 }
```



## COL+

Insert Columns Command: Insert columns into an existing array. The `COL+`
command takes three arguments:
* an input array or list where the columns will be inserted
* the columns to insert
* the insertion position

If the input is a matrix, the columns can be an individual vector:

```rpl
[[ 1 2 3 ] [ 4 5 6 ]]  @ Input matrix
[ 22 33 ]              @ Column to insert
2                      @ Insertion position
COL+
@ Expecting [[ 1 22 2 3 ] [ 4 33 5 6 ]]
```

or a matrix with the same number of rows:

```rpl
[[ 1 2 3 ] [ 4 5 6 ]]  @ Input matrix
[ [22 33 ] [ 44 55 ] ] @ Columns to insert
2                      @ Insertion position
COL+
@ Expecting [[ 1 22 33 2 3 ] [ 4 44 55 5 6 ]]
```

If the input is a vector, then the columns can be an individual value:

```rpl
[ 1 2 3 ]  @ Input vector
4          @ Value to insert
2          @ Insertion position
COL+
@ Expecting [ 1 4 2 3 ]
```

The columns can also be another vector:

```rpl
[ 1 2 3 ]  @ Input vector
[ 4 5 ]    @ Values to insert
2          @ Insertion position
COL+
@ Expecting [ 1 4 5 2 3 ]
```


## COL-

Delete Columns Command: Deletes one or more columns from an array.

The `COL-` command takes an input array and a column index in the array, and
returns the array with the given column removed in level 2, and the removed
column as a vector in level 1.

```rpl
[[11 12 13 14 15 16]
 [21 22 23 24 25 26]
 [31 32 33 34 35 36]]
3 COL-
2 →List
@ Expecting { [[ 11 12 14 15 16 ] [ 21 22 24 25 26 ] [ 31 32 34 35 36 ]] [ 13 23 33 ] }
```

Multiple columns can be removed by giving the first one and the number of
columns to remove. Level 1 then contains the removed columns as a matrix.

```rpl
[[11 12 13 14 15 16]
 [21 22 23 24 25 26]
 [31 32 33 34 35 36]]
[ 3 2 ] COL-
2 →List
@ Expecting { [[ 11 12 15 16 ] [ 21 22 25 26 ] [ 31 32 35 36 ]] [[ 13 14 ] [ 23 24 ] [ 33 34 ]] }
```

If the input is a vector, level 1 contains the removed element.
An index outside of the array causes a `Bad argument value` error.

## Columns→

Columns to Matrix Command: Transforms a series of column vectors and a column
count into a matrix containing those columns, or transforms a sequence of
numbers and an element count into a vector with those numbers as elements.

```rpl
[ 1 2 ]
[ 4 5 ]
[ 7 8 ]
3 Columns→
@ Expecting [[ 1 4 7 ] [ 2 5 8 ]]
```

If the individual values are not arrays, then a vector is produced:

```rpl
1 2 3 4
4 Columns→
@ Expecting [ 1 2 3 4 ]
```

If not all vectors have the same length, the number of rows of the array
returned by `Columns→` is the maximum size of all input vectors, and the
remaining elements are padded with `0`.

```rpl
[ 1     ]
[ 2 3 4 ]
[ 5 6   ]
3 Columns→
@ Expecting [[ 1 2 5 ] [ 0 3 6 ] [ 0 4 0 ]]
```


## →Rows

Split an array into row vectors

If the input is a vector, `→Rows` returns the individual elements.

```rpl
[ 1 2 3 ] →Rows
4 →List
@ Expecting { 1 2 3 3 }
```

If the input is a matrix, `→Rows` returns the individual rows.

```rpl
[[ 1 2 3 ][ 4 5 6 ]] →Rows
3 →List
@ Expecting { [ 1 2 3 ] [ 4 5 6 ] 2 }
```



## ROW+

Insert Rows Command: Insert rows into an existing array. The `ROW+`
command takes three arguments:
* an input array or list where the rows will be inserted
* the rows to insert
* the insertion position, which can be one past the last row to append

If the input is a matrix, the rows can be an individual vector:

```rpl
[[ 1 2 3 ] [ 4 5 6 ]]  @ Input matrix
[ 22 33 44 ]           @ Row to insert
2                      @ Insertion position
ROW+
@ Expecting [[ 1 2 3 ] [ 22 33 44 ] [ 4 5 6 ]]
```

or a matrix with the same number of columns:

```rpl
[[ 1 2 3 ] [ 4 5 6 ]]                @ Input matrix
[ [ 22 33 44 ] [ 55 66 77 ] ]        @ Rows to insert
3                                    @ Insertion position
ROW+
@ Expecting [[ 1 2 3 ] [ 4 5 6 ] [ 22 33 44 ] [ 55 66 77 ]]
```

If the input is a vector, then the rows can be an individual value:

```rpl
[ 1 2 3 ]  @ Input vector
4          @ Value to insert
2          @ Insertion position
ROW+
@ Expecting [ 1 4 2 3 ]
```

The rows can also be another vector:

```rpl
[ 1 2 3 ]  @ Input vector
[ 4 5 ]    @ Values to insert
2          @ Insertion position
ROW+
@ Expecting [ 1 4 5 2 3 ]
```

## ROW-

Delete Rows Command: Deletes one or more rows from an array.

The `ROW-` command takes an input array and a row index in the array, and
returns the array with the given row removed in level 2, and the removed row
in level 1.

```rpl
[[11 12 13 14 15 16]
 [21 22 23 24 25 26]
 [31 32 33 34 35 36]]
3 ROW-
2 →List
@ Expecting { [[ 11 12 13 14 15 16 ] [ 21 22 23 24 25 26 ]] [ 31 32 33 34 35 36 ] }
```

Multiple rows can be removed by giving the first one and the number of
rows to remove. Level 1 then contains the removed rows as a matrix.

```rpl
[[11 12 13 14 15 16]
 [21 22 23 24 25 26]
 [31 32 33 34 35 36]]
[ 2 2 ] ROW-
2 →List
@ Expecting { [[ 11 12 13 14 15 16 ]] [[ 21 22 23 24 25 26 ] [ 31 32 33 34 35 36 ]] }
```

If the input is a vector, level 1 contains the removed element.
An index outside of the array causes a `Bad argument value` error.

## Rows→

Rows to Matrix Command: Transforms a series of row vectors and a row
count into a matrix containing those rows, or transforms a sequence of
numbers and an element count into a vector with those numbers as elements.

```rpl
[ 1 2 ]
[ 4 5 ]
[ 7 8 ]
3 Rows→
@ Expecting [[ 1 2 ] [ 4 5 ] [ 7 8 ]]
```

If the individual values are not arrays, then a vector is produced:

```rpl
1 2 3 4
4 Rows→
@ Expecting [ 1 2 3 4 ]
```

If not all vectors have the same length, a non-rectangular array will be
produced. Unlike `Rows→`, no padding with `0` will occur for missing elements.

```rpl
[ 1     ]
[ 2 3 4 ]
[ 5 6   ]
3 Rows→
@ Expecting [[ 1 ] [ 2 3 4 ] [ 5 6 ]]
```

## TODIAG
Extract diagonal elements from a matrix


## FROMDIAG
Create a matrix with the given diagonal elements



## AXL

Convert an array to a list, or a list to an array.

A vector becomes a list with the same elements, and a matrix becomes a list
containing one list per row. Conversely, a list of values becomes a vector,
and a list of lists with the same size becomes a matrix. If the lists do not
all have the same size, the command reports an `Invalid dimension` error.

`[[A]]` → `{ { A } }`

`{ { A } }` → `[[A]]`

```rpl
[[1 2][3 4]] AXL
@ Expecting { { 1 2 } { 3 4 } }
```

```rpl
{ { 1 2 } { 3 4 } } AXL
@ Expecting [[ 1 2 ] [ 3 4 ]]
```

See also: `→Array`, `Array→`, `→List`, `List→`.


## BASIS

Basis of the vector space spanned by a list of vectors.

The command takes a list of vectors with the same size, or a matrix where each
row is a vector. It returns a list of linearly independent vectors spanning the
same space. The number of vectors in the result is the dimension of the space,
which is also the rank of the matrix. The vectors are the non-zero rows of the
row-reduced echelon form given by `RREF`.

`{ V₁ … Vₙ }` → `{ B₁ … Bₖ }`

```rpl
{ [1 2 3] [1 1 1] [2 3 4] } BASIS
@ Expecting { [ 1 0 -1 ] [ 0 1 2 ] }
```

See also: `IBASIS`, `IMAGE`, `KER`, `RREF`, `RANK`.


## Cholesky

Cholesky factorization of a square positive-definite matrix `A`.

Returns the upper-triangular matrix `U` such that `A = Uᵀ·U`. For a complex
hermitian matrix, the result is such that `A = Uᴴ·U`.

If the matrix is not symmetric (or not hermitian when it is complex), or if it
is not positive definite, the command reports an `Argument outside domain`
error. Integer, fraction and symbolic coefficients must match exactly. Decimal
coefficients may differ by rounding errors, up to a few units in the last
digits of the current `Precision`.

`A` → `U`

```rpl
[[4 12 -16][12 37 -43][-16 -43 98]] Cholesky
@ Expecting [[ 2. 6. -8. ] [ 0 1. 5. ] [ 0 0 3. ]]
```

See also: `LU`, `QRFactorization`, `LQ`, `DET`, `INV`.


## ColumnNorm
Column norm (one norm) of a matrix


## COND

Column-norm condition number of a square matrix `A`.

The result is the product of the column norm of `A` by the column norm of its
inverse. A large condition number indicates that the matrix is close to being
singular, and that solving linear systems with it loses precision. With exact
input, the result is exact.

`A` → `ColumnNorm(A)·ColumnNorm(A⁻¹)`

```rpl
[[1 2][3 4]] COND
@ Expecting 21
```

See also: `ColumnNorm`, `RowNorm`, `INV`, `DET`.


## RowNorm
Row norm (infinity norm) of a matrix


## Norm

Euclidean norm of a vector of matrix


## ConstantArray

Returns a constant array, defined as an array whose elements all have the same
value.

The constant value is an object taken from argument 2/level 1. The resulting
array is either a new array, or an existing array with its elements replaced by
the constant, depending on the object in argument 1/level 2.

* Creating a new array: If level 2 contains a list of one or two integers, `CON`
  returns a new array. If the list contains a single integer `n`, `CON` returns
  a constant vector with `n` elements. If the list contains two integers `n` and
  `m`, `CON` returns a constant matrix with `n` rows and `m` columns.

* Replacing the elements of an existing array: If level 2 contains an array,
  `CON` returns an array of the same dimensions, with each element equal to the
  constant.

* If level 2 contains a name, the name must identify a variable that contains a
  valid input for `con`, such as an array. In this case, the content of the
  variable is replaced with the value generated by `CON`

`n` `k` ▶ `[ k ... k ]`

`{ n }` `k` ▶ `[ k ... k ]`

`{ n m }` `k` ▶ `[ [ k ... k ] [ k ... k ] ... [ k ... k ] ]`

`[ vec ]` `k` ▶ `[ k ... k]`

`[ [ mat ] ]` `k` ▶ `[ [ k ... k ]]`

`'name'` `k` ▶



## Cond
Column norm condition number of a matrix


## Cross
Cross produce of vectors


## CSWP
Swap two columns in an array or vector. The `CSWP` command takes an array and
two column numbers.

If the input is a vector, then the elements at the given index are swapped with
one another, much like `RSWP`.

```rpl
[11 22 33 44 55] 2 3 CSWP
@ Expecting [ 11 33 22 44 55 ]
```

If the input is an array with more than one dimension, then the columns at the
given index are swapped with one another:

```rpl
[[ 11 12 13 14 ]
 [ 21 22 23 24 ]
 [ 31 32 33 34 ]]
1 4 CSWP
@ Expecting [[ 14 12 13 11 ] [ 24 22 23 21 ] [ 34 32 33 31 ]]
```

As an extension relative to HP's implementation, the command also works with
lists.

```rpl
{ { "A" 2 } { "C" 4 "X" } }
1 2 CSWP
@ Expecting { { 2 "A" } { 4 "C" "X" } }
```

## Determinant

Compute the determinant of a matrix

## DOT

Internal product (dot product) of vectors


## ToDiagonal

Extract the main diagonal of a matrix as a vector. The matrix does not need to
be square.

`M` → `V`

```rpl
[[1 2 3][4 5 6][7 8 9]] →Diag
@ Expecting [ 1 5 9 ]
```

See also: `FromDiagonal`, `Idn`.


## FromDiagonal

Build a matrix with the elements of a vector on its main diagonal, and zeroes
elsewhere. The dimensions are given either as a single number for a square
matrix, or as a list containing the number of rows and columns. Extra
elements in the vector are ignored, and missing elements are set to zero.

`V` `Dims` → `M`

```rpl
[1 2] { 2 3 } Diag→
@ Expecting [[ 1 0 0 ] [ 0 2 0 ]]
```

See also: `ToDiagonal`, `Idn`, `Con`.


## EGV

Compute the eigenvectors and eigenvalues of a square matrix `A`.

Returns a matrix `V` with the eigenvectors as columns, and a vector `D` with
the corresponding eigenvalues, such that `A·V = V·diag(D)`. Like on the
HP50G, the eigenvalues are not sorted, and each eigenvector is scaled so that
its component with the largest magnitude is 1. The results may be complex even
if the input matrix is real.

The eigenvalues are in the order in which they appear on the diagonal of the
Schur decomposition given by `Schur`. For matrices larger than 2×2, that order
depends on rounding during the computation, so it may differ from the order
given by an HP50G, which computes with 12 digits.

`A` → `V` `D`

```rpl
[[4 3][2 1]] EGV DROP 1 COL- NIP
@ Expecting [ 1 0.45742 71077 56 ]
```

See also: `EGVL`, `Schur`, `SRAD`, `SVD`, `FromDiagonal`.


## EGVL

Compute the eigenvalues of a square matrix `A`.

Returns a vector with the eigenvalues in the same order as `EGV`. The
eigenvalues of a real matrix that is not symmetric may be complex.

Eigenvalues that are negligible for the current `Precision` are replaced with
an exact zero. An HP50G returns the rounding residue instead, for example
`-6.7E-14` for the last eigenvalue in the example below.

`A` → `D`

```rpl
[[1 2 3][4 5 6][7 8 9]] EGVL 3 GET
@ Expecting 0.
```

See also: `EGV`, `SVL`.


## GRAMSCHMIDT

Orthonormal basis of a vector space for a given inner product, using the
Gram-Schmidt process.

The first argument is the basis, given as a matrix where each row is a vector,
or as a vector of values. The second argument is a program computing the inner
product: it takes two values and returns a number. The result has the same
shape as the basis. Its vectors are orthogonal to one another, and their norm
for the inner product is 1.

`[ V₁ … Vₙ ]` `« Program »` → `[ E₁ … Eₙ ]`

```rpl
[[3 4][1 0]] « DOT » GRAMSCHMIDT
@ Expecting [[ 0.6 0.8 ] [ 0.8 -0.6 ]]
```

The results are numerical, where an HP50G in exact mode returns expressions
such as `1/√2`. If the vectors are not independent, the command reports an
`Argument outside domain` error, where an HP50G returns a row of `?`. The example of the HP50G with polynomials,
where the inner product is an integral, requires a symbolic integration that
`Integrate` does not perform.

See also: `QRFactorization`, `BASIS`, `DOT`, `Norm`.


## HADAMARD

Element by element product of two arrays.

The two arrays must be two vectors or two matrices with the same dimensions.
Each element of the result is the product of the elements at the same position
in the two arguments.

`A` `B` → `C`

```rpl
[[1 2][3 4]] [[5 6][7 8]] HADAMARD
@ Expecting [[ 5 12 ] [ 21 32 ]]
```

See also: `DOT`, `Cross`.


## HILBERT

Build the Hilbert matrix of order `n`.

The element at row `i` and column `j` is `1/(i+j-1)`. The result contains exact
fractions. Hilbert matrices are symmetric, positive definite and increasingly
ill-conditioned as `n` grows, which makes them a classical test for linear
algebra algorithms. Use `→Num` to get a decimal matrix.

`n` → `H`

```rpl
3 HILBERT
@ Expecting [[ 1 ¹/₂ ¹/₃ ] [ ¹/₂ ¹/₃ ¹/₄ ] [ ¹/₃ ¹/₄ ¹/₅ ]]
```

See also: `VANDERMONDE`, `COND`, `IdentityMatrix`, `ConstantArray`.


## IBASIS

Basis of the intersection of two vector spaces.

Each of the two arguments describes a vector space as a list of vectors, or as
a matrix where each row is a vector. The result is a list of vectors forming a
basis of the space of vectors that belong to both. Like on the HP50G, the
command returns nothing when the two spaces only share the null vector.

`{ U₁ … Uₙ }` `{ V₁ … Vₘ }` → `{ B₁ … Bₖ }`

```rpl
{ [1 0 0] [0 1 0] } { [1 1 0] [0 0 1] } IBASIS
@ Expecting { [ 1 1 0 ] }
```

See also: `BASIS`, `IMAGE`, `KER`.


## IdentityMatrix

Identity Matrix Command: Returns an identity matrix, that is, a square matrix
with its diagonal elements equal to 1 and its off-diagonal elements equal to 0.

The result is either a new square matrix, or an existing square matrix with its
elements replaced by the elements of the identity matrix, according to the
argument.

* Creating a new matrix: If the argument is an integer `n`, a new real identity
  matrix is returned, with its number of rows and number of columns equal to
  `n`.

* Replacing the elements of an existing matrix: If the argument is a square
  matrix, an identity matrix of the same dimensions is returned.

* Generating the identity matrix for a vector: If the argument is a vector with
  `n` elements, an identity matrix with `n` rows and `n` columns is created.

* If the argument is a name, the name must identify a variable containing on of the valid inputs. In this case, it is replaced with the result.


`n`  ▶ `IDN(n)`

`{ n }` ▶ `IDN(n)`

`{ n n }`  ▶ `IDN(n)`

`[ n-vec ]` ▶ `IDN(n)`

`[[ nxn-mat ]]` ▶ `IDN(n)`

`'name'` ▶


## IMAGE

Basis of the image of a matrix.

The image of a matrix `A` is the space of all vectors `A·X`, which is the space
spanned by the columns of `A`. The result is a list of linearly independent
vectors spanning that space. The number of vectors is the rank of the matrix.

`A` → `{ B₁ … Bₖ }`

```rpl
[[1 1 2][2 1 3][3 1 4]] IMAGE
@ Expecting { [ 1 0 -1 ] [ 0 1 2 ] }
```

See also: `KER`, `BASIS`, `IBASIS`, `RANK`.


## ISOM

Elements of an isometry of the plane or of space, given by a `2×2` or `3×3`
orthogonal matrix.

Like on the HP50G, the command returns two values. The last one is 1 for a
direct isometry, which preserves orientation, and -1 for an indirect one. The
first one depends on the kind of isometry:

* For a rotation of the plane, the angle of the rotation.
* For a rotation of space, a list `{ Axis Angle }` containing a vector along
  the axis of the rotation, and the angle around that vector. For the identity
  matrix, the list only contains a null angle.
* For a reflection, a vector normal to the line or plane of the reflection.
* For the other indirect isometries of space, a list `{ Axis Angle }` for a
  rotation followed by a reflection in the plane normal to its axis.

The angle is in the current angle mode. If the matrix is not orthogonal, the
command reports a `Bad argument type` error like the HP50G.

`A` → `Elements` `Sign`

```rpl
DEG [[0 -1][1 0]] ISOM DROP
@ Expecting 90 °
```

```rpl
[[0 1][1 0]] ISOM DROP
@ Expecting [ -1 1 ]
```

The angles are numerical, where an HP50G in exact mode returns expressions
such as `2·π/3`.

See also: `MKISOM`, `DET`, `EGV`.


## JORDAN


## KER

Basis of the kernel of a matrix.

The kernel, or null space, of a matrix `A` is the space of all vectors `X` such
that `A·X=0`. The result is a list of linearly independent vectors spanning
that space. It is an empty list if only the null vector is in the kernel, which
is the case for a square matrix that can be inverted.

With `n` columns, the number of vectors in the kernel is `n` minus the rank of
the matrix. In a least squares adjustment, a non-empty kernel of the design
matrix indicates a datum defect: the vectors of the kernel are the combinations
of parameters that the observations cannot determine.

`A` → `{ B₁ … Bₖ }`

```rpl
[[1 1 2][2 1 3][3 1 4]] KER
@ Expecting { [ 1 1 -1 ] }
```

See also: `IMAGE`, `BASIS`, `IBASIS`, `RANK`, `LSQ`.


## LQ

LQ factorization of an `m×n` matrix `A`.

Returns `L`, `Q`, and a permutation matrix `P` such that `P·A = L·Q`.
`L` is an `m×n` lower-trapezoidal matrix and `Q` is an `n×n` orthogonal
matrix. The implementation uses Householder reflections with row pivoting:
like on the HP50G, at each step, the remaining row with the largest norm is
selected, so that the diagonal of `L` has decreasing magnitude.
The matrix must be numerical. For a complex matrix, `Q` is unitary, and like
on the HP50G, the diagonal of `L` is real.

`A` → `L` `Q` `P`

```rpl
[[1 2 3][4 5 6]] LQ NIP NIP
@ Expecting [[ 0 1 ] [ 1 0 ]]
```

See also: `QRFactorization`, `LU`, `Cholesky`.


## LSQ

Minimum norm least squares solution of the linear system `A·X=B`.

`B` is a vector or a matrix with as many rows as the matrix `A`. The result
`X` minimizes the Euclidean norm of the residual `B-A·X`:

* When the system is overdetermined (more rows than columns), `X` is the
  least squares solution, as used for adjustments and regressions.
* When the system is underdetermined (more columns than rows), or when `A`
  does not have full rank, `X` is the solution with the smallest norm.
* When `A` is a square non-singular matrix, `X` is the solution of the system.

Like on the HP50G, the arguments are `B` then `A`. The implementation uses
the singular value decomposition given by `SVD` to compute the pseudo-inverse
of `A`. The arrays must be numerical, and can be real or complex.

`B` `A` → `X`

```rpl
[6 5 7 10] [[1 1][1 2][1 3][1 4]] LSQ
@ Expecting [ 3.5 1.4 ]
```

See also: `RSD`, `RANK`, `SVD`, `QRFactorization`.


## LU

Crout LU factorization with partial pivoting for a square matrix `A`.

Returns `L`, `U`, and a permutation matrix `P` such that `P·A = L·U`.
`L` is lower triangular, `U` is upper triangular with ones on its diagonal,
and `P` records the row exchanges performed during pivoting.

`M` → `L` `U` `P`

```rpl
[[-1 2 5][3 1 -2][7 6 5]] LU 3 →List
@ Expecting { [[ 7 0 0 ] [ -1 2 ⁶/₇ 0 ] [ 3 -1 ⁴/₇ -1 ]] [[ 1 ⁶/₇ ⁵/₇ ] [ 0 1 2 ] [ 0 0 1 ]] [[ 0 0 1 ] [ 1 0 0 ] [ 0 1 0 ]] }
```

See also: `REF`, `RREF`, `QRFactorization`, `DET`, `INV`, `LSQ`.


## MAD

Matrix adjoint and determinant. For a square matrix `A` of order `n`, this
command returns four values:

* The determinant of `A`
* The inverse of `A`
* A list of `n` matrices, which are the coefficients of the adjoint of
  `x·I-A` seen as a polynomial in `x`, starting with the highest degree. The
  first one is always the identity matrix.
* The characteristic polynomial of `A`, as an expression of the current
  algebra variable, which is `x` by default.

The computation uses the Faddeev-LeVerrier algorithm. With integer, fraction or
symbolic values, the results are exact. Like on the HP50G, a singular matrix
is not an error: the determinant is zero and the inverse is filled with `∞`.

`A` → `Det` `A⁻¹` `{ M₁ … Mₙ }` `P`

```rpl
[[1 2][3 4]] MAD
@ Expecting 'x↑2-5·x-2'
```

```rpl
[[1 2][3 4]] MAD DROP
@ Expecting { [[ 1 0 ] [ 0 1 ]] [[ -4 2 ] [ 3 -1 ]] }
```

See also: `DET`, `INV`, `TRACE`, `EGVL`, `Schur`.


## MKISOM

Build the matrix of an isometry of the plane or of space from its elements.
This is the reverse of `ISOM`, and it takes the same two values:

* An angle and 1 for a rotation of the plane.
* A list `{ Axis Angle }` and 1 for a rotation of space around a vector.
* A vector with two or three coordinates and -1 for the reflection in the line
  or plane normal to that vector.
* A list `{ Axis Angle }` and -1 for a rotation of space followed by the
  reflection in the plane normal to its axis.

The angle is in the current angle mode, unless it has a unit. The vectors do
not need to be normalized.

`Elements` `Sign` → `A`

```rpl
DEG 90 1 MKISOM
@ Expecting [[ 0 -1 ] [ 1 0 ]]
```

```rpl
[3 4] -1 MKISOM
@ Expecting [[ ⁷/₂₅ -²⁴/₂₅ ] [ -²⁴/₂₅ -⁷/₂₅ ]]
```

See also: `ISOM`, `IdentityMatrix`, `Cross`.


## PMINI

Minimal polynomial of a square matrix.

The minimal polynomial of a matrix `A` is the polynomial `P` of lowest degree,
with a leading coefficient equal to 1, such that `P(A)` is the null matrix. It
divides the characteristic polynomial returned by `MAD`, and has the same
roots, which are the eigenvalues of `A`. The two polynomials are identical
when all the eigenvalues are distinct.

The result is an expression of the current algebra variable, which is `x` by
default. With integer, fraction or symbolic values, the result is exact.

An HP50G returns a matrix showing the steps of the computation instead, where
the minimal polynomial is the last element of the first row that only contains
zeroes before it.

`A` → `P`

```rpl
[[2 0 0][0 2 0][0 0 3]] PMINI
@ Expecting 'x↑2-5·x+6'
```

See also: `MAD`, `EGVL`, `KER`.


## QRFactorization

QR factorization of an `m×n` matrix `A`.

Returns `Q`, `R`, and a permutation matrix `P` such that `A·P = Q·R`.
`Q` is an `m×m` orthogonal matrix and `R` is an `m×n` upper-trapezoidal
matrix. The implementation uses Householder reflections with column pivoting:
like on the HP50G, at each step, the remaining column with the largest norm is
selected, so that the diagonal of `R` has decreasing magnitude.
The matrix must be numerical. For a complex matrix, `Q` is unitary, and like
on the HP50G, the diagonal of `R` is real.

Unlike on the HP50G, this command cannot be spelled `QR`, because `qr` is the
name of a variable in the heat transfer equations of the equation library.
The `QR` key in the matrix menu invokes it.

`A` → `Q` `R` `P`

```rpl
[[12 -51 4][6 167 -68][-4 24 -41]] QRFactorization NIP NIP
@ Expecting [[ 0 0 1 ] [ 1 0 0 ] [ 0 1 0 ]]
```

See also: `LQ`, `LU`, `Cholesky`, `LSQ`.


## RANK

Rank of a matrix `A`, which is the number of its singular values that are not
negligible for the current `Precision`.

Like on the HP50G, the rank is computed numerically, so the matrix must be
numerical. It can be real or complex. The rank of `[[1 ⅈ][ⅈ -1]]` is 1, while
an HP50G in exact mode reports 2 for that matrix.

`A` → `Rank`

```rpl
[[1 2 3][4 5 6][7 8 9]] RANK
@ Expecting 2
```

See also: `SVL`, `LSQ`, `DET`, `COND`.


## RandomMatrix

Returns an array containing random integer values between -9 and 9.


## RCI

Multiply a row of a matrix by a constant.

The command takes a matrix, a factor and a row number, and returns the matrix
where the given row was multiplied by the factor. This is one of the elementary
row operations used in Gaussian elimination. Like on the HP50G, the command
also accepts a vector, and multiplies one of its components.

`A` `Factor` `Row` → `B`

```rpl
[[1 2][3 4]] 5 2 RCI
@ Expecting [[ 1 2 ] [ 15 20 ]]
```

See also: `RCIJ`, `RSWP`, `REF`, `RREF`.


## RCIJ

Multiply a row of a matrix by a constant and add it to another row.

The command takes a matrix, a factor and two row numbers `i` and `j`. It
returns the matrix where row `j` was replaced with the sum of row `j` and of
row `i` multiplied by the factor. Row `i` is unchanged. This is one of the
elementary row operations used in Gaussian elimination.

`A` `Factor` `i` `j` → `B`

```rpl
[[1 2][3 4]] -3 1 2 RCIJ
@ Expecting [[ 1 2 ] [ 0 -2 ]]
```

See also: `RCI`, `RSWP`, `REF`, `RREF`.


## RDM

Change the dimensions of an array.

The command takes an array and its new dimensions, given as a list `{ n }`
for a vector, or as a list `{ rows columns }` for a matrix. The elements are taken from the original array in row order. If the new
array is larger, it is filled with zeroes. If it is smaller, the remaining
elements are dropped.

`A` `{ rows columns }` → `B`

```rpl
[1 2 3 4 5 6] { 2 3 } RDM
@ Expecting [[ 1 2 3 ] [ 4 5 6 ]]
```

```rpl
[[1 2][3 4]] { 3 3 } RDM
@ Expecting [[ 1 2 3 ] [ 4 0 0 ] [ 0 0 0 ]]
```

See also: `SIZE`, `→Array`, `ConstantArray`, `TRN`.


## REF
Reduce a matrix to echelon form (upper triangular) using Gaussian elimination.
Requires symbolic results.

`M` `REF` → `M'`

See also: `RREF`, `RREFP`.


## RREF
Fully reduce a matrix to row-reduced echelon form using Gauss-Jordan elimination.
For an augmented system matrix, the coefficient block becomes an identity and the
extra column holds the solution. Requires symbolic results.

`M` `RREF` → `M'`

```rpl
[[3 4 5][5 6 7]] RREF
@ Expecting [[ 1 0 -1 ] [ 0 1 2 ]]
```

See also: `REF`, `RREFP`.


## RREFP
Row-reduced echelon form with pivot list. Returns the pivot values and a matrix
whose coefficient block is diagonal but not necessarily scaled to 1. DB48X uses
`RREFP` because commands are case-insensitive and the HP50G name `rref` would
collide with `RREF`. Requires symbolic results.

`M` `RREFP` → `{ pivots }` `M'`

```rpl
[[2 1][3 4]] RREFP 2 →List
@ Expecting { { 10 5 } [[ 10 0 ] [ 0 5 ]] }
```

See also: `RREF`, `REF`, `RREFMOD`.


## RREFMOD
Modular row-reduced echelon form (reduction modulo the current CAS modulus).
Requires symbolic results.


## EchelonFormKeepLastColumn

When set, `RREF` and `RREFP` reduce the coefficient block but leave the last
column unnormalizedw. The last column is still updated by row operations on the
rest of the matrix. The inverse flag is `EchelonFormReduceLastColumn`.

This corresponds to HP50G system flag −126.

## EchelonFormReduceLastColumn

When set, `RREF` and `RREFP` reduce the coefficient block including the last column. The inverse flag is `EchelonFormKeepLastColumn`.

## RSD

Residual `B-A·Z` of the linear system `A·X=B` for an approximate solution `Z`.

`B` and `Z` are both vectors or both matrices. This is typically used after
`LSQ` to get the residuals of a least squares adjustment, or to refine the
solution of a linear system.

`B` `A` `Z` → `B-A·Z`

```rpl
[6 5 7 10] [[1 1][1 2][1 3][1 4]] [3.5 1.4] RSD
@ Expecting [ 1.1 -1.3 -0.7 0.9 ]
```

See also: `LSQ`.


## RSWP
Swap two rows in an array or vector. The `RSWP` command takes an array and
two column numbers.

If the input is a vector, then the elements at the given index are swapped with
one another, much like `CSWP`.

```rpl
[11 22 33 44 55] 2 3 RSWP
@ Expecting [ 11 33 22 44 55 ]
```

If the input is an array with more than one dimension, then the columns at the
given index are swapped with one another:

```rpl
[[ 11 12 13 14 ]
 [ 21 22 23 24 ]
 [ 31 32 33 34 ]]
1 2 RSWP
@ Expecting [[ 21 22 23 24 ] [ 11 12 13 14 ] [ 31 32 33 34 ]]
```

As an extension relative to HP's implementation, the `RSWP` command also works with
lists.

```rpl
{ { "A" 2 } { "C" 4 "X" } }
1 2 RSWP
@ Expecting { { "C" 4 "X" } { "A" 2 } }
```



## Schur

Schur decomposition of a square matrix `A`.

Returns a unitary matrix `Q` and a matrix `T` such that `A = Q·T·Qᴴ`, where
`Qᴴ` is what `TRN` returns. The implementation reduces the matrix to
Hessenberg form, then uses the shifted QR algorithm.

Like on the HP50G, for a real matrix, `Q` is a real orthogonal matrix and `T`
is the real Schur form: an upper triangular matrix with the real eigenvalues
on its diagonal, except for 2×2 diagonal blocks that correspond to pairs of
complex conjugate eigenvalues. The two diagonal elements of such a block are
equal. For a complex matrix, `T` is upper triangular and its diagonal contains
the eigenvalues.

Like on the HP50G, when a row or a column of `A` is zero outside of the
diagonal, its diagonal element is an eigenvalue. The matrix is first permuted
to move such rows to the bottom and such columns to the left, and `Q` then
includes that permutation. A triangular matrix is its own Schur form, possibly
after such a permutation.

The Schur decomposition is not unique. For matrices larger than 2×2, the order
of the eigenvalues and the signs of the columns of `Q` depend on rounding
during the computation, so they may differ from what an HP50G returns.

`A` → `Q` `T`

```rpl
[[0 1][-1 0]] Schur NIP
@ Expecting [[ 0 1. ] [ -1. 0 ]]
```

See also: `EGV`, `EGVL`, `SRAD`, `QRFactorization`.


## SNRM

Spectral norm of a matrix `A`, which is its largest singular value.
For a vector, this is the Euclidean norm, like `Norm`.

`A` → `Norm`

```rpl
[[3 0][0 -4]] SNRM
@ Expecting 4.
```

See also: `SVL`, `SRAD`, `COND`, `Norm`, `RowNorm`, `ColumnNorm`.


## SRAD

Spectral radius of a square matrix `A`, which is the largest magnitude of
its eigenvalues.

`A` → `Radius`

```rpl
[[-3 0][0 2]] SRAD
@ Expecting 3.
```

See also: `EGVL`, `Schur`, `COND`, `Norm`.


## SVD

Singular value decomposition of an `m×n` real or complex matrix `A`.

Returns `U`, `V` and `S` such that `A = U·diag(S)·V`. `U` is an `m×m`
orthogonal matrix, `V` is an `n×n` orthogonal matrix, and `S` is a vector
containing the singular values in decreasing order. Like on the HP50G, `V`
is the matrix that is often written `Vᵀ` in textbooks. To rebuild `A`, the
vector `S` must be turned into an `m×n` matrix using `FromDiagonal`.
For a complex matrix, `U` and `V` are unitary and `S` is real.

The implementation uses the one-sided Jacobi method.

`A` → `U` `V` `S`

```rpl
[[3 4]] SVD 3 →List
@ Expecting { [[ 1 ]] [[ 0.6 0.8 ] [ -0.8 0.6 ]] [ 5. ] }
```

See also: `SVL`, `EGV`, `QRFactorization`, `FromDiagonal`.


## SVL

Singular values of an `m×n` real or complex matrix `A`.

Returns a vector containing the singular values in decreasing order.

`A` → `S`

```rpl
[[1 2][2 4]] SVL
@ Expecting [ 5. 0. ]
```

See also: `SVD`, `EGVL`, `COND`.


## SYLVESTER

Diagonalize the quadratic form associated with a symmetric matrix.

For a symmetric matrix `A`, the command returns a vector `D` and a matrix `P`
such that `A = Pᵀ·diag(D)·P`, where `diag(D)` is the diagonal matrix built from
`D`. This is Sylvester's law of inertia: the number of positive, negative and
null values in `D` does not depend on the choice of `P`. If all values in `D`
are positive, the matrix is positive definite.

With integer, fraction or symbolic values, the result is exact. For a complex
hermitian matrix, the result is such that `A = Pᴴ·diag(D)·P`. If the matrix is
not symmetric (or not hermitian when it is complex), the command reports an
`Argument outside domain` error, where an HP50G reports `Non-symmetric matrix`.

Like on the HP50G, the result is obtained by completing the squares: each row
of `P` except the last one is the linear form being squared, and the
corresponding value in `D` is the inverse of its pivot.

`A` → `D` `P`

```rpl
[[1 2][2 3]] SYLVESTER
@ Expecting [[ 1 2 ] [ 0 1 ]]
```

```rpl
[[2 1 0][1 3 1][0 1 4]] SYLVESTER DROP
@ Expecting [ ¹/₂ ²/₅ 3 ³/₅ ]
```

```rpl
[[1 2][2 3]] SYLVESTER DROP
@ Expecting [ 1 -1 ]
```

See also: `Cholesky`, `EGV`, `Diag→`, `LDUP`.


## TRACE

Trace of a square matrix `A`, which is the sum of the elements on its
diagonal. The matrix can contain symbolic values.

`A` → `Trace`

```rpl
[[1 2 3][4 5 6][7 8 10]] TRACE
@ Expecting 16
```

See also: `ToDiagonal`, `DET`, `EGVL`.


## TRAN
Transpose a matrix (without comjugate, unlike `TRN`)


## TRN
Complex conjugate transpose of a matrix


## VANDERMONDE

Build the Vandermonde matrix from a vector or a list of values.

For `n` values `x₁` to `xₙ`, the result is a square matrix of order `n` where
row `i` contains the successive powers of `xᵢ`, from `xᵢ⁰=1` to `xᵢⁿ⁻¹`. This
matrix is used to fit a polynomial of degree `n-1` through `n` points.

`[ x₁ … xₙ ]` → `V`

```rpl
[1 2 3] VANDERMONDE
@ Expecting [[ 1 1 1 ] [ 1 2 4 ] [ 1 3 9 ]]
```

See also: `HILBERT`, `LSQ`.


## LDUP

Fraction-free LU factorization of a square matrix.

The command returns four matrices `L`, `D`, `U` and `P` such that
`P·A = L·D⁻¹·U`, where `L` is lower triangular, `D` is diagonal, `U` is upper
triangular and `P` is a permutation matrix. Unlike `LU`, this factorization
does not introduce fractions: if `A` only contains integers, then `L`, `D` and
`U` only contain integers. It uses the Bareiss elimination algorithm. The last
value on the diagonal of `U` is the determinant of `P·A`.

If the matrix is singular, the command reports a `Divide by zero` error.

`A` → `L` `D` `U` `P`

```rpl
[[2 1 1][4 3 3][8 7 9]] LDUP DROP
@ Expecting [[ 2 1 1 ] [ 0 2 2 ] [ 0 0 4 ]]
```

```rpl
[[2 1 1][4 3 3][8 7 9]] LDUP DROP2
@ Expecting [[ 2 0 0 ] [ 0 4 0 ] [ 0 0 8 ]]
```

See also: `LU`, `QRFactorization`, `Cholesky`, `DET`.


## MMAP

Apply a program to the elements of a matrix.

This is the same command as `Map`, which applies to lists, vectors and
matrices.

`A` `F` → `F(A)`

```rpl
[[1 2][3 4]] « SQ » MMAP
@ Expecting [[ 1 4 ] [ 9 16 ]]
```

See also: `Map`.




## Matrix algorithms

This section describes the methods used by the matrix commands, and the
reasons for these choices. They work at the current `Precision`, which is 24
digits by default, and they need little code, which matters on calculators with
limited flash memory. The standard reference for most of them is Golub and Van
Loan, "Matrix Computations", Johns Hopkins University Press, 4th edition, 2013.

Commands that only need additions, multiplications and exact divisions keep
integer, fraction and symbolic values exact. This is the case of `MAD` and
`PMINI`, which use the Faddeev-LeVerrier algorithm, of `LDUP`, which uses the
fraction-free Bareiss elimination, and of `KER`, `IMAGE`, `BASIS`, `IBASIS` and
`SYLVESTER`, which use row reduction. `COND` is exact as well, since it uses
the exact inverse computed by `INV`.

Commands that need square roots or iterations convert their input to decimal
values, and may return complex results. A value is considered negligible when
it is smaller than the Frobenius norm of the matrix multiplied by `10↑(2-P)`,
where `P` is the number of digits in the current `Precision`. Negligible
eigenvalues and singular values are returned as zero, which is why `RANK`,
`LSQ` and `EGVL` can give exact answers for singular matrices where an HP50G
returns small rounding residues.

`Cholesky` uses the classical algorithm computing `U` one row at a time. It
first checks that the matrix is symmetric, or Hermitian if it is complex, and
reports an error if a diagonal element is not positive.

`QRFactorization` and `LQ` use Householder reflections, which are numerically
more stable than the Gram-Schmidt process. Like on the HP50G, the column (or
row) with the largest remaining norm is selected at each step, which makes the
rank of the matrix visible on the diagonal of `R` (or `L`). For complex
matrices, the reflections follow the conventions of LAPACK, so that the
diagonal is real.

`Schur`, `EGV`, `EGVL` and `SRAD` first move isolated eigenvalues out of the
way, like the HP50G does, then reduce the matrix to Hessenberg form. A real
matrix is reduced with Householder reflections, followed by Francis
double-shift QR iterations, as in the `hqr2` routine of EISPACK. This keeps all
computations real, and gives the real Schur form with 2×2 blocks for complex
conjugate eigenvalues. A complex matrix is reduced with Givens rotations,
followed by single-shift QR iterations using the Wilkinson shift. The
eigenvectors are obtained by back-substitution in the triangular matrix `T`,
then multiplied by `Q`. If an eigenvalue does not converge in 40 iterations,
the command reports an `Argument outside domain` error.

`SVD` and `SVL` use the one-sided Jacobi method of Hestenes, which applies
plane rotations to pairs of columns until they are orthogonal. It is slower
than the Golub-Kahan algorithm, but it needs less code, and it computes small
singular values with a high relative accuracy. `SNRM` and `RANK` use the
singular values. `LSQ` multiplies `B` by the pseudo-inverse of `A` built from
the singular value decomposition, ignoring the singular values that are zero.
This gives the least squares solution with the smallest norm in all cases,
including for matrices that are not full rank.

The results of these commands were compared with an HP50G (ROM 2.15) and with
the `BigFloat` type of the Julia language at 256 bits. With the default
precision, they typically have 20 to 23 correct digits.
