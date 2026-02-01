#include <iostream>
#include <chrono>
#include <cstdlib>
#include <cstring>

using namespace std;
using namespace chrono;

int main() {
    const int size = 256 * 1024;  // 256 KB array to fit in L1/L2 cache
    int* arr = new int[size];
    
    // Initialize array
    for (int i = 0; i < size; i++) {
        arr[i] = i;
    }
    
    // Test 1: Sequential Access (cache-friendly)
    cout << "==== Cache Performance Experiment ====" << endl << endl;
    
    auto start = high_resolution_clock::now();
    long long sum_sequential = 0;
    for (int i = 0; i < size; i++) {
        sum_sequential += arr[i];
    }
    auto end = high_resolution_clock::now();
    auto sequential_time = duration_cast<nanoseconds>(end - start).count();
    
    cout << "Sequential Access (Cache-Friendly):" << endl;
    cout << "  Time: " << sequential_time / 1e6 << " ms" << endl;
    cout << "  Sum: " << sum_sequential << endl << endl;
    
    // Test 2: Random Access (cache-unfriendly)
    // Create random indices
    int* indices = new int[size];
    for (int i = 0; i < size; i++) {
        indices[i] = i;
    }
    
    // Shuffle indices
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        swap(indices[i], indices[j]);
    }
    
    start = high_resolution_clock::now();
    long long sum_random = 0;
    for (int i = 0; i < size; i++) {
        sum_random += arr[indices[i]];
    }
    end = high_resolution_clock::now();
    auto random_time = duration_cast<nanoseconds>(end - start).count();
    
    cout << "Random Access (Cache-Unfriendly):" << endl;
    cout << "  Time: " << random_time / 1e6 << " ms" << endl;
    cout << "  Sum: " << sum_random << endl << endl;
    
    // Calculate performance difference
    double slowdown = (double)random_time / sequential_time;
    cout << "Performance Analysis:" << endl;
    cout << "  Slowdown Factor: " << slowdown << "x" << endl;
    cout << "  Time Difference: " << (random_time - sequential_time) / 1e6 << " ms" << endl;
    cout << endl;
    
    if (slowdown > 2.0) {
        cout << "Result: Random access is significantly slower due to CACHE MISSES" << endl;
        cout << "This shows how important cache locality is for performance!" << endl;
    }
    
    delete[] arr;
    delete[] indices;
    
    return 0;
}
