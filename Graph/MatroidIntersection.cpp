// Max weight common indep set of 2 matroids on [0,n)
// A matroid is a struct with (S = current set):
//   void build(const vector<char> &in);
//     S = {i : in[i]}, S is independent
//   bool add(int y);   // y notin S: S + y indep?
//   bool exch(int x, int y);
//     x in S, y notin S: S - x + y indep?
// No w: max size. bestk[k] = max weight of size k.
// O(r) rounds of build + O(n^2) queries + SPFA.
template <class M1, class M2>
vector<char> MatroidIsect(int n, M1 &m1, M2 &m2,
                          vector<ll> w = {},
                          vector<ll> *bestk = 0) {
    typedef pair<ll, int> P;
    vector<char> in(n), ans = in;
    ll cur = 0, best = 0;
    w.resize(n);
    if (bestk) *bestk = {0};
    while (true) {
        m1.build(in), m2.build(in);
        vector<vector<int>> g(n); // x->y M1, y->x M2
        for (int x = 0; x < n; x++)
            for (int y = 0; y < n && in[x]; y++)
                if (!in[y]) {
                    if (m1.exch(x, y)) g[x].pb(y);
                    if (m2.exch(x, y)) g[y].pb(x);
                }
        // min (cost, #edges); +w(x) in S, -w(y) not
        vector<P> d(n, {LLONG_MAX, 0});
        vector<int> pre(n, -1), q;
        for (int y = 0; y < n; y++)
            if (!in[y] && m1.add(y))
                d[y] = {-w[y], 0}, q.pb(y);
        for (int h = 0; h < size(q); h++) {
            int u = q[h];
            for (int v : g[u]) {
                ll c = in[v] ? w[v] : -w[v];
                P nd{d[u].first + c, d[u].second + 1};
                if (nd < d[v])
                    d[v] = nd, pre[v] = u, q.pb(v);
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
        if (cur >= best) best = cur, ans = in;
    }
}
struct ColorMat { // <= cap[c] chosen of colour c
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
struct GraphMat { // chosen edges form a forest
    int V, T;
    vector<pair<int, int>> e;
    vector<vector<pair<int, int>>> g;
    vector<int> comp, tin, tout, low; // low: lower end
    GraphMat(int V, vector<pair<int, int>> e)
        : V(V), e(e) {}
    void dfs(int u, int c) {
        comp[u] = c, tin[u] = T++;
        for (auto [v, i] : g[u])
            if (comp[v] < 0) low[i] = v, dfs(v, c);
        tout[u] = T;
    }
    void build(const vector<char> &in) {
        g.assign(V, {}), comp.assign(V, -1), T = 0;
        tin = tout = comp, low.assign(size(e), 0);
        for (int i = 0; i < size(e); i++) {
            auto [u, v] = e[i];
            if (in[i]) g[u].pb(v, i), g[v].pb(u, i);
        }
        for (int u = 0; u < V; u++)
            if (comp[u] < 0) dfs(u, u);
    }
    bool sub(int c, int u) {
        return tin[c] <= tin[u] && tin[u] < tout[c];
    }
    bool add(int y) {
        return comp[e[y].first] != comp[e[y].second];
    }
    bool exch(int x, int y) { // x on path of y's ends
        auto [u, v] = e[y];
        return comp[u] != comp[v] ||
               sub(low[x], u) != sub(low[x], v);
    }
};
