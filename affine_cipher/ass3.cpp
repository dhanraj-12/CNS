#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <numeric>
#include <iomanip>
using namespace std;
bool isOneToOne(int a, int b)
{
    set<int> seen;
    for (int p = 0; p < 26; ++p)
    {
        int c = (a * p + b) % 26;
        if (seen.count(c))
        {
            return false;
        }

        seen.insert(c);
    }
    return true;
}
int main()
{
    vector<pair<int, int>> validPairs;
    for (int a = 1; a <= 50; ++a)
    {
        if (gcd(a, 26) != 1)
            continue;
        for (int b = 1; b <= 50; ++b)
        {
            if (isOneToOne(a, b))
            {
                validPairs.emplace_back(a, b);
            }
        }
    }
    ofstream fout("affine_output.txt");
    fout << "Affine Caesar Cipher - Valid (a, b) Pairs\n";
    fout << "Encryption Function: C = (a*p + b) mod 26\n";
    fout << "Requirement: E(k,p) ≠ E(k,q) for p ≠ q (One-to-One Mapping)\n\n";
    fout << "Total valid pairs found: " << validPairs.size() << "\n\n";
    fout << left << setw(8) << "a" << setw(8) << "b" << "\n";
    fout << "-------------------\n";
    for (auto &[a, b] : validPairs)
    {
        fout << left << setw(8) << a << setw(8) << b << "\n";
    }
    fout << "\n\nSample Mapping Output (first 5 pairs):\n";
    int count = 0;

    for (auto &[a, b] : validPairs)
    {
        if (count++ == 5)
            break;
        fout << "\na = " << a << ", b = " << b << "\n";
        fout << "E(p) = ";
        for (int p = 0; p < 26; ++p)
        {
            int c = (a * p + b) % 26;
            fout << c << (p != 25 ? ", " : "");
        }
        fout << "\n";
    }
    fout << "\n\nExample of collision (non-injective):\n";
    int a_bad = 2, b_bad = 3;
    fout << "a = 2, b = 3\n";
    fout << "E(0) = " << (a_bad * 0 + b_bad) % 26 << "\n";
    fout << "E(13) = " << (a_bad * 13 + b_bad) % 26 << "\n";
    fout << "Collision: " << ((a_bad * 0 + b_bad) % 26 == (a_bad * 13 + b_bad) % 26 ? "Yes" : "No") << "\n";
    fout.close();
    cout << "Output written to 'affine_output.txt'\n";
    return 0;
}