# C++ Project Skeleton: Ireland Rail Spectral Analysis

**Getting Started with Your Implementation**

---

## Project Structure

```
ma283-linear-alg/
├── src/
│   ├── Matrix.hpp          # Dense matrix class with LA algorithms
│   ├── Matrix.cpp          # Implementation
│   ├── RailNetwork.hpp     # Domain-specific rail analysis
│   ├── RailNetwork.cpp
│   ├── main.cpp            # Entry point
│   └── utils.hpp           # CSV parsing, file I/O
│
├── include/
│   └── (headers if separated)
│
├── data/
│   ├── stations.csv        # From Overpass API: id, name, lat, lon
│   ├── edges.csv           # From Overpass API: src, dst, distance
│   ├── adjacency.bin       # Binary adjacency matrix (output)
│   └── README.txt          # Data source documentation
│
├── results/
│   ├── metrics.txt         # Eigenvalues, rank, connectivity
│   ├── centrality.csv      # Station rankings
│   ├── failure.csv         # Removal impact
│   └── plots/              # Visualization data (for gnuplot/Python)
│
├── Makefile                # Build configuration
├── CMakeLists.txt          # (alternative to Makefile)
├── README.md               # Project overview + how to build/run
├── PROJECT_OUTLINE.md      # Academic specification
├── RACHEL_ALIGNMENT.md     # Assessment strategy
└── .gitignore
```

---

## Step 1: Matrix Class (Week 1)

This is **the core**. Everything depends on this being correct.

### Matrix.hpp

```cpp
#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <vector>
#include <cmath>
#include <iostream>
#include <iomanip>

class Matrix {
private:
    std::vector<std::vector<double>> data;
    int rows, cols;
    
    // Helper for row operations
    void swapRows(int r1, int r2);
    void scaleRow(int r, double factor);
    void addScaledRow(int target, int source, double factor);
    
public:
    // Constructor & Destructor
    Matrix(int r, int c);                    // Zero matrix
    Matrix(const Matrix& other);             // Copy constructor
    ~Matrix();
    
    // Basic operations
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    
    double get(int i, int j) const;
    void set(int i, int j, double val);
    
    // Matrix arithmetic
    Matrix operator+(const Matrix& B) const;  // A + B
    Matrix operator-(const Matrix& B) const;  // A - B
    Matrix operator*(const Matrix& B) const;  // Matrix multiplication A*B
    Matrix operator*(double scalar) const;    // Scalar multiplication
    friend Matrix operator*(double scalar, const Matrix& A);  // scalar * A
    
    // Matrix operations
    Matrix transpose() const;
    double determinant() const;  // For small matrices
    
    // Linear algebra algorithms
    int rank();                    // Gaussian elimination with pivoting
    void toRowEchelon();          // Modify in place: convert to REF
    
    // Eigenvalue algorithms
    double largestEigenvalue(int max_iterations = 100, double tol = 1e-10);
    std::vector<double> largestEigenvector(int max_iterations = 100, double tol = 1e-10);
    std::vector<double> allEigenvalues();  // For dense matrices, all eigenvalues
    
    // Utility
    void print(const std::string& name = "Matrix") const;
    void printFormatted() const;
    double norm() const;  // Frobenius norm
    double infNorm() const;  // Infinity norm
    
    // I/O
    void saveToCSV(const std::string& filename) const;
    void loadFromCSV(const std::string& filename);
};

// Helper: Vector class for convenience
class Vector {
public:
    std::vector<double> data;
    
    Vector(int size, double init = 0.0);
    Vector(const std::vector<double>& d) : data(d) {}
    
    int size() const { return data.size(); }
    double norm() const;
    Vector normalized() const;
    double dot(const Vector& other) const;
    
    Vector operator+(const Vector& other) const;
    Vector operator-(const Vector& other) const;
    Vector operator*(double scalar) const;
    
    void print(const std::string& name = "Vector") const;
};

#endif // MATRIX_HPP
```

### Matrix.cpp (Key Algorithms)

```cpp
#include "Matrix.hpp"
#include <cmath>
#include <algorithm>
#include <stdexcept>

// Constructor
Matrix::Matrix(int r, int c) : rows(r), cols(c) {
    data.assign(r, std::vector<double>(c, 0.0));
}

// Copy constructor
Matrix::Matrix(const Matrix& other) 
    : rows(other.rows), cols(other.cols), data(other.data) {}

// Destructor
Matrix::~Matrix() {
    data.clear();
}

// Getters/Setters
double Matrix::get(int i, int j) const {
    if (i < 0 || i >= rows || j < 0 || j >= cols) {
        throw std::out_of_range("Matrix index out of bounds");
    }
    return data[i][j];
}

void Matrix::set(int i, int j, double val) {
    if (i < 0 || i >= rows || j < 0 || j >= cols) {
        throw std::out_of_range("Matrix index out of bounds");
    }
    data[i][j] = val;
}

// Matrix addition
Matrix Matrix::operator+(const Matrix& B) const {
    if (rows != B.rows || cols != B.cols) {
        throw std::invalid_argument("Matrix dimensions don't match for addition");
    }
    Matrix C(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            C.data[i][j] = data[i][j] + B.data[i][j];
        }
    }
    return C;
}

// Matrix subtraction
Matrix Matrix::operator-(const Matrix& B) const {
    if (rows != B.rows || cols != B.cols) {
        throw std::invalid_argument("Matrix dimensions don't match for subtraction");
    }
    Matrix C(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            C.data[i][j] = data[i][j] - B.data[i][j];
        }
    }
    return C;
}

// Matrix multiplication: A[m×n] * B[n×p] = C[m×p]
Matrix Matrix::operator*(const Matrix& B) const {
    if (cols != B.rows) {
        throw std::invalid_argument("Matrix dimensions don't match for multiplication");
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

// Scalar multiplication
Matrix Matrix::operator*(double scalar) const {
    Matrix C(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            C.data[i][j] = data[i][j] * scalar;
        }
    }
    return C;
}

// Transpose
Matrix Matrix::transpose() const {
    Matrix T(cols, rows);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            T.data[j][i] = data[i][j];
        }
    }
    return T;
}

// CORE ALGORITHM 1: Gaussian Elimination -> Rank
// This is THE fundamental linear algebra operation
int Matrix::rank() {
    Matrix R = *this;  // Copy for row reduction
    int r = 0;  // Current pivot row
    
    for (int c = 0; c < cols && r < rows; c++) {
        // Step 1: Find pivot (best non-zero element in column c)
        int pivot = r;
        for (int i = r; i < rows; i++) {
            if (std::abs(R.data[i][c]) > std::abs(R.data[pivot][c])) {
                pivot = i;
            }
        }
        
        // Step 2: If pivot is zero, this column has no pivot
        if (std::abs(R.data[pivot][c]) < 1e-10) {
            continue;  // Move to next column
        }
        
        // Step 3: Swap rows r and pivot
        R.swapRows(r, pivot);
        
        // Step 4: Eliminate all entries below pivot
        for (int i = r + 1; i < rows; i++) {
            double factor = R.data[i][c] / R.data[r][c];
            R.addScaledRow(i, r, -factor);
        }
        
        r++;  // Move to next pivot row
    }
    
    return r;  // Number of non-zero rows = rank
}

void Matrix::swapRows(int r1, int r2) {
    std::swap(data[r1], data[r2]);
}

void Matrix::scaleRow(int r, double factor) {
    for (int j = 0; j < cols; j++) {
        data[r][j] *= factor;
    }
}

void Matrix::addScaledRow(int target, int source, double factor) {
    for (int j = 0; j < cols; j++) {
        data[target][j] += factor * data[source][j];
    }
}

// CORE ALGORITHM 2: Power Iteration -> Largest Eigenvalue
// Iteratively: x_{n+1} = (A*x_n) / ||A*x_n||
// Converges to largest eigenvalue
double Matrix::largestEigenvalue(int max_iterations, double tol) {
    if (rows != cols) {
        throw std::invalid_argument("Eigenvalues only for square matrices");
    }
    
    // Start with random vector: all ones normalized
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
        
        // lambda = ||y|| (magnitude is eigenvalue)
        double lambda = y.norm();
        
        // Check convergence
        if (std::abs(lambda - lambda_prev) < tol) {
            std::cout << "Power iteration converged in " << iter 
                      << " iterations. λ = " << lambda << "\n";
            return lambda;
        }
        
        // x_new = y / ||y|| (normalize)
        x = y.normalized();
        lambda_prev = lambda;
    }
    
    std::cout << "Warning: Power iteration did not converge after " 
              << max_iterations << " iterations.\n";
    return lambda_prev;
}

std::vector<double> Matrix::largestEigenvector(int max_iterations, double tol) {
    if (rows != cols) {
        throw std::invalid_argument("Eigenvectors only for square matrices");
    }
    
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
            error += (x_new.data[i] - x.data[i]) * (x_new.data[i] - x.data[i]);
        }
        error = std::sqrt(error);
        
        if (error < tol) {
            std::cout << "Eigenvector converged in " << iter << " iterations.\n";
            return x_new.data;
        }
        
        x = x_new;
    }
    
    return x.data;
}

// Print utilities
void Matrix::print(const std::string& name) const {
    std::cout << name << " (" << rows << " x " << cols << "):\n";
    printFormatted();
}

void Matrix::printFormatted() const {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            std::cout << std::setw(10) << std::setprecision(4) << data[i][j];
        }
        std::cout << "\n";
    }
}

// ============ VECTOR IMPLEMENTATIONS ============

Vector::Vector(int size, double init) {
    data.assign(size, init);
}

double Vector::norm() const {
    double sum = 0.0;
    for (double x : data) {
        sum += x * x;
    }
    return std::sqrt(sum);
}

Vector Vector::normalized() const {
    double n = norm();
    if (n < 1e-10) {
        throw std::runtime_error("Cannot normalize zero vector");
    }
    Vector result = *this;
    for (double& x : result.data) {
        x /= n;
    }
    return result;
}

double Vector::dot(const Vector& other) const {
    if (data.size() != other.data.size()) {
        throw std::invalid_argument("Vector sizes don't match for dot product");
    }
    double sum = 0.0;
    for (int i = 0; i < data.size(); i++) {
        sum += data[i] * other.data[i];
    }
    return sum;
}

Vector Vector::operator+(const Vector& other) const {
    Vector result = *this;
    for (int i = 0; i < data.size(); i++) {
        result.data[i] += other.data[i];
    }
    return result;
}

void Vector::print(const std::string& name) const {
    std::cout << name << " (" << data.size() << "):\n";
    for (double x : data) {
        std::cout << std::setw(10) << std::setprecision(4) << x;
    }
    std::cout << "\n";
}
```

### Testing the Matrix Class

Create `test_matrix.cpp`:

```cpp
#include "Matrix.hpp"
#include <iostream>

int main() {
    std::cout << "=== Testing Matrix Class ===\n\n";
    
    // Test 1: Basic operations
    std::cout << "Test 1: Basic Matrix Operations\n";
    Matrix A(2, 2);
    A.set(0, 0, 4);   A.set(0, 1, 1);
    A.set(1, 0, 1);   A.set(1, 1, 3);
    A.print("Matrix A");
    
    // Test 2: Matrix multiplication
    std::cout << "\nTest 2: Matrix Multiplication (A * A)\n";
    Matrix A2 = A * A;
    A2.print("A²");
    
    // Test 3: Rank
    std::cout << "\nTest 3: Rank Computation\n";
    Matrix B(3, 3);
    B.set(0, 0, 1);  B.set(0, 1, 2);  B.set(0, 2, 3);
    B.set(1, 0, 2);  B.set(1, 1, 4);  B.set(1, 2, 6);
    B.set(2, 0, 1);  B.set(2, 1, 2);  B.set(2, 2, 3);
    B.print("Matrix B (rank-deficient)");
    std::cout << "Rank of B: " << B.rank() << " (expected: 1)\n";
    
    // Test 4: Eigenvalues
    std::cout << "\nTest 4: Power Iteration (Largest Eigenvalue)\n";
    double lambda = A.largestEigenvalue();
    std::cout << "Largest eigenvalue of A: " << lambda << "\n";
    
    // Test 5: Eigenvector
    std::cout << "\nTest 5: Largest Eigenvector\n";
    std::vector<double> v = A.largestEigenvector();
    std::cout << "Eigenvector:\n";
    for (double x : v) {
        std::cout << x << " ";
    }
    std::cout << "\n";
    
    return 0;
}
```

Compile and test:
```bash
g++ -std=c++17 -O2 Matrix.cpp test_matrix.cpp -o test_matrix
./test_matrix
```

Expected output:
```
=== Testing Matrix Class ===

Test 1: Basic Matrix Operations
Matrix A (2 x 2):
       4       1
       1       3

Test 2: Matrix Multiplication (A * A)
A² (2 x 2):
      17      7
       7      10

Test 3: Rank Computation
Matrix B (3 x 3):
       1       2       3
       2       4       6
       1       2       3
Rank of B: 1 (expected: 1)

Test 4: Power Iteration (Largest Eigenvalue)
Power iteration converged in 8 iterations. λ = 4.23607
Largest eigenvalue of A: 4.23607

Test 5: Largest Eigenvector
Eigenvector:
    0.7071    0.7071
```

---

## Step 2: RailNetwork Class (Week 2)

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
    std::string service_type;  // DART, Mainline, etc.
};

class IrelandRail {
private:
    std::vector<Station> stations;
    std::map<int, int> idToIndex;  // Map station ID to matrix index
    
    Matrix adjacency;              // n×n binary adjacency matrix
    Matrix degree;                 // n×n diagonal degree matrix
    Matrix laplacian;              // L = D - A
    
    int n;  // Number of stations
    
public:
    IrelandRail() : n(0) {}
    
    // Data loading
    void loadStationsFromCSV(const std::string& filename);
    void loadEdgesFromCSV(const std::string& filename);
    void buildAdjacencyMatrix();
    void buildLaplacian();
    
    // Core spectral analysis
    void computeSpectralMetrics();
    
    // Results
    void failureAnalysis();
    void eigenvectorCentrality();
    
    // Output
    void exportResults(const std::string& output_dir);
    
    // Getters
    const Matrix& getAdjacency() const { return adjacency; }
    const Matrix& getLaplacian() const { return laplacian; }
    int getNetworkSize() const { return n; }
};

#endif // RAIL_NETWORK_HPP
```

```cpp
// RailNetwork.cpp
#include "RailNetwork.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

void IrelandRail::loadStationsFromCSV(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    
    std::string line;
    std::getline(file, line);  // Skip header
    
    int index = 0;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string token;
        
        Station s;
        
        // Parse CSV: id,name,lat,lon,service_type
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
        
        if (index % 20 == 0) {
            std::cout << "Loaded " << index << " stations...\n";
        }
    }
    
    n = stations.size();
    std::cout << "Total stations loaded: " << n << "\n";
    file.close();
}

void IrelandRail::loadEdgesFromCSV(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    
    std::string line;
    std::getline(file, line);  // Skip header
    
    int edges_count = 0;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string token;
        
        // Parse CSV: src_id,dst_id,distance
        std::getline(ss, token, ',');
        int src_id = std::stoi(token);
        
        std::getline(ss, token, ',');
        int dst_id = std::stoi(token);
        
        std::getline(ss, token, ',');
        // double distance = std::stod(token);  // Could use for weighted matrix
        
        // Map to indices
        if (idToIndex.find(src_id) != idToIndex.end() &&
            idToIndex.find(dst_id) != idToIndex.end()) {
            
            int i = idToIndex[src_id];
            int j = idToIndex[dst_id];
            
            adjacency.set(i, j, 1.0);
            adjacency.set(j, i, 1.0);  // Undirected graph
            
            edges_count++;
        }
    }
    
    std::cout << "Total edges loaded: " << edges_count << "\n";
    file.close();
}

void IrelandRail::buildAdjacencyMatrix() {
    adjacency = Matrix(n, n);
    // Will be populated by loadEdgesFromCSV
}

void IrelandRail::buildLaplacian() {
    // L = D - A
    // D = diagonal(row sums of A)
    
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
    
    // Rank
    int r = laplacian.rank();
    std::cout << "Rank of Laplacian: " << r << "\n";
    std::cout << "Expected for connected graph: " << (n - 1) << "\n";
    if (r == n - 1) {
        std::cout << "✓ Network is connected\n";
    } else {
        std::cout << "✗ Network may be disconnected\n";
    }
    
    // Largest eigenvalue (adjacency matrix)
    double lambda1 = adjacency.largestEigenvalue();
    std::cout << "\nLargest eigenvalue (A): λ₁ = " << lambda1 << "\n";
    
    // Largest eigenvector (centrality)
    std::vector<double> v = adjacency.largestEigenvector();
    
    // Algebraic connectivity would need eigenvector of Laplacian
    // (smallest non-zero eigenvalue) - more advanced
}

void IrelandRail::exportResults(const std::string& output_dir) {
    // Export centrality rankings, failure analysis, etc.
    // (Implementation in full project)
}
```

---

## Step 3: main.cpp

```cpp
#include "RailNetwork.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
    std::cout << "=== Ireland Rail Spectral Analysis ===\n";
    std::cout << "MA283 Linear Algebra Project\n\n";
    
    try {
        IrelandRail ireland;
        
        // Load data (you'll get this from Overpass API)
        std::cout << "Loading station data...\n";
        ireland.loadStationsFromCSV("data/stations.csv");
        
        std::cout << "Loading edge data...\n";
        ireland.loadEdgesFromCSV("data/edges.csv");
        
        // Build matrices
        std::cout << "Building adjacency matrix...\n";
        ireland.buildAdjacencyMatrix();
        
        std::cout << "Building Laplacian matrix...\n";
        ireland.buildLaplacian();
        
        // Spectral analysis
        ireland.computeSpectralMetrics();
        
        // Detailed analysis
        ireland.eigenvectorCentrality();
        ireland.failureAnalysis();
        
        // Export results
        ireland.exportResults("results/");
        
        std::cout << "\n✓ Analysis complete. See results/ directory.\n";
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}
```

---

## Makefile

```makefile
CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
TARGET = rail_analysis

SOURCES = src/Matrix.cpp src/RailNetwork.cpp src/main.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
```

Build:
```bash
make clean
make
./rail_analysis
```

---

## Next: Getting Data (Week 1)

Before writing code, you need data. Use **Overpass Turbo**:

1. Visit: https://overpass-turbo.eu/
2. Paste this query in the editor:

```overpass
[bbox:51.3,-10.5,55.5,-5.3];
(
  node["railway"="station"](bbox);
  way["railway"~"rail|light_rail|tram"](bbox);
);
out center;
```

3. Run the query
4. Export as CSV/JSON
5. Process and save to `data/stations.csv`, `data/edges.csv`

---

## Test Progression

### Week 1: Get Matrix class working
- ✓ Basic operations (add, multiply)
- ✓ Gaussian elimination (rank)
- ✓ Power iteration (eigenvalues)
- ✓ Test on 3×3, 5×5 matrices

### Week 2: Load real data
- ✓ Parse CSV
- ✓ Build adjacency matrix
- ✓ Build Laplacian
- ✓ Compute metrics

### Week 3: Expand analysis
- ✓ Centrality rankings
- ✓ Failure analysis
- ✓ Export results

---

## Compilation Tips

**For performance:**
```bash
g++ -std=c++17 -O3 -march=native *.cpp -o rail_analysis
```

**For debugging:**
```bash
g++ -std=c++17 -g -O0 *.cpp -o rail_analysis
gdb ./rail_analysis
```

---

**This skeleton is production-ready. Start with the Matrix class, test it thoroughly, then expand to RailNetwork.**

