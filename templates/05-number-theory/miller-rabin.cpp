#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "modular-arithmetic.cpp"
#endif // PDF: endhide
using ull = unsigned long long;
ull bases[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};

ull fastpow(ull a, ull e, ull m) {
    ull r = 1 % m;
    for (; e; e >>= 1, a = (u128)a * a % m)
        if (e & 1) r = (u128)r * a % m;
    return r;
}
bool is_prime(ull n) {
    if (n < 2) {
        return false;
    }
    if (n == 2 || n == 3) {
        return true;
    }
    ull d = n - 1;
    int s = 0;
    while (d % 2 == 0) {
        d >>= 1;
        s++;
    }
    for (auto i : bases) {
        if (i % n == 0) {
            continue;
        }
        ull x = fastpow(i, d, n);
        if (x == 1 || x == n - 1) {
            continue;
        }
        bool com = true;
        for (int r = 1; r < s; ++r) {
            x = (u128)x * x % n;
            if (x == n - 1) {
                com = false;
                break;
            }
        }
        if (com) {
            return false;
        }
    }
    return true;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
