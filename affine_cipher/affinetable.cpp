#include <iostream>
#include <fstream>
using namespace std;

int main() {
    ofstream fout("affine_table.csv");
    if (!fout.is_open()) {
        cerr << "Error opening file!" << endl;
        return 1;
    }

    // Write CSV header
    fout << "a,b,p,C\n";

    // Generate table
    for (int a = 1; a <= 50; ++a) {
        for (int b = 1; b <= 50; ++b) {
            for (int p = 0; p <= 100; ++p) {
                int C = (a * p + b) % 26;
                fout << a << "," << b << "," << p << "," << C << "\n";
            }
        }
    }

    fout.close();
    cout << "CSV file 'affine_table.csv' generated successfully!" << endl;
    return 0;
}
