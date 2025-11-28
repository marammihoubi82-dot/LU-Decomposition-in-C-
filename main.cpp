#include <iostream>
#include <cmath>
using namespace std;


void luDecomposition(double A[10][10], double L[10][10], double U[10][10], int n) {
    for (int i = 0; i < n; i++) {
        // Compute elements of U (upper triangular matrix)
        for (int k = i; k < n; k++) {
            double sum = 0;
            for (int j = 0; j < i; j++)
                sum += L[i][j] * U[j][k]; // sum of products of previous columns
            U[i][k] = A[i][k] - sum; // U[i][k] = A[i][k] - sum(L*U)
        }

        // Compute elements of L (lower triangular matrix)
        for (int k = i; k < n; k++) {
            if (i == k)
                L[i][i] = 1; // Diagonal elements of L are 1
            else {
                double sum = 0;
                for (int j = 0; j < i; j++)
                    sum += L[k][j] * U[j][i]; // sum of products of previous columns

                // Check for division by zero
                if (fabs(U[i][i]) < 1e-12) {
                    cout << "Error: Division by zero (pivot = 0) at U[" << i << "][" << i << "]\n";
                    exit(0);
                }

                L[k][i] = (A[k][i] - sum) / U[i][i]; // Compute L[k][i]
            }
        }
    }
}

// Forward Substitution: Solve Ly = b

void forwardSubstitution(double L[10][10], double b[10], double y[10], int n) {
    for (int i = 0; i < n; i++) {
        double sum = 0;
        for (int j = 0; j < i; j++)
            sum += L[i][j] * y[j]; // sum of known terms
        y[i] = b[i] - sum; // compute y[i]
    }
}

// Backward Substitution: Solve Ux = y

void backwardSubstitution(double U[10][10], double y[10], double x[10], int n) {
    for (int i = n - 1; i >= 0; i--) {
        double sum = 0;
        for (int j = i + 1; j < n; j++)
            sum += U[i][j] * x[j]; // sum of known terms
        if (fabs(U[i][i]) < 1e-12) {
            cout << "Error: Division by zero (pivot = 0) at U[" << i << "][" << i << "]\n";
            exit(0);
        }
        x[i] = (y[i] - sum) / U[i][i]; // compute x[i]
    }
}

int main() {
    int n;
    cout << "Enter the size of the square matrix A: ";
    cin >> n;

    double A[10][10], L[10][10] = {0}, U[10][10] = {0};

    // Input elements of matrix A
    cout << "Enter the elements of matrix A:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            cout << "A(" << i + 1 << "," << j + 1 << ") = ";
            cin >> A[i][j];
        }

    // Input elements of vector b
    double b[10], y[10], x[10];
    cout << "Enter the elements of vector b:\n";
    for (int i = 0; i < n; i++) {
        cout << "b(" << i + 1 << ") = ";
        cin >> b[i];
    }

    luDecomposition(A, L, U, n);

    // Display the original matrix A
    cout << "\nMatrix A:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << A[i][j] << "\t";
        cout << endl;
    }

    // Display the lower triangular matrix L
    cout << "\nLower Triangular Matrix L:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << L[i][j] << "\t";
        cout << endl;
    }

    // Display the upper triangular matrix U
    cout << "\nUpper Triangular Matrix U:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << U[i][j] << "\t";
        cout << endl;
    }

    // Solve Ax = b using LU decomposition
    forwardSubstitution(L, b, y, n); // Solve Ly = b
    backwardSubstitution(U, y, x, n); // Solve Ux = y

    // Display solution vector x
    cout << "\nSolution vector x (Ax = b):\n";
    for (int i = 0; i < n; i++)
        cout << "x(" << i + 1 << ") = " << x[i] << endl;

    return 0;
}
