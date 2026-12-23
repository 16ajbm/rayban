#ifndef OPERATIONS_H
#define OPERATIONS_H

#include "converters.h"

template <typename T>
Tuple<T> operator*(const Matrix<T>& lhs, const Tuple<T>& rhs) {
    return matrix_to_tuple(lhs * tuple_to_matrix(rhs));
}

#endif  // OPERATIONS_H