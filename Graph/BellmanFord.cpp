struct BellmanFord { // d[v] == inf: unreachable, -inf: via neg cycle
    struct E {
        int u, v;
        ll w;
        int s() { return u < v ? u : -u; }
    };
    int n;
    ll inf = LLONG_MAX;
    vector<ll> d;
    vector<int> p;
    vector<E> e;
    BellmanFord(int _n) : n(_n) {}
    void add_edge(int u, int v, ll w) { e.pb(E{u, v, w}); }
    void go(int s) {
        d.assign(n, inf), p.assign(n, -1);
        d[s] = 0;
        sort(iter(e), [](E a, E b) { return a.s() < b.s(); });
        int lim = n / 2 + 2;
        for (int i = 0, ch = 1; i < lim && ch; ++i) {
            ch = 0;
            for (auto [u, v, w] : e)
                if (abs(d[u]) != inf && d[v] > d[u] + w)
                    ch = 1, p[v] = u, d[v] = i < lim - 1 ? d[u] + w : -inf;
        }
        for (int ch = 1; ch;) {
            ch = 0;
            for (auto [u, v, w] : e)
                if (d[u] == -inf && d[v] != -inf)
                    ch = 1, d[v] = -inf;
        }
    }
};
