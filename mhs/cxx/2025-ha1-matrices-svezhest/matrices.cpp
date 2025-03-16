#include "matrices.hpp"
#include <fstream>
#include <iostream>

Matrix::Matrix() : rows(0), cols(0), data(nullptr) {}

Matrix::Matrix(size_t r, size_t c) : rows(r), cols(c) {
    data = new (std::nothrow) double[rows * cols]();
    if (!data) {
        rows = 0;
        cols = 0;
        throw std::bad_alloc();
    }
}

Matrix::~Matrix() { delete[] data; }

Matrix::Matrix(Matrix &&other) noexcept
    : rows(other.rows), cols(other.cols), data(other.data) {
    other.data = nullptr;
    other.rows = 0;
    other.cols = 0;
}

Matrix &Matrix::operator=(Matrix &&other) noexcept {
    if (this != &other) {
        delete[] data;
        data = other.data;
        rows = other.rows;
        cols = other.cols;
        other.data = nullptr;
        other.rows = 0;
        other.cols = 0;
    }
    return *this;
}

bool readMatrixFromFile(const char *filename, Matrix &matrix) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Error: Cannot open file " << filename << "\n";
        return false;
    }

    size_t rows, cols;
    file >> rows >> cols;

    Matrix temp(rows, cols);

    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            if (!(file >> temp.data[i * cols + j])) {
                std::cerr << "Error: Failed to read element at row " << i + 1
                          << ", col " << j + 1 << " from file " << filename
                          << "\n";
                return false;
            }
        }
    }

    matrix = std::move(temp);
    return true;
}

void printMatrix(const Matrix &matrix) {
    std::cout << matrix.rows << " " << matrix.cols << "\n";
    for (size_t i = 0; i < matrix.rows; ++i) {
        for (size_t j = 0; j < matrix.cols; ++j) {
            std::cout << matrix.data[i * matrix.cols + j];
            if (j < matrix.cols - 1)
                std::cout << " ";
        }
        std::cout << "\n";
    }
}

bool addMatrices(const Matrix &a, const Matrix &b, Matrix &result) {
    if (a.rows != b.rows || a.cols != b.cols) {
        std::cerr << "Error: Cannot add matrices with dimensions " << a.rows
                  << "x" << a.cols << " and " << b.rows << "x" << b.cols
                  << "\n";
        return false;
    }

    result = Matrix(a.rows, a.cols);
    for (size_t i = 0; i < a.rows; ++i) {
        for (size_t j = 0; j < a.cols; ++j) {
            result.data[i * result.cols + j] =
                a.data[i * a.cols + j] + b.data[i * b.cols + j];
        }
    }
    return true;
}

bool multiplyMatrices(const Matrix &a, const Matrix &b, Matrix &result) {
    if (a.cols != b.rows) {
        std::cerr << "Error: Cannot multiply matrices with dimensions "
                  << a.rows << "x" << a.cols << " and " << b.rows << "x"
                  << b.cols << "\n";
        return false;
    }

    result = Matrix(a.rows, b.cols);
    for (size_t i = 0; i < a.rows; ++i) {
        for (size_t j = 0; j < b.cols; ++j) {
            double sum = 0.0;
            for (size_t k = 0; k < a.cols; ++k) {
                sum += a.data[i * a.cols + k] * b.data[k * b.cols + j];
            }
            result.data[i * result.cols + j] = sum;
        }
    }
    return true;
}
