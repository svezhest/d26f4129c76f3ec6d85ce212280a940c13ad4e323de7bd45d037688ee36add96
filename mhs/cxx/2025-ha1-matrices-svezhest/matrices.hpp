#pragma once

#include <string>

struct Matrix {
    size_t rows;
    size_t cols;
    double *data;

    Matrix();
    Matrix(size_t r, size_t c);

    ~Matrix();

    Matrix(Matrix &&other) noexcept;
    Matrix &operator=(Matrix &&other) noexcept;
};

bool readMatrixFromFile(const char *filename, Matrix &matrix);
void printMatrix(const Matrix &matrix);
bool addMatrices(const Matrix &a, const Matrix &b, Matrix &result);
bool multiplyMatrices(const Matrix &a, const Matrix &b, Matrix &result);
