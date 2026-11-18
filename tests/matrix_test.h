#pragma once
#include <boost/test/unit_test.hpp>

#include "matrix.h"

BOOST_AUTO_TEST_SUITE(MatrixTests)

BOOST_AUTO_TEST_CASE(Construct4x4MatrixCase) {
    auto matrix = Matrix<float>({{1.0, 2.0, 3.0, 4.0},
                                 {5.5, 6.5, 7.5, 8.5},
                                 {9.0, 10.0, 11.0, 12.0},
                                 {13.5, 14.5, 15.5, 16.5}});

    BOOST_CHECK_EQUAL(matrix(0, 0), 1.0);
    BOOST_CHECK_EQUAL(matrix(0, 3), 4.0);
    BOOST_CHECK_EQUAL(matrix(1, 0), 5.5);
    BOOST_CHECK_EQUAL(matrix(1, 2), 7.5);
    BOOST_CHECK_EQUAL(matrix(2, 2), 11.0);
    BOOST_CHECK_EQUAL(matrix(3, 0), 13.5);
    BOOST_CHECK_EQUAL(matrix(3, 2), 15.5);
}

BOOST_AUTO_TEST_CASE(Construct2x2MatrixCase) {
    auto matrix = Matrix<float>({{-3.0, 5.0}, {1.5, -2.0}});

    BOOST_CHECK_EQUAL(matrix(0, 0), -3.0);
    BOOST_CHECK_EQUAL(matrix(0, 1), 5.0);
    BOOST_CHECK_EQUAL(matrix(1, 0), 1.5);
    BOOST_CHECK_EQUAL(matrix(1, 1), -2.0);
}

BOOST_AUTO_TEST_CASE(Construct3x3MatrixCase) {
    auto matrix =
        Matrix<float>({{-3.0, 5.0, 0.0}, {1.0, -2.0, -7.0}, {0.0, 1.0, 1.0}});

    BOOST_CHECK_EQUAL(matrix(0, 0), -3.0);
    BOOST_CHECK_EQUAL(matrix(1, 1), -2.0);
    BOOST_CHECK_EQUAL(matrix(2, 2), 1.0);
}

BOOST_AUTO_TEST_CASE(ConstructMatrixEqualityCase) {
    auto matrix_a = Matrix<float>({{1.0, 2.0, 3.0, 4.0},
                                   {5.0, 6.0, 7.0, 8.0},
                                   {9.0, 8.0, 7.0, 6.0},
                                   {5.0, 4.0, 3.0, 2.0}});

    auto matrix_b = Matrix<float>({{1.0, 2.0, 3.0, 4.0},
                                   {5.0, 6.0, 7.0, 8.0},
                                   {9.0, 8.0, 7.0, 6.0},
                                   {5.0, 4.0, 3.0, 2.0}});

    BOOST_CHECK(matrix_a == matrix_b);
}

BOOST_AUTO_TEST_CASE(ConstructMatrixInequalityCase) {
    auto matrix_a = Matrix<float>({{1.0, 2.0, 3.0, 4.0},
                                   {5.0, 6.0, 7.0, 8.0},
                                   {9.0, 8.0, 7.0, 6.0},
                                   {5.0, 4.0, 3.0, 2.0}});

    auto matrix_b = Matrix<float>({{2.0, 3.0, 4.0, 5.0},
                                   {6.0, 7.0, 8.0, 9.0},
                                   {8.0, 7.0, 6.0, 5.0},
                                   {4.0, 3.0, 2.0, 1.0}});

    BOOST_CHECK(matrix_a != matrix_b);
}

BOOST_AUTO_TEST_CASE(Multiply4x4MatricesCase) {
    auto matrix_a = Matrix<float>({{1.0, 2.0, 3.0, 4.0},
                                   {5.0, 6.0, 7.0, 8.0},
                                   {9.0, 8.0, 7.0, 6.0},
                                   {5.0, 4.0, 3.0, 2.0}});

    auto matrix_b = Matrix<float>({{-2.0, 1.0, 2.0, 3.0},
                                   {3.0, 2.0, 1.0, -1.0},
                                   {4.0, 3.0, 6.0, 5.0},
                                   {1.0, 2.0, 7.0, 8.0}});

    auto result = Matrix<float>({{20.0, 22.0, 50.0, 48.0},
                                 {44.0, 54.0, 114.0, 108.0},
                                 {40.0, 58.0, 110.0, 102.0},
                                 {16.0, 26.0, 46.0, 42.0}});

    auto actual = matrix_a * matrix_b;
    BOOST_CHECK(matrix_a * matrix_b == result);
}

BOOST_AUTO_TEST_SUITE_END()
