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
    Dimension n;
    Dimension m;
    MatrixData data;

    Matrix<T>(Dimension n, Dimension m, MatrixData data)
        : n(n), m(m), data(data) {
        if ((n == 0) || (m == 0)) {
            throw std::invalid_argument("dimension of size zero");
        }
    }

    Matrix<T>(NestedList rows)
        : n(rows.size()), m(rows.size() == 0 ? 0 : rows.begin()->size()) {
        if (n == 0 || m == 0) {
            throw std::invalid_argument("dimension of size zero");
        }

        data.reserve(n * m);
        for (Row row : rows) {
            if (row.size() != m) {
                throw std::invalid_argument("inconsistent column size");
            }
            data.insert(data.end(), row.begin(), row.end());
        }
    };

    bool operator==(const Matrix& rhs) const {
        // Equal if A(i,j)==B(i,j) ∀i,j when n & m are the same
        return (this->data == rhs.data) && (this->m == rhs.m) &&
               (this->n == rhs.n);
    }

    bool operator!=(const Matrix& rhs) const { return !(*this == rhs); }

    Matrix<T> operator*(const Matrix& rhs) const {
        using MatrixDataType = T;

        const Matrix<T>& lhs = *this;

        if (lhs.m != rhs.n) {
            throw std::invalid_argument(
                "RHS must have equal number of rows to LHS columns");
        }

        Dimension n = lhs.n;
        Dimension m = rhs.m;

        MatrixData matrix_data(m * n);

        for (Dimension i = 0; i < n; i++) {
            for (Dimension j = 0; j < m; j++) {
                MatrixDataType element_product_sum = lhs(i, 0) * rhs(0, j);

                for (Dimension k = 1; k < lhs.m; k++) {
                    element_product_sum += lhs(i, k) * rhs(k, j);
                }

                matrix_data[i * m + j] = element_product_sum;
            }
        }

        return Matrix(n, m, matrix_data);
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

    void transpose() {
        MatrixData transposed_data;
        transposed_data.reserve(m * n);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                transposed_data.push_back((*this)(j, i));
            }
        }

        this->data = transposed_data;
    }

    static Matrix<T> identity(Dimension n, Dimension m) {
        if (n != m) {
            throw std::invalid_argument("identity matrix must be square");
        }

        MatrixData matrix_data;
        matrix_data.reserve(n * m);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                matrix_data.push_back(i == j ? 1 : 0);
            }
        }

        return Matrix<T>(n, m, matrix_data);
    }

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

#endif  // MATRIX_H