#include <bits/stdc++.h>
using namespace std;
#include "../02-common/forward-star.cpp"
#include "scc.cpp"
#include "two-sat.cpp"

int main() { // PDF: body
    // 每个变量拆成真假两个点，初始化的点数要翻倍。
    SCC::init(4);
    add_or(1, true, 2, true); // x1 or x2
    imply(1, true, 2, false); // x1 => not x2
    force(1, true);
    bool ok = solve_2sat(2); // true, sat_value[1..2] = {1,0}
}
