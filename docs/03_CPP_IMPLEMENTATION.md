# C++ Implementation Guide

Code structure and key implementations.

---

## File Organization

```
include/
├── Matrix.hpp           # Matrix class interface
└── RailNetwork.hpp      # Rail network domain logic

src/
├── Matrix.cpp           # Matrix implementation (~400 lines)
├── RailNetwork.cpp      # Rail network implementation (~300 lines)
└── main.cpp             # Entry point (~50 lines)

tests/
├── test_matrix.cpp      # Matrix class unit tests
└── test_rail.cpp        # Integration tests
```

---

## Matrix.hpp (Header)

```cpp
#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <vector>
#include <cmath>
#include <iostream>

class Matrix {
private:
    std::vector<std::vector<double>> data;
    int rows, cols;
    
    // Helpers for row operations
    void swapRows(int r1, int r2);
    void scaleRow(int r, double factor);
    void addScaledRow(int target, int source, double factor);
    
public:
    // Constructor & Destructor
    Matrix(int r, int c);              // Zero matrix
    Matrix(const Matrix& other);       // Copy constructor
    ~Matrix();
    
    // Getters
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    double get(int i, int j) const;
    void set(int i, int j, double val);
    
    // Arithmetic Operators
    Matrix operator+(const Matrix& B) const;  // A + B
    Matrix operator-(const Matrix& B) const;  // A - B
    Matrix operator*(const Matrix& B) const;  // A * B (matrix mult)
    Matrix operator*(double scalar) const;    // A * 5
    
    // Matrix Operations
    Matrix transpose() const;
    double determinant() const;
    
    // Linear Algebra Algorithms
    int rank();                    // Gaussian elimination
    double largestEigenvalue(int max_iter = 100);
    std::vector<double> largestEigenvector(int max_iter = 100);
    std::vector<double> allEigenvalues();
    
    // Utility
    void print(const std::string& name = "") const;
    double norm() const;  // Frobenius norm
};

// Helper: Vector class
class Vector {
public:
    std::vector<double> data;
    
    Vector(int size, double init = 0.0);
    int size() const { return data.size(); }
    double norm() const;
    Vector normalized() const;
    double dot(const Vector& other) const;
    
    Vector operator+(const Vector& other) const;
    Vector operator-(const Vector& other) const;
    Vector operator*(double scalar) const;
};

#endif
```

---

## Matrix.cpp (Implementation Highlights)

### Constructor

```cpp
Matrix::Matrix(int r, int c) : rows(r), cols(c) {
    data.assign(r, std::vector<double>(c, 0.0));
}

Matrix::Matrix(const Matrix& other) 
    : rows(other.rows), cols(other.cols), data(other.data) {}

Matrix::~Matrix() {
    data.clear();
}
```

### Gaussian Elimination (Key Algorithm)

```cpp
int Matrix::rank() {
    Matrix R = *this;  // Copy for row reduction
    int r = 0;  // Current pivot row
    
    for (int c = 0; c < cols && r < rows; c++) {
        // Step 1: Find best pivot in column c
        int pivot = r;
        for (int i = r; i < rows; i++) {
            if (std::abs(R.data[i][c]) > std::abs(R.data[pivot][c])) {
                pivot = i;
            }
        }
        
        // Step 2: Skip if column has no pivot
        if (std::abs(R.data[pivot][c]) < 1e-10) {
            continue;
        }
        
        // Step 3: Swap rows
        R.swapRows(r, pivot);
        
        // Step 4: Eliminate below pivot
        for (int i = r + 1; i < rows; i++) {
            double factor = R.data[i][c] / R.data[r][c];
            R.addScaledRow(i, r, -factor);
        }
        
        r++;  // Move to next pivot row
    }
    
    return r;  // Rank = number of pivot rows
}

void Matrix::swapRows(int r1, int r2) {
    std::swap(data[r1], data[r2]);
}

void Matrix::addScaledRow(int target, int source, double factor) {
    for (int j = 0; j < cols; j++) {
        data[target][j] += factor * data[source][j];
    }
}
```

### Power Iteration (Eigenvalue Algorithm)

```cpp
double Matrix::largestEigenvalue(int max_iterations, double tol) {
    if (rows != cols) {
        throw std::invalid_argument("Need square matrix");
    }
    
    // Initialize: x = (1, 1, ..., 1) / sqrt(n)
    Vector x(rows, 1.0 / std::sqrt(rows));
    double lambda_prev = 0.0;
    
    for (int iter = 0; iter < max_iterations; iter++) {
        // y = A * x
        Vector y(rows, 0.0);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                y.data[i] += data[i][j] * x.data[j];
            }
        }
        
        // lambda = ||y||
        double lambda = y.norm();
        
        // Check convergence
        if (std::abs(lambda - lambda_prev) < tol) {
            std::cout << "  Converged in " << iter << " iterations\n";
            return lambda;
        }
        
        // x = y / ||y|| (normalize)
        x = y.normalized();
        lambda_prev = lambda;
    }
    
    std::cout << "  Warning: did not converge\n";
    return lambda_prev;
}

std::vector<double> Matrix::largestEigenvector(int max_iterations, double tol) {
    Vector x(rows, 1.0 / std::sqrt(rows));
    
    for (int iter = 0; iter < max_iterations; iter++) {
        Vector y(rows, 0.0);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                y.data[i] += data[i][j] * x.data[j];
            }
        }
        
        Vector x_new = y.normalized();
        
        // Check convergence
        double error = 0.0;
        for (int i = 0; i < rows; i++) {
            double diff = x_new.data[i] - x.data[i];
            error += diff * diff;
        }
        error = std::sqrt(error);
        
        if (error < tol) {
            return x_new.data;
        }
        
        x = x_new;
    }
    
    return x.data;
}
```

### Matrix Arithmetic

```cpp
Matrix Matrix::operator*(const Matrix& B) const {
    if (cols != B.rows) {
        throw std::invalid_argument("Dimension mismatch");
    }
    
    Matrix C(rows, B.cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < B.cols; j++) {
            double sum = 0.0;
            for (int k = 0; k < cols; k++) {
                sum += data[i][k] * B.data[k][j];
            }
            C.data[i][j] = sum;
        }
    }
    return C;
}

Matrix Matrix::operator+(const Matrix& B) const {
    if (rows != B.rows || cols != B.cols) {
        throw std::invalid_argument("Size mismatch");
    }
    
    Matrix C(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            C.data[i][j] = data[i][j] + B.data[i][j];
        }
    }
    return C;
}

Matrix Matrix::operator-(const Matrix& B) const {
    if (rows != B.rows || cols != B.cols) {
        throw std::invalid_argument("Size mismatch");
    }
    
    Matrix C(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            C.data[i][j] = data[i][j] - B.data[i][j];
        }
    }
    return C;
}
```

---

## RailNetwork.hpp

```cpp
#ifndef RAIL_NETWORK_HPP
#define RAIL_NETWORK_HPP

#include "Matrix.hpp"
#include <string>
#include <vector>
#include <map>

struct Station {
    int id;
    std::string name;
    double lat, lon;
    std::string service_type;
};

class IrelandRail {
private:
    std::vector<Station> stations;
    std::map<int, int> idToIndex;   // id -> matrix index
    
    Matrix adjacency;
    Matrix degree;
    Matrix laplacian;
    
    int n;  // Number of stations
    
public:
    IrelandRail() : n(0) {}
    
    // Data Loading
    void loadStationsFromCSV(const std::string& filename);
    void loadEdgesFromCSV(const std::string& filename);
    
    // Matrix Construction
    void buildAdjacencyMatrix();
    void buildLaplacian();
    
    // Analysis
    void computeSpectralMetrics();
    void analyzeEigenvectorCentrality();
    void analyzeFailureScenarios();
    
    // Output
    void exportResults(const std::string& output_dir);
    
    // Getters
    int getNetworkSize() const { return n; }
    const Matrix& getAdjacency() const { return adjacency; }
    const Matrix& getLaplacian() const { return laplacian; }
};

#endif
```

---

## RailNetwork.cpp (Key Methods)

```cpp
void IrelandRail::loadStationsFromCSV(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open: " + filename);
    }
    
    std::string line;
    std::getline(file, line);  // Skip header
    
    int index = 0;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string token;
        
        Station s;
        std::getline(ss, token, ',');
        s.id = std::stoi(token);
        std::getline(ss, s.name, ',');
        std::getline(ss, token, ',');
        s.lat = std::stod(token);
        std::getline(ss, token, ',');
        s.lon = std::stod(token);
        std::getline(ss, s.service_type, ',');
        
        stations.push_back(s);
        idToIndex[s.id] = index++;
    }
    
    n = stations.size();
    std::cout << "Loaded " << n << " stations\n";
    file.close();
}

void IrelandRail::buildLaplacian() {
    // L = D - A where D = diagonal(row sums)
    
    degree = Matrix(n, n);
    for (int i = 0; i < n; i++) {
        double d = 0;
        for (int j = 0; j < n; j++) {
            d += adjacency.get(i, j);
        }
        degree.set(i, i, d);
    }
    
    laplacian = degree - adjacency;
}

void IrelandRail::computeSpectralMetrics() {
    std::cout << "\n=== SPECTRAL ANALYSIS ===\n";
    
    // Rank (connectivity)
    int r = laplacian.rank();
    std::cout << "Rank of Laplacian: " << r << " / " << (n-1) << "\n";
    if (r == n - 1) {
        std::cout << "✓ Network is connected\n";
    } else {
        std::cout << "✗ Network has isolated regions\n";
    }
    
    // Largest eigenvalue
    double lambda1 = adjacency.largestEigenvalue();
    std::cout << "Largest eigenvalue λ₁: " << lambda1 << "\n";
    
    // Eigenvector (centrality)
    std::vector<double> v = adjacency.largestEigenvector();
    std::cout << "Computed eigenvector (centrality): " 
              << v[0] << ", " << v[1] << ", ...\n";
}

void IrelandRail::analyzeEigenvectorCentrality() {
    std::cout << "\n=== EIGENVECTOR CENTRALITY ===\n";
    
    std::vector<double> v = adjacency.largestEigenvector();
    
    // Normalize
    double max_v = 0;
    for (double x : v) {
        if (std::abs(x) > max_v) max_v = std::abs(x);
    }
    
    // Rank stations
    std::vector<std::pair<double, std::string>> rankings;
    for (int i = 0; i < n; i++) {
        rankings.push_back({
            std::abs(v[i]) / max_v,
            stations[i].name
        });
    }
    
    std::sort(rankings.rbegin(), rankings.rend());
    
    std::cout << "Top 10 stations by importance:\n";
    for (int i = 0; i < 10 && i < rankings.size(); i++) {
        std::cout << (i+1) << ". " << rankings[i].second 
                  << " (" << rankings[i].first << ")\n";
    }
}
```

---

## main.cpp

```cpp
#include "RailNetwork.hpp"
#include <iostream>

int main() {
    std::cout << "=== Ireland Rail Spectral Analysis ===\n";
    std::cout << "MA283 Linear Algebra Project\n\n";
    
    try {
        IrelandRail ireland;
        
        // Load data
        std::cout << "Loading stations...\n";
        ireland.loadStationsFromCSV("data/stations.csv");
        
        std::cout << "Loading edges...\n";
        ireland.loadEdgesFromCSV("data/edges.csv");
        
        // Build matrices
        std::cout << "Building matrices...\n";
        ireland.buildAdjacencyMatrix();
        ireland.buildLaplacian();
        
        // Analyze
        std::cout << "Computing spectral metrics...\n";
        ireland.computeSpectralMetrics();
        
        // Results
        ireland.analyzeEigenvectorCentrality();
        ireland.analyzeFailureScenarios();
        
        // Export
        ireland.exportResults("results/");
        
        std::cout << "\n✓ Complete\n";
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}
```

---

## Compilation

### Using Make

```bash
make clean
make
./rail_analysis
```

### Using CMake

```bash
mkdir build
cd build
cmake ..
make
./rail_analysis
```

### Manual Compilation

```bash
g++ -std=c++17 -O2 -c src/Matrix.cpp -o Matrix.o
g++ -std=c++17 -O2 -c src/RailNetwork.cpp -o RailNetwork.o
g++ -std=c++17 -O2 -c src/main.cpp -o main.o
g++ -O2 Matrix.o RailNetwork.o main.o -o rail_analysis
./rail_analysis
```

---

## Testing

### Unit Test: Matrix Class

```bash
make test
./build/test_matrix
```

### Expected output:

```
=== Testing Matrix Class ===

Test 1: Basic Operations
Matrix A (2 x 2):
       4       1
       1       3

Test 2: Rank
Rank of B: 1 ✓

Test 3: Eigenvalues
Largest eigenvalue: 4.236 ✓

Test 4: Power Iteration
Power iteration converged in 8 iterations ✓
```

---

## Debugging

### Enable Debug Symbols

```bash
g++ -std=c++17 -g -O0 -c src/*.cpp
g++ -g -O0 *.o -o rail_analysis
gdb ./rail_analysis
```

### Common Issues

1. **Compilation error: "vector not found"**
   - Missing `#include <vector>`

2. **Runtime error: "Dimension mismatch"**
   - Check matrix sizes before operations

3. **Eigenvalue convergence fails**
   - Check matrix is symmetric
   - Increase `max_iterations`
   - Reduce `tolerance` (1e-10)

---

## Performance Tips

- For large matrices (n > 500), consider sparse matrix format
- Power iteration is O(k·n²); Gaussian elimination is O(n³)
- Cache locality: iterate row-wise, not column-wise

---

**Next:** See [02_RACHEL_ALIGNMENT.md](02_RACHEL_ALIGNMENT.md) for how to write the report.
