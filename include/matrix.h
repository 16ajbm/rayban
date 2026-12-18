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
                T element_product_sum = lhs(i, 0) * rhs(0, j);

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

    Matrix<T> operator*(T const k) {
        const Matrix<T>& M = *this;
        const size_t n = M.n;
        const size_t m = M.m;

        MatrixData matrix_data(n * m);

        for (size_t i = 0; i < n; i++) {
            for (size_t j = 0; j < m; j++) {
                matrix_data[i * m + j] = k * M(i, j);
            }
        }

        return Matrix(n, m, matrix_data);
    }

    Matrix<T> submatrix(size_t row, size_t col) {
        // submatrix data
        MatrixData submatrix_data;
        size_t sub_n = this->n - 1;
        size_t sub_m = this->m - 1;
        submatrix_data.reserve(sub_n * sub_m);

        for (int i = 0; i < this->n; i++) {
            for (int j = 0; j < this->m; j++) {
                if (i != row && j != col) {
                    submatrix_data.push_back((*this)(i, j));
                }
            }
        }

        return Matrix<T>(sub_n, sub_m, submatrix_data);
    }

    T determinant() {
        T determinant = T{};

        if ((*this).size() == 2) {
            determinant =
                (*this)(0, 0) * (*this)(1, 1) - (*this)(0, 1) * (*this)(1, 0);
        } else {
            for (int col = 0; col < (*this).size(); col++) {
                determinant += (*this)(0, col) * (*this).cofactor(0, col);
            }
        }
        return determinant;
    }

    bool is_invertible() { return (*this).determinant() != 0; }

    Matrix<T> inverse() {
        if (!(*this).is_invertible()) {
            throw std::invalid_argument("matrix is not invertible");
        }

        T determinant = (*this).determinant();

        MatrixData cf_matrix_data(n * m);
        size_t n = (*this).n;
        size_t m = (*this).m;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                cf_matrix_data.push_back((*this).cofactor(i, j));
            }
        }

        Matrix<T> cf_matrix = Matrix<T>(n, m, cf_matrix_data);

        cf_matrix.transpose();

        return cf_matrix * (1 / determinant);
    }

    size_t size() {
        // Assuming matrices are square
        return (*this).n;
    }

    T minor(size_t row, size_t col) {
        return submatrix(row, col).determinant();
    }

    T cofactor(size_t row, size_t col) {
        int negate = (row + col) % 2 == 0 ? 1 : -1;

        return (*this).minor(row, col) * negate;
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