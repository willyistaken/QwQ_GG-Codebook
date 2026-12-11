#include <bits/extc++.h> // all GCC ext, superset of bits/stdc++.h
using namespace __gnu_pbds;
template <class T>
using rtree = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
// rtree<int> t; t.insert(3), t.insert(7);
//   t.order_of_key(7) == 1 (# of < x), *t.find_by_order(0) == 3 (i-th, end() if i >= size)
//   rest is a normal set: erase lower_bound upper_bound size for(auto)
// map: tree<K, V, less<K>, rb_tree_tag, tree_order_statistics_node_update>, [] and ->first/second
// multiset: less_equal<T>, but then find/erase(val) silently fail,
//   use t.erase(t.find_by_order(t.order_of_key(val)))
template <class T>
using pheap = __gnu_pbds::priority_queue<T, less<T>, pairing_heap_tag>;
// pheap<int> h; auto it = h.push(1); h.modify(it, 7); h.join(h2) leaves h2 empty
// bs._Find_first(), bs._Find_next(i): next set bit, size() if none
