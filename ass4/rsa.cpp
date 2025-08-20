
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<int> primes_upto(int n) {
    vector<bool> sieve(n + 1, true);
    if (n >= 0) sieve[0] = false;
    if (n >= 1) sieve[1] = false;
    for (int p = 2; p * p <= n; ++p)
        if (sieve[p])
            for (int m = p * p; m <= n; m += p)
                sieve[m] = false;
    vector<int> res;
    for (int i = 2; i <= n; ++i)
        if (sieve[i]) res.push_back(i);
    return res;
}

ll egcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = egcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

ll modinv(ll a, ll m) {
    ll x, y;
    ll g = egcd(a, m, x, y);
    if (g != 1) return -1;
    x %= m;
    if (x < 0) x += m;
    return x;
}

ll modpow(ll a, ll e, ll mod) {
    ll res = 1 % mod;
    ll base = ((a % mod) + mod) % mod;
    while (e) {
        if (e & 1) res = (ll)((__int128)res * base % mod);
        base = (ll)((__int128)base * base % mod);
        e >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> primes = primes_upto(100);
    vector<tuple<int, int, int, int, int, int>> table;

    for (size_t i = 0; i < primes.size(); ++i) {
        for (size_t j = i + 1; j < primes.size(); ++j) {
            int p = primes[i];
            int q = primes[j];
            int n = p * q;
            int phi = (p - 1) * (q - 1);
            for (int e = 2; e <= 50; ++e) {
                if (std::gcd(e, phi) != 1) continue;
                ll d = modinv(e, phi);
                if (d == -1) continue;
                if (d > 1 && d <= 50) {
                    table.emplace_back(p, q, n, phi, e, (int)d);
                }
            }
        }
    }

    ofstream fout("rsa_table_pq_1_100_e_d_1_50.csv");
    fout << "p,q,n,phi(n),e,d\n";
    for (auto &t : table) {
        int p, q, n, phi, e, d;
        tie(p, q, n, phi, e, d) = t;
        fout << p << "," << q << "," << n << "," << phi << "," << e << "," << d << "\n";
    }
    fout.close();

    cout << "Saved CSV: rsa_table_pq_1_100_e_d_1_50.csv\n";
    cout << "Total valid rows: " << table.size() << "\n\n";
    if (table.empty()) {
        cout << "No valid (e,d) pairs found in given ranges.\n";
        return 0;
    }

    int p_demo, q_demo, n_demo, phi_demo, e_demo, d_demo;
    tie(p_demo, q_demo, n_demo, phi_demo, e_demo, d_demo) = table[0];

    int m;
    if (n_demo > 42) m = 42;
    else m = max(2, n_demo / 2);

    ll c = modpow(m, e_demo, n_demo);
    ll m_recovered = modpow(c, d_demo, n_demo);

    cout << "Demo using first valid entry:\n";
    cout << "p=" << p_demo << " q=" << q_demo << " n=" << n_demo << " phi=" << phi_demo << "\n";
    cout << "e=" << e_demo << " d=" << d_demo << "\n";
    cout << "plaintext m=" << m << "\n";
    cout << "ciphertext c=" << c << "\n";
    cout << "decrypted m'=" << m_recovered << "\n\n";

    vector<int> d2_candidates;
    vector<int> e2_candidates;

    for (int d_try = 2; d_try <= 50; ++d_try) {
        if (d_try == d_demo) continue;
        if ((1LL * e_demo * d_try) % phi_demo == 1) d2_candidates.push_back(d_try);
    }
    for (int e_try = 2; e_try <= 50; ++e_try) {
        if (e_try == e_demo) continue;
        if (std::gcd(e_try, phi_demo) == 1 && (1LL * e_try * d_demo) % phi_demo == 1)
            e2_candidates.push_back(e_try);
    }

    cout << "Variant checks for same (p,q): phi=" << phi_demo << "\n";

    cout << "Alternate d in [2,50] for e=" << e_demo << ": ";
    if (d2_candidates.empty()) cout << "(none)\n";
    else {
        for (int x : d2_candidates) cout << x << " ";
        cout << "\n";
    }

    cout << "Alternate e in [2,50] for d=" << d_demo << ": ";
    if (e2_candidates.empty()) cout << "(none)\n";
    else {
        for (int x : e2_candidates) cout << x << " ";
        cout << "\n";
    }

    cout << "\nTest encrypt/decrypt with variants:\n";
    ll c_base = modpow(m, e_demo, n_demo);
    ll m_base = modpow(c_base, d_demo, n_demo);
    cout << "(e1,d1)=(" << e_demo << "," << d_demo << "): c=" << c_base << ", m'=" << m_base << "\n";

    if (!d2_candidates.empty()) {
        int d2 = d2_candidates[0];
        ll m1 = modpow(c_base, d2, n_demo);
        cout << "(e1,d2)=(" << e_demo << "," << d2 << "): m'=" << m1 << "\n";
    } else {
        cout << "(e1,d2): no d2 in range\n";
    }

    if (!e2_candidates.empty()) {
        int e2 = e2_candidates[0];
        ll c2 = modpow(m, e2, n_demo);
        ll m2 = modpow(c2, d_demo, n_demo);
        cout << "(e2,d1)=(" << e2 << "," << d_demo << "): c=" << c2 << ", m'=" << m2 << "\n";
    } else {
        cout << "(e2,d1): no e2 in range\n";
    }

    cout << "\nObservations summary:\n";
    cout << "1) Valid e must be coprime with phi(n).\n";
    cout << "2) The modular inverse d is unique modulo phi(n); multiple representatives can appear in the small [1,50] window.\n";
    cout << "3) Small n values (used here) can produce trivial mappings; real RSA needs large primes for security.\n";
    cout << "4) The CSV contains all (p,q,e,d) combos found; you can inspect it for further analysis.\n";
    return 0;
}
