#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <utility>
#include <string>
#include <vector>

class Matrix {

private:
    std::vector<std::vector<double>> data;
    int rows;
    int cols;

public:
    Matrix(int r, int c);
    double get(int i, int j) const;
    void set(int i, int j, double val);
    void print() const;
    void randomFill(double min = 0.0, double max = 10.0);
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    Matrix transpose() const;
    Matrix operator+(const Matrix& a) const;
    Matrix operator-(const Matrix& a) const;
    Matrix operator*(const Matrix& a) const;
    Matrix scalar(double s) const;
    int rank(double eps = 1e-10) const;
    double largestEigenvalue(int maxIterations = 1000, double tol = 1e-9) const;
    std::vector<double> symmetricEigenvaluesJacobi(int maxIterations = 200, double tol = 1e-10) const;
    std::pair<std::vector<double>, std::vector<std::vector<double>>> symmetricEigenDecompositionJacobi(int maxIterations = 200, double tol = 1e-10) const;

};

#endif
