#include <bits/stdc++.h>
using namespace std;

long long modExp(long long a, long long b, long long n) {
    long long result = 1;
    a = a % n; 
    while (b > 0) {
        if (b & 1) { 
            result = (result * a) % n;
        }
        a = (a * a) % n; 
        b >>= 1;         
    }
    return result;
}

int main() {
    long long a, b, n;
    cout << "Enter a, b, n (>=1): ";
    cin >> a >> b >> n;

    cout << a << "^" << b << " mod " << n << " = " << modExp(a, b, n) << endl;
    return 0;
}
