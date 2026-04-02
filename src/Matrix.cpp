#include "Matrix.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>

Matrix::Matrix(int r, int c) : rows(r), cols(c) {
    if (r < 0 || c < 0) {
        throw std::invalid_argument("matrix dimensions must be non-negative");
    }
    data.assign(r, std::vector<double>(c, 0.0));
}

double Matrix::get(int i, int j) const {
    if (i < 0 || i >= rows || j < 0 || j >= cols) {
        throw std::out_of_range("matrix index out of range");
    }
    return data[i][j];
}

void Matrix::set(int i, int j, double val) {
    if (i < 0 || i >= rows || j < 0 || j >= cols) {
        throw std::out_of_range("matrix index out of range");
    }
    data[i][j] = val;
}

void Matrix::print() const {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            std::cout << std::setw(10) << data[i][j] << " ";
        }
        std::cout << '\n';
    }
}

void Matrix::randomFill(double min, double max) {
    if (min > max) {
        throw std::invalid_argument("randomFill min must be <= max");
    }
    std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<double> dis(min, max);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            data[i][j] = dis(gen);
        }
    }
}

Matrix Matrix::transpose() const {
    Matrix result(cols, rows);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            result.data[j][i] = data[i][j];
        }
    }
    return result;
}

Matrix Matrix::operator+(const Matrix& a) const {
    if (rows != a.rows || cols != a.cols) {
        throw std::invalid_argument("matrices must have the same dimensions for addition");
    }

    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            result.data[i][j] = data[i][j] + a.data[i][j];
        }
    }
    return result;
}

Matrix Matrix::operator-(const Matrix& a) const {
    if (rows != a.rows || cols != a.cols) {
        throw std::invalid_argument("matrices must have the same dimensions for subtraction");
    }

    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            result.data[i][j] = data[i][j] - a.data[i][j];
        }
    }
    return result;
}

Matrix Matrix::operator*(const Matrix& a) const {
    if (cols != a.rows) {
        throw std::invalid_argument("matrix multiplication requires lhs.cols == rhs.rows");
    }

    Matrix result(rows, a.cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < a.cols; ++j) {
            double sum = 0.0;
            for (int k = 0; k < cols; ++k) {
                sum += data[i][k] * a.data[k][j];
            }
            result.data[i][j] = sum;
        }
    }
    return result;
}

Matrix Matrix::scalar(double s) const {
    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            result.data[i][j] = s * data[i][j];
        }
    }
    return result;
}

int Matrix::rank(double eps) const {
    std::vector<std::vector<double>> reduced = data;
    int rankValue = 0;
    int pivotRow = 0;

    for (int col = 0; col < cols && pivotRow < rows; ++col) {
        int best = pivotRow;
        for (int row = pivotRow + 1; row < rows; ++row) {
            if (std::abs(reduced[row][col]) > std::abs(reduced[best][col])) {
                best = row;
            }
        }

        if (std::abs(reduced[best][col]) < eps) {
            continue;
        }

        if (best != pivotRow) {
            std::swap(reduced[best], reduced[pivotRow]);
        }

        const double pivot = reduced[pivotRow][col];
        for (int row = pivotRow + 1; row < rows; ++row) {
            const double factor = reduced[row][col] / pivot;
            for (int c = col; c < cols; ++c) {
                reduced[row][c] -= factor * reduced[pivotRow][c];
            }
        }

        ++pivotRow;
        ++rankValue;
    }

    return rankValue;
}

double Matrix::largestEigenvalue(int maxIterations, double tol) const {
    if (rows != cols) {
        throw std::invalid_argument("largestEigenvalue requires a square matrix");
    }
    if (rows == 0) {
        return 0.0;
    }

    std::vector<double> x(rows, 1.0 / std::sqrt(static_cast<double>(rows)));
    double lambdaPrev = 0.0;

    for (int iter = 0; iter < maxIterations; ++iter) {
        std::vector<double> y(rows, 0.0);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                y[i] += data[i][j] * x[j];
            }
        }

        double yNorm = 0.0;
        for (double v : y) {
            yNorm += v * v;
        }
        yNorm = std::sqrt(yNorm);

        if (yNorm < tol) {
            return 0.0;
        }

        for (int i = 0; i < rows; ++i) {
            x[i] = y[i] / yNorm;
        }

        double lambda = 0.0;
        for (int i = 0; i < rows; ++i) {
            double ax_i = 0.0;
            for (int j = 0; j < cols; ++j) {
                ax_i += data[i][j] * x[j];
            }
            lambda += x[i] * ax_i;
        }

        if (std::abs(lambda - lambdaPrev) < tol) {
            return lambda;
        }

        lambdaPrev = lambda;
    }

    return lambdaPrev;
}

std::vector<double> Matrix::symmetricEigenvaluesJacobi(int maxIterations, double tol) const {
    return symmetricEigenDecompositionJacobi(maxIterations, tol).first;
}

std::pair<std::vector<double>, std::vector<std::vector<double>>> Matrix::symmetricEigenDecompositionJacobi(int maxIterations, double tol) const {
    // Jacobi eigenvalue method for symmetric matrices.
    // Goal: find eigenvalues λ and eigenvectors v such that M*v = λ*v
    // Method: iteratively apply 2D rotations to zero out off-diagonal entries.
    // When off-diagonal entries are nearly zero, diagonal entries are the eigenvalues.
    
    if (rows != cols) {
        throw std::invalid_argument("symmetricEigenvaluesJacobi requires a square matrix");
    }

    const int n = rows;
    if (n == 0) {
        return {{}, {}};
    }

    // Work on a copy of the matrix; accumulate rotations in v
    std::vector<std::vector<double>> a = data;
    std::vector<std::vector<double>> v(n, std::vector<double>(n, 0.0));
    for (int i = 0; i < n; ++i) {
        v[i][i] = 1.0;  // v starts as identity
    }

    for (int iter = 0; iter < maxIterations; ++iter) {
        // Find the largest off-diagonal entry a[p][q]
        int p = 0;
        int q = 1;
        double maxOffDiag = 0.0;

        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                const double value = std::abs(a[i][j]);
                if (value > maxOffDiag) {
                    maxOffDiag = value;
                    p = i;
                    q = j;
                }
            }
        }

        // If all off-diagonal entries are small, we have converged
        if (maxOffDiag < tol) {
            break;
        }

        // Compute a Givens rotation to zero out a[p][q]
        const double app = a[p][p];
        const double aqq = a[q][q];
        const double apq = a[p][q];

        const double tau = (aqq - app) / (2.0 * apq);
        const double tSign = (tau >= 0.0) ? 1.0 : -1.0;
        const double t = tSign / (std::abs(tau) + std::sqrt(1.0 + tau * tau));
        const double c = 1.0 / std::sqrt(1.0 + t * t);
        const double s = t * c;

        // Apply rotation: zero out a[p][q] and a[q][p]
        for (int k = 0; k < n; ++k) {
            if (k == p || k == q) {
                continue;
            }

            const double aik = a[k][p];
            const double akq = a[k][q];

            a[k][p] = c * aik - s * akq;
            a[p][k] = a[k][p];

            a[k][q] = s * aik + c * akq;
            a[q][k] = a[k][q];
        }

        // Update diagonal blocks
        const double newApp = c * c * app - 2.0 * s * c * apq + s * s * aqq;
        const double newAqq = s * s * app + 2.0 * s * c * apq + c * c * aqq;

        a[p][p] = newApp;
        a[q][q] = newAqq;
        a[p][q] = 0.0;
        a[q][p] = 0.0;

        // Accumulate the rotation into v
        for (int k = 0; k < n; ++k) {
            const double vip = v[k][p];
            const double viq = v[k][q];
            v[k][p] = c * vip - s * viq;
            v[k][q] = s * vip + c * viq;
        }
    }

    // Extract eigenvalues (diagonal of a) and eigenvectors (columns of v)
    std::vector<std::pair<double, int>> eigIdx;
    eigIdx.reserve(n);
    for (int i = 0; i < n; ++i) {
        eigIdx.push_back({a[i][i], i});
    }
    // Sort eigenvalues from smallest to largest
    std::sort(eigIdx.begin(), eigIdx.end(), [](const auto& lhs, const auto& rhs) {
        return lhs.first < rhs.first;
    });

    std::vector<double> eigenvalues;
    std::vector<std::vector<double>> eigenvectors;
    eigenvalues.reserve(n);
    eigenvectors.assign(n, std::vector<double>(n, 0.0));

    for (int col = 0; col < n; ++col) {
        eigenvalues.push_back(eigIdx[col].first);
        const int srcCol = eigIdx[col].second;
        for (int row = 0; row < n; ++row) {
            eigenvectors[row][col] = v[row][srcCol];
        }
    }

    return {eigenvalues, eigenvectors};
}
