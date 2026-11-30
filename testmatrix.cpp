#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <windows.h>

#include "matrix.hpp"

std::ofstream out;

std::string Fmt(double v) {
    char b[32];
    std::snprintf(b, sizeof b, "%.1f", v);
    return b;
}

void Print(const std::string& s) {
    std::cout << s;
    out << s;
}

void Show(const std::string& title, const Matrix& m) {
    Print(title + " (" + std::to_string(m.GetRows()) + "x" + std::to_string(m.GetCols()) + "):\n" + m.ToString());
    int r, c;
    if (m.FindSaddlePoint(r, c)) {
        double v;
        m.Get(r, c, v);
        Print("  сідлова точка: [" + std::to_string(r) + "][" + std::to_string(c) + "] = " + Fmt(v) + "\n\n");
    } else
        Print("  сідлової точки немає\n\n");
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::srand(20);
    out.open("output_matrix.txt");
    std::ifstream in("matrix_input.txt");

    int rows, cols;
    in >> rows >> cols;
    double* src = new double[rows * cols];
    for (int i = 0; i < rows * cols; i++) in >> src[i];

    Print("=== Завдання 2. Клас Matrix (динамічна матриця) ===\n\n");
    Matrix A;
    Show("A - конструктор за замовчуванням", A);
    Matrix B(3, 4, 7.5);
    Show("B - 3 аргументи, заповнення значенням 7.5", B);
    Matrix C(3, 4);
    Show("C - 3 аргументи без значення (випадкові 0...99)", C);
    Matrix D(rows, cols, src);
    Show("D - 3 аргументи, значення з речової матриці (файл)", D);
    Matrix E(5, 5, 1, 1, 3, 3);
    Show("E - 6 аргументів, випадкова підматриця [1][1]..[3][3]", E);
    Matrix F(D);
    F.Set(0, 0, 100);
    Show("F - копія D, змінено F[0][0] = 100", F);
    Show("D після зміни копії (не змінилась)", D);
    double v;
    Print(std::string("Читання D[5][5] (поза межами): ") + (D.Get(5, 5, v) ? "успішно" : "відхилено") + "\n");

    delete[] src;
    Print("Результати записано у файл output_matrix.txt\n");
    return 0;
}
