#include "matrix.hpp"

#include <cstdio>
#include <cstdlib>

void Matrix::Allocate(int rows, int cols) {
    Rows = (rows > 0) ? rows : 0;
    Cols = (cols > 0) ? cols : 0;
    Data = nullptr;
    if (Rows == 0 || Cols == 0) {
        Rows = Cols = 0;
        return;
    }
    Data = new double*[Rows];
    for (int i = 0; i < Rows; i++) Data[i] = new double[Cols]();
}

void Matrix::Free() {
    if (Data) {
        for (int i = 0; i < Rows; i++) delete[] Data[i];
        delete[] Data;
    }
    Data = nullptr;
    Rows = Cols = 0;
}

Matrix::Matrix() {
    Rows = Cols = 0;
    Data = nullptr;
}

Matrix::Matrix(int rows, int cols, double value) {
    Allocate(rows, cols);
    for (int i = 0; i < Rows; i++)
        for (int j = 0; j < Cols; j++)
            Data[i][j] = (value < 0) ? std::rand() % 100 : value;
}

Matrix::Matrix(int rows, int cols, const double* src) {
    Allocate(rows, cols);
    for (int i = 0; i < Rows; i++)
        for (int j = 0; j < Cols; j++)
            Data[i][j] = src ? src[i * Cols + j] : 0;
}

Matrix::Matrix(int rows, int cols, int r1, int c1, int r2, int c2) {
    Allocate(rows, cols);
    for (int i = 0; i < Rows; i++)
        for (int j = 0; j < Cols; j++)
            if (i >= r1 && i <= r2 && j >= c1 && j <= c2) Data[i][j] = std::rand() % 100;
}

Matrix::Matrix(const Matrix& other) {
    Allocate(other.Rows, other.Cols);
    for (int i = 0; i < Rows; i++)
        for (int j = 0; j < Cols; j++) Data[i][j] = other.Data[i][j];
}

Matrix::~Matrix() {
    Free();
}

bool Matrix::Get(int r, int c, double& value) const {
    if (r < 0 || r >= Rows || c < 0 || c >= Cols) return false;
    value = Data[r][c];
    return true;
}

bool Matrix::Set(int r, int c, double value) {
    if (r < 0 || r >= Rows || c < 0 || c >= Cols) return false;
    Data[r][c] = value;
    return true;
}

bool Matrix::FindSaddlePoint(int& r, int& c) const {
    for (int i = 0; i < Rows; i++) {
        int jm = 0;
        for (int j = 1; j < Cols; j++)
            if (Data[i][j] < Data[i][jm]) jm = j;
        bool isMax = true;
        for (int k = 0; k < Rows; k++)
            if (Data[k][jm] > Data[i][jm]) isMax = false;
        if (isMax) {
            r = i;
            c = jm;
            return true;
        }
    }
    return false;
}

std::string Matrix::ToString() const {
    std::string s;
    char buf[32];
    for (int i = 0; i < Rows; i++) {
        for (int j = 0; j < Cols; j++) {
            std::snprintf(buf, sizeof buf, "%7.1f", Data[i][j]);
            s += buf;
        }
        s += "\n";
    }
    return s.empty() ? "(порожня матриця)\n" : s;
}
