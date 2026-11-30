#ifndef CONVERTERS_H
#define CONVERTERS_H

#include "matrix.h"
#include "tuple.h"

template <typename T>
inline Matrix<T> tuple_to_matrix(Tuple<T> tuple) {
    return Matrix<T>(4, 1, {tuple.x, tuple.y, tuple.z, tuple.w});
}

template <typename T>
inline Tuple<T> matrix_to_tuple(Matrix<T> matrix) {
    if (matrix.n != 4 || matrix.m != 1) {
        throw std::runtime_error(
            "Matrix has invalid dimensions for tuple conversion");
    }

    return Tuple(matrix(0, 0), matrix(1, 0), matrix(2, 0), matrix(3, 0));
}

#endif  // CONVERTERS_H