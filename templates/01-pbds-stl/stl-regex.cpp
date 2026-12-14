#include <bits/stdc++.h>
using namespace std;

int main() { // PDF: body
    // 1. 整串匹配 regex_match（原始字符串 R"(...)" 免双重转义）
    regex date_re(R"((\d{4})-(\d{2})-(\d{2}))");
    smatch m;
    string d = "2026-12-04";
    // match 要求整串符合，找子串用下面的 search。
    if (regex_match(d, m, date_re)) {
        string y = m[1], mon = m[2], day = m[3]; // m[0] 为整串
        if (y != "2026" || mon != "12" || day != "04") return 1;
    }
    // 2. 子串查找 regex_search
    string text = "score=-42, bonus=+15, id=7";
    regex num_re(R"([+-]?\d+)");
    if (regex_search(text, m, num_re) && m.str() != "-42") return 1;
    // 3. 遍历提取全部匹配项（模拟题抽数字/token 很方便）
    vector<int> nums;
    for (sregex_iterator it(text.begin(), text.end(), num_re), ed; it != ed; ++it)
        nums.push_back(stoi(it->str())); // {-42, 15, 7}
    // 4. 正则替换 regex_replace（$1 引用第 1 捕获组）
    string s = regex_replace("a   b\tc", regex(R"(\s+)"), " "); // "a b c"
    if (nums.size() != 3 || s != "a b c") return 1;
}
