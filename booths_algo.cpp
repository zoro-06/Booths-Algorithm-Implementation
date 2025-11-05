#include <iostream>
#include <iomanip> // For setw, setfill, hex
#include <chrono>  // For timing
#include <string>  // For string

using namespace std;

/**
 * @brief Performs 32-bit signed multiplication using Booth's Algorithm.
 */
long long boothsAlgorithm(int M_in, int Q_in) {
    long long M = M_in;
    long long A = 0;
    long long Q = Q_in;
    int Q_neg_1 = 0; 
    int n = 32;      

    for (int i = 0; i < n; i++) {
        int q0 = (int)Q & 1;
        if (q0 == 1 && Q_neg_1 == 0) { A = A - M; } 
        else if (q0 == 0 && Q_neg_1 == 1) { A = A + M; }
        Q_neg_1 = q0;
        long long combined = (A << 32) | ((unsigned int)Q);
        combined = combined >> 1;
        A = combined >> 32;
        Q = (int)combined;
    }
    return (A << 32) | ((unsigned int)Q);
}

/**
 * @brief Performs 32-bit signed multiplication using simple shift-and-add method.
 */
long long simpleShiftAdd(int M_in, int Q_in) {
    long long M = M_in;
    long long Q = Q_in;
    long long product = 0;

    // If multiplier is negative, make it positive and negate the multiplicand
    if (Q < 0) {
        M = -M;
        Q = -Q;
    }

    // Now Q is positive, just do the grade-school loop
    // We only need to check the 32 bits of the original multiplier
    for (int i = 0; i < 32; ++i) {
        // If the i-th bit of Q is 1...
        if ((Q >> i) & 1) {
            // ...add M shifted left by i
            product += (M << i);
        }
    }
    return product;
}


int main() {
    int multiplicand, multiplier;

    cout << "--- Booth's Algorithm (32-bit) ---\n";
    cout << "Enter the multiplicand (M): ";
    cin >> multiplicand;
    if (cin.fail()) { cout << "Error: Not a valid int.\n"; return 1; }

    cout << "Enter the multiplier (Q): ";
    cin >> multiplier;
    if (cin.fail()) { cout << "Error: Not a valid int.\n"; return 1; }

    const int RUNS = 100000000; // 100 Million runs

    // --- Time Booth's Algorithm ---
    auto start_booth = chrono::high_resolution_clock::now();
    volatile long long boothProduct; 
    for(int i = 0; i < RUNS; ++i) {
        boothProduct = boothsAlgorithm(multiplicand, multiplier);
    }
    auto end_booth = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration_booth = end_booth - start_booth;

    // --- Time Simple Shift-and-Add ---
    auto start_simple = chrono::high_resolution_clock::now();
    volatile long long simpleProduct;
    for(int i = 0; i < RUNS; ++i) {
        simpleProduct = simpleShiftAdd(multiplicand, multiplier);
    }
    auto end_simple = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration_simple = end_simple - start_simple;

    // --- Time Standard Multiplication ---
    auto start_check = chrono::high_resolution_clock::now();
    volatile long long checkProduct;
    for(int i = 0; i < RUNS; ++i) {
        checkProduct = (long long)multiplicand * multiplier;
    }
    auto end_check = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration_check = end_check - start_check;

    // --- Print Results ---
    cout << "\n--- Verification ---\n";
    cout << "Booth's Product:      " << boothProduct << "\n";
    cout << "Simple Method Product: " << simpleProduct << "\n";
    cout << "Check Product:        " << checkProduct << "\n";
    
    bool all_match = (boothProduct == checkProduct) && (simpleProduct == checkProduct);
    if (all_match) {
        cout << "Verification: \x1B[32mSUCCESS (All match)\x1B[0m\n";
    } else {
        cout << "Verification: \x1B[31mFAILED\x1B[0m\n";
    }

    cout << "\n--- Performance (for " << RUNS << " runs) ---\n";
    cout << "Booth's Algorithm (Smart): " << duration_booth.count() << " ms\n";
    cout << "Shift-and-Add (Dumb):    " << duration_simple.count() << " ms\n";
    cout << "Standard ('*') (Hardware): " << duration_check.count() << " ms\n";

    return 0;
}