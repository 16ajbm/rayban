#pragma once
#include <boost/test/unit_test.hpp>

#include "matrix.h"
#include "operations.h"
#include "tuple.h"

BOOST_AUTO_TEST_SUITE(OperationsTests)

BOOST_AUTO_TEST_CASE(MatrixTupleMultiplicationCase) {
    auto A = Matrix<float>({{1.0, 2.0, 3.0, 4.0},
                            {2.0, 4.0, 4.0, 2.0},
                            {8.0, 6.0, 4.0, 1.0},
                            {0.0, 0.0, 0.0, 1.0}});

    auto b = Tuple<float>(1.0, 2.0, 3.0, 1.0);

    BOOST_CHECK_EQUAL(A * b, Tuple<float>(18.0, 24.0, 33.0, 1.0));
}

BOOST_AUTO_TEST_CASE(IdentityMatrixTupleMultiplicationCase) {
    auto I = Matrix<float>::identity(4, 4);

    auto b = Tuple<float>(1.0, 2.0, 3.0, 4.0);

    BOOST_CHECK_EQUAL(I * b, b);
}

BOOST_AUTO_TEST_SUITE_END()