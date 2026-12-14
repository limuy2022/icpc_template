#include <bits/stdc++.h>
using namespace std;
constexpr int Z_CAP = 200005;
int z[Z_CAP];
void z_function(string_view s) {
    int n = s.size();
    memset(z, 0, sizeof(int) * n);
    z[0] = n;
    for (int i = 1, l = 0, r = -1; i < n; ++i) {
        if (i <= r) {
            z[i] = min(r - i + 1, z[i - l]); // 复用范围不超过 r
        }
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
