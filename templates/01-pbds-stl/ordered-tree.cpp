#include <bits/stdc++.h>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
namespace pb = __gnu_pbds;
// 节点维护子树大小，按排名查找时可跳过整棵左子树。
template <class K>
using OrderedSet = pb::tree<K, pb::null_type, less<K>, pb::rb_tree_tag,
                            pb::tree_order_statistics_node_update>;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
