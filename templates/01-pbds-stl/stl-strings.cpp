#include <bits/stdc++.h>
using namespace std;

int main() { // PDF: body
    string s = "ab_cd_ab";
    auto i = s.find("ab", 1); // 从下标 1 找，失败返回 string::npos
    auto r = s.rfind("ab"); // 最后一次出现位置: 6
    auto f = s.find_first_of("cd_"); // 首个属于字符集的位置: 2
    auto nf = s.find_first_not_of("a"); // 首个不属于字符集的位置: 1
    s.insert(2, "XY"), s.erase(2, 2); // 指定位置插入 / 删除长度 2
    if (i != string::npos) s.replace(i, 2, "xy");
    long long v = stoll("101101", nullptr, 2); // 按 2 进制解析: 45
    // 按空白分词
    istringstream in("  one   two\tthree ");
    vector<string> words;
    for (string w; in >> w;) words.push_back(w);
    // 按单字符分隔符拆分（保留末尾空字段）
    string line = "a,,c,", part;
    stringstream ss(line);
    vector<string> parts;
    while (getline(ss, part, ',')) parts.push_back(part);
    // 行尾分隔符后的空字段要手动补上。
    if (!line.empty() && line.back() == ',') parts.push_back("");
    string_view sv(line); // 零拷贝切片，原串修改/销毁后失效
    if (r != 6 || f != 2 || nf != 1 || v != 45 || sv.substr(0, 1) != "a") return 1;
}
