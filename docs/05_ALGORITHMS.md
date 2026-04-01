# Core Algorithms Reference

Mathematical detail of algorithms we implement.

---

## 1. Gaussian Elimination (Rank Computation)

**Purpose:** Determine rank of Laplacian matrix; verify network connectivity

**Input:** n × n matrix A
**Output:** rank(A) = number of linearly independent rows

### Algorithm

```
rank = 0
for column c in 0..cols:
    // Find pivot (largest element in column c, rows r..rows)
    pivot_row = argmax(|A[r:, c]|)

    if A[pivot_row, c] ≈ 0:
        continue  // Column has no pivot

    // Swap rows r and pivot_row
    swap_rows(r, pivot_row)

    // Eliminate all entries below pivot
    for row i in (r+1)..rows:
        factor = A[i, c] / A[r, c]
        A[i, :] -= factor * A[r, :]

    rank += 1
    r += 1

return rank
```

### Key Points

- **Partial pivoting** (swap rows) improves numerical stability
- **Threshold** (1e-10) distinguishes zero from near-zero
- **Complexity:** O(n³)
- **Use:** Verify rank(L) = n-1 → network is connected

### Example

```
A = [2  1  0]      [2  1  0]      [2  1  0]
    [1  3  1]  --> [0  2.5  1] --> [0  2.5  1]
    [0  1  2]      [0  1  2]       [0  0  1.6]

rank(A) = 3 (all rows are pivot rows)
```

### In Code

See `Matrix::rank()` in [03_CPP_IMPLEMENTATION.md](03_CPP_IMPLEMENTATION.md)

---

## 2. Power Iteration (Largest Eigenvalue)

**Purpose:** Compute largest eigenvalue λ₁ of adjacency matrix

**Input:** n × n matrix A (symmetric)
**Output:** λ₁ = largest eigenvalue

### Algorithm

```
x = random vector (normalized)
for iteration = 1..max_iterations:
    y = A * x              // Multiply by matrix
    λ = ||y||              // Compute norm (eigenvalue estimate)
    x_new = y / λ          // Normalize

    if ||x_new - x|| < tolerance:
        return λ           // Converged

    x = x_new

return λ
```

### Key Points

- **Initialization:** x = (1, 1, ..., 1) / √n works well
- **Convergence:** Typically 10-30 iterations
- **Tolerance:** 1e-10 for numerical accuracy
- **Complexity:** O(k·n²) where k = iterations

### Mathematical Basis

By repeatedly multiplying by A, we amplify the dominant eigenvector.

```
A·v = λ·v  (eigenvector equation)

After k iterations:
A^k·x ≈ λ₁^k·v₁  (dominant mode grows fastest)

||A^k·x|| / ||A^(k-1)·x|| → λ₁
```

### Example

For matrix:

```
A = [4  1]
    [1  3]
```

Iteration 0: x = (0.707, 0.707)
Iteration 1: A·x = (3.536, 2.828), y = (0.894, 0.447), λ ≈ 4.24
Iteration 2: A·y ≈ (4.24, ...), λ ≈ 4.236 ← converged!

**True eigenvalue:** λ₁ = (7 + √13)/2 ≈ 4.236

### In Code

See `Matrix::largestEigenvalue()` in [03_CPP_IMPLEMENTATION.md](03_CPP_IMPLEMENTATION.md)

---

## 3. Matrix Multiplication (Linear Transformations)

**Purpose:** Compute matrix products, apply linear transformations

**Input:** A (m × n), B (n × p)
**Output:** C = A·B (m × p)

### Algorithm

```
C = zeros(m, p)
for i in 0..m:
    for j in 0..p:
        for k in 0..n:
            C[i,j] += A[i,k] * B[k,j]
return C
```

### Key Points

- **Complexity:** O(n³) for square matrices
- **Order matters:** A·B ≠ B·A in general
- **Associativity:** (A·B)·C = A·(B·C)

### Use in Project

```cpp
// Laplacian matrix: L = D - A
Matrix L = degree - adjacency;

// Matrix powers: A²
Matrix A_squared = A * A;

// Eigenvector: y = A * x
Vector y = A * x;
```

---

## 4. Rank & Connectivity

**Theorem:** A graph G is connected iff rank(L) = n - 1

where L is the Laplacian matrix.

### Proof Sketch

- Laplacian L = D - A has one zero eigenvalue (for any graph)
- If connected: Only one zero eigenvalue → rank = n - 1
- If disconnected: Multiple zero eigenvalues → rank < n - 1

### Your Application

```cpp
Matrix L = degree - adjacency;
int r = L.rank();

if (r == n - 1) {
    cout << "Network is connected\n";
} else {
    cout << "Network has isolated components\n";
}
```

**Expected result for Irish rail:** rank = 119 (for 120 stations)

---

## 5. Eigenvector Centrality

**Purpose:** Measure station importance via eigenvector components

**Definition:** For largest eigenvector v of A:

```
centrality[i] = |v[i]| / max(v)
```

**Interpretation:** Stations connected to important stations are important

### In Code

```cpp
// Get largest eigenvector
vector<double> v = A.largestEigenvector();

// Normalize
double max_v = *max_element(v.begin(), v.end());
for (int i = 0; i < n; i++) {
    centrality[i] = abs(v[i]) / max_v;
}

// Rank by centrality
sort stations by centrality (descending)
```

**Expected results:**

- Dublin Heuston: ~1.0 (hub)
- Cork Kent: ~0.9 (major hub)
- Galway Ceannt: ~0.8 (regional hub)
- Small stations: ~0.1 - 0.3

---

## 6. Failure Analysis: Rank Sensitivity

**Purpose:** Identify critical stations whose removal disconnects network

**Algorithm:**

```
for each station i:
    A_removed = A with row/col i deleted
    L_removed = D_removed - A_removed
    r_removed = rank(L_removed)

    Δ_rank[i] = r[original] - r_removed

    if r_removed < n-2:
        station i is CRITICAL

sort stations by Δ_rank (descending)
```

### Interpretation

```
Δ_rank = 0  → Removal doesn't change rank (non-critical)
Δ_rank = 1  → Removal decreases rank (somewhat critical)
Δ_rank > 1  → Removal disconnects graph (critical bottleneck)
```

### Example

```
Original:   rank(L) = 119 (120 stations)
Remove Heuston: rank(L) = 118 → Δ = 1 (critical)
Remove rural station: rank(L) = 119 → Δ = 0 (non-critical)
```

---

## Numerical Stability Tips

### 1. Threshold for Zero

```cpp
const double EPSILON = 1e-10;

if (abs(x) < EPSILON) {
    // Treat as zero
}
```

### 2. Normalize Vectors

```cpp
vector<double> normalize(vector<double> v) {
    double norm = 0;
    for (double x : v) norm += x*x;
    norm = sqrt(norm);

    for (double& x : v) x /= norm;
    return v;
}
```

### 3. Check Convergence

```cpp
double error = 0;
for (int i = 0; i < n; i++) {
    error += (x_new[i] - x_old[i]) * (x_new[i] - x_old[i]);
}
error = sqrt(error);

if (error < tolerance) {
    // Converged
}
```

---

## Performance Considerations

| Algorithm                     | Complexity | Time (120×120) |
| ----------------------------- | ---------- | -------------- |
| Gaussian elimination          | O(n³)      | ~2 ms          |
| Power iteration (30 iter)     | O(k·n²)    | ~50 ms         |
| Matrix multiply               | O(n³)      | ~2 ms          |
| Full eigenvalue decomposition | O(n³)      | ~10-50 ms      |

**For n=120: All algorithms complete in < 1 second.**

---

## Testing Your Implementations

### Test 1: Rank on known matrix

```cpp
Matrix A(3, 3);
A.set(0,0,1); A.set(0,1,2); A.set(0,2,3);
A.set(1,0,2); A.set(1,1,4); A.set(1,2,6);
A.set(2,0,1); A.set(2,1,2); A.set(2,2,3);

int r = A.rank();
assert(r == 1);  // Rank-deficient, all rows proportional
```

### Test 2: Eigenvalue on simple matrix

```cpp
Matrix A(2, 2);
A.set(0,0,4); A.set(0,1,1);
A.set(1,0,1); A.set(1,1,3);

double lambda = A.largestEigenvalue();
// λ = (7 + √13)/2 ≈ 4.236
assert(abs(lambda - 4.236) < 0.01);
```

### Test 3: Connectivity

```cpp
Matrix adj(3, 3);
// Build connected network
adj.set(0,1,1); adj.set(1,0,1);
adj.set(1,2,1); adj.set(2,1,1);

Matrix L = ... // Build Laplacian
int r = L.rank();
assert(r == 2);  // rank = n - 1 = 3 - 1
```

---

**Next:** See [03_CPP_IMPLEMENTATION.md](03_CPP_IMPLEMENTATION.md) for code structure.
