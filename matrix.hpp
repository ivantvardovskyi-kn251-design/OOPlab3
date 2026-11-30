#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <string>

class Matrix {
    int Rows;
    int Cols;
    double** Data;

    void Allocate(int rows, int cols);
    void Free();

public:
    Matrix();
    Matrix(int rows, int cols, double value = -1);
    Matrix(int rows, int cols, const double* src);
    Matrix(int rows, int cols, int r1, int c1, int r2, int c2);
    Matrix(const Matrix& other);
    ~Matrix();

    int GetRows() const { return Rows; }
    int GetCols() const { return Cols; }
    bool Get(int r, int c, double& value) const;
    bool Set(int r, int c, double value);
    bool FindSaddlePoint(int& r, int& c) const;
    std::string ToString() const;
};

#endif
