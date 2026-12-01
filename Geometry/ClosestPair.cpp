// O(n lg n), n >= 2; returns {dist^2, i, j}
tuple<ll, int, int> ClosestPair(const vector<pair<ll, ll>> &p) {
    int n = size(p);
    vector<int> o(n);
    iota(iter(o), 0), sort(iter(o), [&](int a, int b) { return p[a] < p[b]; });
    set<pair<ll, int>> s; // (y, id)
    tuple<ll, int, int> r{LLONG_MAX, -1, -1};
    for (int i = 0, l = 0; i < n && get<0>(r); i++) { // stop at dup
        auto [x, y] = p[o[i]];
        ll h = sqrtl(get<0>(r)) + 1;
        for (; x - p[o[l]].first > h; l++) s.erase({p[o[l]].second, o[l]});
        for (auto it = s.lower_bound({y - h, -1}); it != s.end() && it->first <= y + h; it++) {
            ll dx = x - p[it->second].first, dy = y - it->first;
            r = min(r, {dx * dx + dy * dy, it->second, o[i]});
        }
        s.insert({y, o[i]});
    }
    return r;
}
