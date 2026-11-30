#pragma once
#include <boost/test/unit_test.hpp>

#include "matrix.h"

BOOST_AUTO_TEST_SUITE(MatrixTests)

BOOST_AUTO_TEST_CASE(Construct4x4MatrixCase) {
    auto M = Matrix<float>({{1.0, 2.0, 3.0, 4.0},
                            {5.5, 6.5, 7.5, 8.5},
                            {9.0, 10.0, 11.0, 12.0},
                            {13.5, 14.5, 15.5, 16.5}});

    BOOST_CHECK_EQUAL(M(0, 0), 1.0);
    BOOST_CHECK_EQUAL(M(0, 3), 4.0);
    BOOST_CHECK_EQUAL(M(1, 0), 5.5);
    BOOST_CHECK_EQUAL(M(1, 2), 7.5);
    BOOST_CHECK_EQUAL(M(2, 2), 11.0);
    BOOST_CHECK_EQUAL(M(3, 0), 13.5);
    BOOST_CHECK_EQUAL(M(3, 2), 15.5);
}

BOOST_AUTO_TEST_CASE(Construct2x2MatrixCase) {
    auto M = Matrix<float>({{-3.0, 5.0}, {1.5, -2.0}});

    BOOST_CHECK_EQUAL(M(0, 0), -3.0);
    BOOST_CHECK_EQUAL(M(0, 1), 5.0);
    BOOST_CHECK_EQUAL(M(1, 0), 1.5);
    BOOST_CHECK_EQUAL(M(1, 1), -2.0);
}

BOOST_AUTO_TEST_CASE(Construct3x3MatrixCase) {
    auto M =
        Matrix<float>({{-3.0, 5.0, 0.0}, {1.0, -2.0, -7.0}, {0.0, 1.0, 1.0}});

    BOOST_CHECK_EQUAL(M(0, 0), -3.0);
    BOOST_CHECK_EQUAL(M(1, 1), -2.0);
    BOOST_CHECK_EQUAL(M(2, 2), 1.0);
}

BOOST_AUTO_TEST_CASE(ConstructMatrixEqualityCase) {
    auto A = Matrix<float>({{1.0, 2.0, 3.0, 4.0},
                            {5.0, 6.0, 7.0, 8.0},
                            {9.0, 8.0, 7.0, 6.0},
                            {5.0, 4.0, 3.0, 2.0}});

    auto B = Matrix<float>({{1.0, 2.0, 3.0, 4.0},
                            {5.0, 6.0, 7.0, 8.0},
                            {9.0, 8.0, 7.0, 6.0},
                            {5.0, 4.0, 3.0, 2.0}});

    BOOST_CHECK(A == B);
}

BOOST_AUTO_TEST_CASE(ConstructMatrixInequalityCase) {
    auto A = Matrix<float>({{1.0, 2.0, 3.0, 4.0},
                            {5.0, 6.0, 7.0, 8.0},
                            {9.0, 8.0, 7.0, 6.0},
                            {5.0, 4.0, 3.0, 2.0}});

    auto B = Matrix<float>({{2.0, 3.0, 4.0, 5.0},
                            {6.0, 7.0, 8.0, 9.0},
                            {8.0, 7.0, 6.0, 5.0},
                            {4.0, 3.0, 2.0, 1.0}});

    BOOST_CHECK(A != B);
}

BOOST_AUTO_TEST_CASE(Multiply4x4MatricesCase) {
    auto A = Matrix<float>({{1.0, 2.0, 3.0, 4.0},
                            {5.0, 6.0, 7.0, 8.0},
                            {9.0, 8.0, 7.0, 6.0},
                            {5.0, 4.0, 3.0, 2.0}});

    auto B = Matrix<float>({{-2.0, 1.0, 2.0, 3.0},
                            {3.0, 2.0, 1.0, -1.0},
                            {4.0, 3.0, 6.0, 5.0},
                            {1.0, 2.0, 7.0, 8.0}});

    BOOST_CHECK(A * B == Matrix<float>({{20.0, 22.0, 50.0, 48.0},
                                        {44.0, 54.0, 114.0, 108.0},
                                        {40.0, 58.0, 110.0, 102.0},
                                        {16.0, 26.0, 46.0, 42.0}}));
}

BOOST_AUTO_TEST_CASE(MultiplyMatrixIdentityCase) {
    // Text is different numbers but it doesn't matter because it's identity
    auto A = Matrix<float>({{1.0, 2.0, 3.0, 4.0},
                            {5.0, 6.0, 7.0, 8.0},
                            {9.0, 8.0, 7.0, 6.0},
                            {5.0, 4.0, 3.0, 2.0}});

    auto I = Matrix<float>::identity(4, 4);

    BOOST_CHECK_EQUAL(A * I, A);
}

BOOST_AUTO_TEST_CASE(TransposeMatrixCase) {
    auto A = Matrix<float>({{0.0, 9.0, 3.0, 0.0},
                            {9.0, 8.0, 0.0, 8.0},
                            {1.0, 8.0, 5.0, 3.0},
                            {0.0, 0.0, 5.0, 8.0}});

    A.transpose();

    BOOST_CHECK_EQUAL(A, Matrix<float>({{0.0, 9.0, 1.0, 0.0},
                                        {9.0, 8.0, 8.0, 0.0},
                                        {3.0, 0.0, 5.0, 5.0},
                                        {0.0, 8.0, 3.0, 8.0}}));
}

BOOST_AUTO_TEST_CASE(TransposeIdentityMatrixCase) {
    auto I = Matrix<float>::identity(4, 4);

    I.transpose();

    BOOST_CHECK_EQUAL(I, Matrix<float>::identity(4, 4));
}

// BOOST_AUTO_TEST_CASE(Determinant2x2MatrixCase) {
//     auto A = Matrix<float>({{1.0, 5.0}, {-3.0, 2.0}});

//     BOOST_CHECK_EQUAL(A.determinant(), 17.0);
// }

BOOST_AUTO_TEST_CASE(Submatrix3x3MatrixCase) {
    auto A =
        Matrix<float>({{1.0, 5.0, 0.0}, {-3.0, 2.0, 7.0}, {0.0, 6.0, -3.0}});

    BOOST_CHECK_EQUAL(A.submatrix(0, 2),
                      Matrix<float>({{-3.0, 2.0}, {0.0, 6.0}}));
}

BOOST_AUTO_TEST_CASE(Submatrix4x4MatrixCase) {
    auto A = Matrix<float>({{-6.0, 1.0, 1.0, 6.0},
                            {-8.0, 5.0, 8.0, 6.0},
                            {-1.0, 0.0, 8.0, 2.0},
                            {-7.0, 1.0, -1.0, 1.0}});

    BOOST_CHECK_EQUAL(
        A.submatrix(2, 1),
        Matrix<float>({{-6.0, 1.0, 6.0}, {-8.0, 8.0, 6.0}, {-7.0, -1.0, 1.0}}));
}

BOOST_AUTO_TEST_CASE(Minor3x3MatrixCase) {
    auto A =
        Matrix<float>({{3.0, 5.0, 0.0}, {2.0, -1.0, -7.0}, {6.0, -1.0, 5.0}});

    auto B = A.submatrix(1, 0);

    BOOST_CHECK_EQUAL(B.determinant(), 25.0);
    BOOST_CHECK_EQUAL(A.minor(1, 0), 25.0);
}


BOOST_AUTO_TEST_CASE(Cofactor3x3MatrixCase) {
    auto A =
        Matrix<float>({{3.0, 5.0, 0.0}, {2.0, -1.0, -7.0}, {6.0, -1.0, 5.0}});

    BOOST_CHECK_EQUAL(A.minor(0, 0), -12.0);
    BOOST_CHECK_EQUAL(A.cofactor(0, 0), -12.0);
    BOOST_CHECK_EQUAL(A.minor(1, 0), 25.0);
    BOOST_CHECK_EQUAL(A.cofactor(1, 0), -25.0);
}

BOOST_AUTO_TEST_CASE(Cofactor3x3MatrixCase) {
    auto A =
        Matrix<float>({{1.0, 2.0, 6.0}, {-5.0, 8.0, -4.0}, {2.0, 6.0, 4.0}});

    BOOST_CHECK_EQUAL(A.cofactr(0, 0), 56.0);
    BOOST_CHECK_EQUAL(A.cofactor(0, 1), 12.0);
    BOOST_CHECK_EQUAL(A.cofactor(0, 2), -46.0);
    BOOST_CHECK_EQUAL(A.determinant(), -196.0);
}

BOOST_AUTO_TEST_CASE(Cofactor3x3MatrixCase) {
    auto A =
        Matrix<float>({{-2.0, -8.0, 3.0,5.0}, {-3.0, 1.0, 7.0, 3.0}, {-6.0, 7.0, 7.0, -9.0},{-6.0,7.0,7.0,-9.0}});

    BOOST_CHECK_EQUAL(A.cofactr(0, 0), 690.0);
    BOOST_CHECK_EQUAL(A.cofactor(0, 1), 447.0);
    BOOST_CHECK_EQUAL(A.cofactor(0, 2), 210.0);
    BOOST_CHECK_EQUAL(A.cofactor(0, 3), 51.0);
    BOOST_CHECK_EQUAL(A.determinant(), -4071.0);
}


// Scenario: Calculating the determinant of a 3x3 matrix Given the following 3x3 matrix A:
// | 1 | 2 | 6 |
// | -5 | 8 | -4 |
// | 2 | 6 | 4 |
// Then cofactor(A, 0, 0) = 56 And cofactor(A, 0, 1) = 12 And cofactor(A, 0, 2) = -46 And determinant(A) = -196
// Scenario: Calculating the determinant of a 4x4 matrix Given the following 4x4 matrix A: 
// | -2 | -8 | 3 | 5 |
// | -3 | 1 | 7 | 3 |
// | 1 | 2 | -9 | 6 |
// | -6 | 7 | 7 | -9 |
// Then cofactor(A, 0, 0) = 690 And cofactor(A, 0, 1) = 447 And cofactor(A, 0, 2) = 210 And cofactor(A, 0, 3) = 51 And determinant(A) = -4071

BOOST_AUTO_TEST_SUITE_END()
