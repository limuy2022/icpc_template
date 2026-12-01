#include <cassert>
#include "templates/01-pbds-stl/ordered-tree.cpp"
#include "templates/01-pbds-stl/mutable-heap.cpp"
#include "templates/01-pbds-stl/hash-table-headers.cpp"
#include "templates/01-pbds-stl/pair-tuple-hash.cpp"

int main() {
    mt19937 rng(101);
    OrderedSet<int> tree;
    set<int> ref;
    Heap heap;
    map<int, Heap::point_iterator> handles;
    set<Item> order;
    pb::gp_hash_table<int, int> hash_table;
    map<int, int> counts;
    for (int trial = 0; trial < 1000; ++trial) {
        int key = int(rng() % 100) - 50;
        if (rng() % 2) {
            assert(tree.insert(key).second == ref.insert(key).second);
            ++counts[key];
            ++hash_table[key];
        } else {
            assert(tree.erase(key) == ref.erase(key));
            assert(hash_table.erase(key) == bool(counts.erase(key)));
        }
        assert(tree.order_of_key(key) ==
               size_t(distance(ref.begin(), ref.lower_bound(key))));
        assert(tree.size() == ref.size() && hash_table.size() == counts.size());
        size_t i = 0;
        for (int value : ref) assert(*tree.find_by_order(i++) == value);
        for (auto [value, frequency] : counts)
            assert(hash_table.find(value)->second == frequency);
        OrderedSet<int> greater_keys;
        tree.split(key, greater_keys);
        for (int value : tree) assert(value <= key);
        for (int value : greater_keys) assert(value > key);
        tree.join(greater_keys);
        assert(greater_keys.empty() &&
               equal(tree.begin(), tree.end(), ref.begin(), ref.end()));

        int id = rng() % 20;
        if (handles.count(id)) {
            order.erase(*handles[id]);
            if (rng() % 2) {
                heap.modify(handles[id], {key, id});
                order.emplace(key, id);
            } else {
                heap.erase(handles[id]);
                handles.erase(id);
            }
        } else {
            handles[id] = heap.push({key, id});
            order.emplace(key, id);
        }
        assert(heap.size() == order.size());
        if (!order.empty()) assert(heap.top() == *order.begin());
    }
    Heap moved;
    heap.split([](const Item& item) { return item.first >= 0; }, moved);
    for (auto item : heap) assert(item.first < 0);
    for (auto item : moved) assert(item.first >= 0);
    heap.join(moved);
    for (auto item : order) {
        assert(heap.top() == item);
        heap.pop();
    }
    assert(heap.empty());

    unordered_map<tuple<int, string, int>, int, TupleHash> tuples;
    unordered_map<pair<int, int>, int, TupleHash> pairs;
    for (int i = -100; i <= 100; ++i) {
        tuples[{i, "tuple", i + 1}] = i;
        pairs[{i, i + 1}] = i;
    }
    for (int i = -100; i <= 100; ++i) {
        assert(tuples.at({i, "tuple", i + 1}) == i);
        assert(pairs.at({i, i + 1}) == i);
    }
}
