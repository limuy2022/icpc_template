#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
bool wythoff_losing(u64 a, u64 b) { // 适用全 u64 范围
    if (a > b) swap(a, b);
    u64 k = b - a;
    // b = floor(k*phi)+k >= k*phi^2，超出 u64 上界必为胜局。
    if (k > 7046023251071522917ULL) return false;
    u128 low = 0, high = (u128)3 * k + 1, target = (u128)5 * k * k;
    // 整数二分求 floor(k*sqrt(5))，避免大数乘黄金比例时舍入出错。
    while (low + 1 < high) {
        u128 mid = low + (high - low) / 2;
        if (mid <= target / mid)
            low = mid;
        else
            high = mid;
    }
    return a == (k + low) / 2;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
