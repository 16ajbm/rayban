#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <stdexcept>
#include <vector>

template <typename T = float>

class Matrix {
    using Row = std::initializer_list<T>;
    using NestedList = std::initializer_list<Row>;
    using Dimension = size_t;
    using DimensionPair = std::pair<Dimension, Dimension>;
    using MatrixData = std::vector<T>;

   public:
    Dimension m;
    Dimension n;
    MatrixData data;

    Matrix<T>(Dimension m, Dimension n, MatrixData data)
        : m(m), n(n), data(data) {
        if ((m == 0) || (n == 0)) {
            throw std::invalid_argument("dimension of size zero");
        }
    }

    Matrix<T>(NestedList rows) : Matrix(from_nested_list(rows)) {}

    bool operator==(const Matrix& rhs) const {
        // Equal if A(i,j)==B(i,j) ∀i,j when n & m are the same
        return (this->data == rhs.data) && (this->m == rhs.m) &&
               (this->n == rhs.n);
    }

    bool operator!=(const Matrix& rhs) const { return !(*this == rhs); }

    Matrix<T> operator*(const Matrix& rhs) const {
        using MatrixDataType = T;

        const Matrix<T>& lhs = *this;

        if (lhs.n != rhs.m) {
            throw std::invalid_argument(
                "RHS must have equal number of rows to LHS columns");
        }

        Dimension m = lhs.m;
        Dimension n = rhs.n;

        MatrixData matrix_data(m * n);

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                MatrixDataType element_product_sum = lhs(i, 0) * rhs(0, j);

                for (int k = 1; k < this->m; k++) {
                    element_product_sum += lhs(i, k) * rhs(k, j);
                }

                matrix_data[index(i, j)] = element_product_sum;
            }
        }

        return Matrix(m, n, matrix_data);
    }

    const T& operator()(size_t row, size_t col) const {
        if (is_out_of_bounds(row, col)) {
            throw std::invalid_argument("index out of range");
        }
        return data[index(row, col)];
    };

    T& operator()(size_t row, size_t col) {
        if (is_out_of_bounds(row, col)) {
            throw std::invalid_argument("index out of range");
        }
        return data[index(row, col)];
    }

    static DimensionPair dimensions(NestedList rows) {
        if (rows.size() == 0) {
            throw std::invalid_argument("empty list");
        }

        size_t m = rows.begin()[0].size();

        for (Row row : rows) {
            if (row.size() != m) {
                throw std::invalid_argument("inconsistent column size");
            }
        }

        return std::make_pair(rows.size(), m);
    };

    static MatrixData flatten(NestedList rows) {
        MatrixData matrix_data;
        DimensionPair dimension_pair = dimensions(rows);

        matrix_data.reserve(dimension_pair.first * dimension_pair.second);

        for (Row row : rows) {
            for (T value : row) {
                matrix_data.push_back(value);
            }
        }

        return matrix_data;
    };

    static Matrix from_nested_list(NestedList rows) {
        DimensionPair dimension_pair = dimensions(rows);
        std::vector<T> flattened_data = flatten(rows);

        return Matrix(dimension_pair.first, dimension_pair.second,
                      flattened_data);
    };

    bool is_out_of_bounds(size_t row, size_t col) const {
        return ((row >= n) || (col >= m));
    }

    size_t index(size_t row, size_t col) const { return row * m + col; }
};

template <typename T>
std::ostream& operator<<(std::ostream& os, const Matrix<T>& matrix) {
    for (int i = 0; i < matrix.n; i++) {
        auto row_begin = std::next(matrix.data.begin(), matrix.m * i);
        auto row_end = std::next(row_begin, matrix.m);
        std::vector<T> row = std::vector<T>(row_begin, row_end);

        for (T element : row) {
            os << element;
        }

        os << "\n";
    }

    return os;
}

#endif  // TUPLE_H