#include "Matrix.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {

bool approxEqual(double a, double b, double eps = 1e-6) {
    return std::abs(a - b) <= eps;
}

void testTranspose() {
    Matrix m(2, 3);
    m.set(0, 0, 1.0);
    m.set(0, 1, 2.0);
    m.set(0, 2, 3.0);
    m.set(1, 0, 4.0);
    m.set(1, 1, 5.0);
    m.set(1, 2, 6.0);

    Matrix mt = m.transpose();

    assert(mt.getRows() == 3);
    assert(mt.getCols() == 2);
    assert(approxEqual(mt.get(0, 0), 1.0));
    assert(approxEqual(mt.get(2, 1), 6.0));
}

void testAdditionAndSubtraction() {
    Matrix a(2, 2);
    a.set(0, 0, 1.0);
    a.set(0, 1, 2.0);
    a.set(1, 0, 3.0);
    a.set(1, 1, 4.0);

    Matrix b(2, 2);
    b.set(0, 0, 5.0);
    b.set(0, 1, 6.0);
    b.set(1, 0, 7.0);
    b.set(1, 1, 8.0);

    Matrix sum = a + b;
    Matrix diff = b - a;

    assert(approxEqual(sum.get(1, 1), 12.0));
    assert(approxEqual(diff.get(0, 0), 4.0));
}

void testMultiplication() {
    Matrix a(2, 2);
    a.set(0, 0, 1.0);
    a.set(0, 1, 2.0);
    a.set(1, 0, 3.0);
    a.set(1, 1, 4.0);

    Matrix b(2, 2);
    b.set(0, 0, 2.0);
    b.set(0, 1, 0.0);
    b.set(1, 0, 1.0);
    b.set(1, 1, 2.0);

    Matrix c = a * b;
    assert(approxEqual(c.get(0, 0), 4.0));
    assert(approxEqual(c.get(0, 1), 4.0));
    assert(approxEqual(c.get(1, 0), 10.0));
    assert(approxEqual(c.get(1, 1), 8.0));
}

void testRank() {
    Matrix m(3, 3);
    m.set(0, 0, 1.0);
    m.set(0, 1, 2.0);
    m.set(0, 2, 3.0);
    m.set(1, 0, 2.0);
    m.set(1, 1, 4.0);
    m.set(1, 2, 6.0);
    m.set(2, 0, 1.0);
    m.set(2, 1, 1.0);
    m.set(2, 2, 1.0);

    assert(m.rank() == 2);
}

void testLargestEigenvalue() {
    Matrix m(2, 2);
    m.set(0, 0, 4.0);
    m.set(0, 1, 1.0);
    m.set(1, 0, 1.0);
    m.set(1, 1, 3.0);

    double lambda = m.largestEigenvalue(1000, 1e-10);
    assert(approxEqual(lambda, 4.6180339887, 1e-5));
}

void testSymmetricEigenvaluesJacobi() {
    Matrix m(2, 2);
    m.set(0, 0, 2.0);
    m.set(0, 1, 1.0);
    m.set(1, 0, 1.0);
    m.set(1, 1, 2.0);

    const auto eig = m.symmetricEigenvaluesJacobi();
    assert(eig.size() == 2);
    assert(approxEqual(eig[0], 1.0, 1e-6));
    assert(approxEqual(eig[1], 3.0, 1e-6));
}

void testSymmetricEigenDecompositionJacobi() {
    Matrix m(2, 2);
    m.set(0, 0, 2.0);
    m.set(0, 1, 1.0);
    m.set(1, 0, 1.0);
    m.set(1, 1, 2.0);

    const auto decomp = m.symmetricEigenDecompositionJacobi();
    const auto& eigenvalues = decomp.first;
    const auto& eigenvectors = decomp.second;
    assert(eigenvalues.size() == 2);
    assert(eigenvectors.size() == 2);

    for (int col = 0; col < 2; ++col) {
        const double lambda = eigenvalues[col];
        const double v0 = eigenvectors[0][col];
        const double v1 = eigenvectors[1][col];

        const double av0 = 2.0 * v0 + 1.0 * v1;
        const double av1 = 1.0 * v0 + 2.0 * v1;
        assert(approxEqual(av0, lambda * v0, 1e-5));
        assert(approxEqual(av1, lambda * v1, 1e-5));
    }
}

void testDimensionMismatchThrows() {
    Matrix a(2, 3);
    Matrix b(2, 2);
    bool threw = false;

    try {
        (void) (a * b);
    } catch (const std::invalid_argument&) {
        threw = true;
    }

    assert(threw);
}

} // namespace

int main() {
    std::cout << "=== Testing Matrix Class ===\n";

    testTranspose();
    testAdditionAndSubtraction();
    testMultiplication();
    testRank();
    testLargestEigenvalue();
    testSymmetricEigenvaluesJacobi();
    testSymmetricEigenDecompositionJacobi();
    testDimensionMismatchThrows();

    std::cout << "All matrix tests passed.\n";
    return 0;
}
