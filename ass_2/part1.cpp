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

int main() {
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
    return 0;
}
