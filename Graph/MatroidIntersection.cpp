// Max common indep set of 2 matroids on {0..n-1}.
// A matroid is a struct with (S = current set):
//   void build(const vector<char> &in);
//     S = {i : in[i]}, S is independent
//   bool add(int y);   // y notin S: S + y indep?
//   bool exch(int x, int y);
//     x in S, y notin S: S - x + y indep?
// Returns in[] of a max common independent set.
// O(r) rounds (|S| += 1), each build + O(n^2) query
template <class M1, class M2>
vector<char> MatroidIsect(int n, M1 &m1, M2 &m2) {
    vector<char> in(n, 0);
    while (true) {
        m1.build(in), m2.build(in);
        // x->y if S-x+y in M1, y->x if S-x+y in M2
        vector<int> pre(n, -2), q;
        for (int y = 0; y < n; y++)
            if (!in[y] && m1.add(y))
                pre[y] = -1, q.pb(y);
        int t = -1;
        for (int h = 0; h < size(q) && t < 0; h++) {
            int u = q[h];
            if (!in[u] && m2.add(u))
                t = u;
            else
                for (int v = 0; v < n; v++)
                    if (pre[v] == -2 &&
                        in[u] != in[v] &&
                        (in[u] ? m1.exch(u, v)
                               : m2.exch(v, u)))
                        pre[v] = u, q.pb(v);
        }
        if (t < 0) return in;
        for (int v = t; v != -1; v = pre[v])
            in[v] ^= 1;
    }
}
// Max weight (w may be < 0): returns best set of any
// size; bestk[k] = max weight using exactly k elems.
// Shortest (cost, #edges) path, vertex cost w(x) for
// x in S, -w(y) for y notin S. O(r n^3) Bellman-Ford.
template <class M1, class M2>
vector<char> WMatroidIsect(int n, const vector<ll> &w,
                           M1 &m1, M2 &m2,
                           vector<ll> *bestk = 0) {
    typedef pair<ll, int> P;
    vector<char> in(n, 0), ans = in;
    ll cur = 0, best = 0;
    if (bestk) *bestk = {0};
    while (true) {
        m1.build(in), m2.build(in);
        vector<vector<int>> g(n);
        for (int x = 0; x < n; x++)
            for (int y = 0; y < n && in[x]; y++)
                if (!in[y]) {
                    if (m1.exch(x, y)) g[x].pb(y);
                    if (m2.exch(x, y)) g[y].pb(x);
                }
        vector<P> d(n, {LLONG_MAX, 0});
        vector<int> pre(n, -1);
        for (int y = 0; y < n; y++)
            if (!in[y] && m1.add(y))
                d[y] = {-w[y], 0};
        for (bool upd = 1; upd;) {
            upd = 0;
            for (int u = 0; u < n; u++)
                if (d[u].first != LLONG_MAX)
                    for (int v : g[u]) {
                        ll c = in[v] ? w[v] : -w[v];
                        P nd{d[u].first + c,
                             d[u].second + 1};
                        if (nd < d[v])
                            d[v] = nd, pre[v] = u,
                            upd = 1;
                    }
        }
        int t = -1;
        for (int y = 0; y < n; y++)
            if (!in[y] && d[y].first != LLONG_MAX &&
                m2.add(y) && (t < 0 || d[y] < d[t]))
                t = y;
        if (t < 0) return ans;
        cur -= d[t].first;
        for (int v = t; v != -1; v = pre[v])
            in[v] ^= 1;
        if (bestk) bestk->pb(cur);
        if (cur > best) best = cur, ans = in;
    }
}
// at most cap[c] chosen of colour c; O(1) query
struct ColorMat {
    vector<int> col, cap, cnt;
    ColorMat(vector<int> col, vector<int> cap)
        : col(col), cap(cap) {}
    void build(const vector<char> &in) {
        cnt.assign(size(cap), 0);
        for (int i = 0; i < size(col); i++)
            if (in[i]) cnt[col[i]]++;
    }
    bool add(int y) {
        return cnt[col[y]] < cap[col[y]];
    }
    bool exch(int x, int y) {
        return col[x] == col[y] || add(y);
    }
};
// chosen edges form a forest; O(1) query
struct GraphMat {
    int V;
    vector<pair<int, int>> e;
    vector<vector<pair<int, int>>> g;
    vector<int> comp, tin, tout;
    vector<int> low; // low[i]: lower end of edge i
    GraphMat(int V, vector<pair<int, int>> e)
        : V(V), e(e) {}
    void build(const vector<char> &in) {
        g.assign(V, {}), comp.assign(V, -1);
        tin.assign(V, 0), tout = tin;
        low.assign(size(e), 0);
        for (int i = 0; i < size(e); i++) {
            auto [u, v] = e[i];
            if (in[i]) g[u].pb(v, i), g[v].pb(u, i);
        }
        int T = 0;
        auto dfs = [&](auto &self, int u,
                       int c) -> void {
            comp[u] = c, tin[u] = T++;
            for (auto [v, i] : g[u])
                if (comp[v] < 0)
                    low[i] = v, self(self, v, c);
            tout[u] = T;
        };
        for (int u = 0; u < V; u++)
            if (comp[u] < 0) dfs(dfs, u, u);
    }
    bool sub(int c, int u) {
        return tin[c] <= tin[u] && tin[u] < tout[c];
    }
    bool add(int y) {
        return comp[e[y].first] != comp[e[y].second];
    }
    // ok iff x is on the tree path between y's ends
    bool exch(int x, int y) {
        auto [u, v] = e[y];
        return comp[u] != comp[v] ||
               sub(low[x], u) != sub(low[x], v);
    }
};
// chosen numbers linearly independent over GF(2)
struct XorMat {
    typedef array<ll, 63> Basis;
    vector<ll> a;
    vector<int> pos;
    vector<Basis> bs; // bs[pos[x]]: basis of S - x
    Basis all;        // basis of S
    XorMat(vector<ll> a) : a(a), pos(size(a)) {}
    static ll red(const Basis &b, ll v) {
        for (int k = 62; k >= 0; k--)
            if (v >> k & 1 && b[k]) v ^= b[k];
        return v;
    }
    static void ins(Basis &b, ll v) {
        if ((v = red(b, v)))
            b[63 - __builtin_clzll(v)] = v;
    }
    void build(const vector<char> &in) {
        vector<int> s;
        for (int i = 0; i < size(a); i++)
            if (in[i]) pos[i] = size(s), s.pb(i);
        bs.assign(size(s), Basis{}), all = {};
        for (int j = 0; j < size(s); j++) {
            ins(all, a[s[j]]);
            for (int k = 0; k < size(s); k++)
                if (k != j) ins(bs[j], a[s[k]]);
        }
    }
    bool add(int y) { return red(all, a[y]); }
    bool exch(int x, int y) {
        return red(bs[pos[x]], a[y]);
    }
};
