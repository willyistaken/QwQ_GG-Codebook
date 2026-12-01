// needs Poly; O(n lg^2 n) multipoint eval / interpolation
using P = Poly<mi>;
P mul(P a, P b) { int n = size(a) + size(b) - 1; return (a * b).isz(n); }
P md(P a, P b) { // a mod b, b monic, exact size
    int n = size(a), m = size(b), k = n - m + 1;
    if (k <= 0) return a;
    P ra(a.rbegin(), a.rend()), rb(b.rbegin(), b.rend());
    P q = mul(ra.isz(k), rb.isz(k).inv()).isz(k);
    reverse(iter(q)), q = mul(b, q);
    for (int i = 0; i < m - 1; i++) a[i] -= q[i];
    return a.isz(m - 1);
}
struct PolyEval {
    int n;
    vector<mi> x;
    vector<P> t;
    PolyEval(const vector<mi> &_x) : n(size(_x)), x(_x), t(4 * n) { bld(1, 0, n); }
    void bld(int v, int l, int r) {
        if (r - l == 1) return t[v] = P{-x[l], 1}, void();
        int m = (l + r) / 2;
        bld(v * 2, l, m), bld(v * 2 + 1, m, r);
        t[v] = mul(t[v * 2], t[v * 2 + 1]);
    }
    void ev(int v, int l, int r, P f, vector<mi> &o) {
        f = md(f, t[v]);
        if (r - l <= 64) {
            for (int i = l; i < r; i++)
                for (int j = size(f) - 1; j >= 0; j--) o[i] = o[i] * x[i] + f[j];
            return;
        }
        int m = (l + r) / 2;
        ev(v * 2, l, m, f, o), ev(v * 2 + 1, m, r, f, o);
    }
    vector<mi> eval(const P &f) { vector<mi> o(n); ev(1, 0, n, f, o); return o; }
    P cb(int v, int l, int r, vector<mi> &w) {
        if (r - l == 1) return P{w[l]};
        int m = (l + r) / 2;
        P a = mul(cb(v * 2, l, m, w), t[v * 2 + 1]), b = mul(cb(v * 2 + 1, m, r, w), t[v * 2]);
        for (int i = 0; i < size(b); i++) a[i] += b[i];
        return a;
    }
    P interp(const vector<mi> &y) { // x distinct, deg < n
        vector<mi> w = eval(t[1].dx());
        for (int i = 0; i < n; i++) w[i] = y[i] / w[i];
        return cb(1, 0, n, w);
    }
};
