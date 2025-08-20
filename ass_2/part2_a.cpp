#include <bits/stdc++.h>
using namespace std;

// Euclid's Algorithm with iteration counter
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

// Generate random number with given digits
int random_with_digits(int digits) {
    int lower = pow(10, digits - 1);
    int upper = pow(10, digits) - 1;
    return lower + rand() % (upper - lower + 1);
}

int main() {
    srand(time(0));
    ofstream fout("case_a_same_digits.csv");
    fout << "Digits,AvgIterations\n";

    int trials = 100;

    // Case (a): Both numbers have same number of digits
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
        fout << digits << "," << avgIter << "\n";
    }

    fout.close();
    cout << "Results written to case_a_same_digits.csv\n";
    return 0;
}
