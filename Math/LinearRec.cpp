// BM: shortest c with s[i] = sum_{j=1}^{L} c[j-1] s[i-j], O(n^2), need 2L terms
template <typename T>
vector<T> BerlekampMassey(const vector<T> &s) {
    vector<T> d(size(s) + 1), me, he;
    for (int f = 0, i = 1; i <= size(s); ++i) {
        for (int j = 0; j < size(me); ++j)
            d[i] += s[i - j - 2] * me[j];
        if (!(d[i] -= s[i - 1])) continue;
        if (me.empty()) {
            me.resize(f = i);
            continue;
        }
        vector<T> o(i - f - 1);
        T k = -d[i] / d[f];
        o.pb(-k);
        for (T x : he) o.pb(x * k);
        o.resize(max(size(o), size(me)));
        for (int j = 0; j < size(me); ++j) o[j] += me[j];
        if (i - f + size(he) >= size(me)) he = me, f = i;
        me = o;
    }
    return me;
}
// needs Poly; a_k from a_0..a_{d-1}, c as above, O(d lg d lg k) (Bostan-Mori)
mi KthTerm(const vector<mi> &a, const vector<mi> &c, ll k) {
    int d = size(c);
    if (!d) return 0;
    Poly<mi> Q(d + 1), p(a.begin(), a.begin() + d);
    Q[0] = 1;
    for (int i = 0; i < d; i++) Q[i + 1] = -c[i];
    p = (p * Q).isz(d);
    for (; k; k >>= 1) {
        Poly<mi> q = Q;
        for (int i = 1; i <= d; i += 2) q[i] = -q[i];
        Poly<mi> u = p * q, v = Q * q;
        for (int i = 0; i < d; i++) p[i] = u[2 * i + (k & 1)];
        for (int i = 0; i <= d; i++) Q[i] = v[2 * i];
    }
    return p[0];
}
