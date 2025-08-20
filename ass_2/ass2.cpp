#include <bits/stdc++.h>
using namespace std;

int gcd_euclid(int a, int b, int &iterations) {
    iterations = 0;
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
        iterations++;
    }
    return a;
}

int random_with_digits(int digits) {
    int lower = pow(10, digits - 1);
    int upper = pow(10, digits) - 1;
    return lower + rand() % (upper - lower + 1);
}

int main() {
    srand(time(0));
    ofstream fout("gcd_results.csv");
    fout << "Digits_A,Digits_B,AvgIterations\n";

    // --- Part i: Property check ---
    cout << "Checking GCD(a,b) == GCD(b,a):\n";
    vector<pair<int, int>> testCases = {
        {30, 20}, {100, 25}, {17, 51}, {123456, 987654}
    };
    for (auto [a, b] : testCases) {
        int it1, it2;
        int g1 = gcd_euclid(a, b, it1);
        int g2 = gcd_euclid(b, a, it2);
        cout << "GCD(" << a << "," << b << ")=" << g1
             << ", GCD(" << b << "," << a << ")=" << g2
             << " -> " << (g1 == g2 ? "Equal" : "Not Equal") << "\n";
    }

    // --- Part ii (a): Same number of digits for a and b ---
    int trials = 100;
    for (int digits = 1; digits <= 6; digits++) {
        long long totalIter = 0;
        for (int t = 0; t < trials; t++) {
            int a = random_with_digits(digits);
            int b = random_with_digits(digits);
            int iterations;
            gcd_euclid(a, b, iterations);
            totalIter += iterations;
        }
        double avgIter = (double)totalIter / trials;
        fout << digits << "," << digits << "," << avgIter << "\n";
    }

    // --- Part ii (b): Fix A’s digits, vary B’s digits ---
    int fixedDigits = 4;
    for (int digits = fixedDigits; digits <= 8; digits++) {
        long long totalIter = 0;
        for (int t = 0; t < trials; t++) {
            int a = random_with_digits(fixedDigits);
            int b = random_with_digits(digits);
            int iterations;
            gcd_euclid(a, b, iterations);
            totalIter += iterations;
        }
        double avgIter = (double)totalIter / trials;
        fout << fixedDigits << "," << digits << "," << avgIter << "\n";
    }

    fout.close();
    cout << "\nResults written to gcd_results.csv\n";
    return 0;
}
