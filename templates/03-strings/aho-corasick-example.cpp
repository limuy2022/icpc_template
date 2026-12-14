#include <bits/stdc++.h>
using namespace std;
#include "aho-corasick.cpp"

int main() { // PDF: body
    AC::init();
    int a = AC::insert("a"), aa = AC::insert("aa");
    int same = AC::insert("a");
    // 所有模式串先插完，建好自动机后缺边已经被补全。
    AC::build();
    AC::calc("aaa"); // AC::occ[a] = 3, AC::occ[aa] = 2
    // AC::occ[same] == AC::occ[a]; repeated patterns share an endpoint
}
