// Z[i] Euclidean, N(a+bi) = a^2+b^2 multiplicative, units 1,i,-1,-i
// primes: 1+i; p = 3 (mod 4); a+bi, a-bi where a^2+b^2 = p = 1 (mod 4)
// n = a^2+b^2 iff every p = 3 (mod 4) has even exponent
// #{(a,b) in Z^2} = 4(d1 - d3), dk = #divisors of n that are k (mod 4)
typedef __int128 L;
struct GI {
    L a, b;
    GI operator-(GI o) const { return {a - o.a, b - o.b}; }
    GI operator*(GI o) const { return {a * o.a - b * o.b, a * o.b + b * o.a}; }
    GI cj() const { return {a, -b}; }
    L nm() const { return a * a + b * b; }
    GI operator/(GI o) const { // nearest, N(x % y) <= N(y) / 2
        GI x = *this * o.cj();
        L n = o.nm();
        auto rd = [&](L v) { L q = v / n, r = v % n; if (r < 0) q--, r += n; return q + (2 * r >= n); };
        return {rd(x.a), rd(x.b)};
    }
    GI operator%(GI o) const { return *this - *this / o * o; }
};
GI gcd(GI x, GI y) { return y.nm() ? gcd(y, x % y) : x; }
GI split(ll p) { // p = 1 (mod 4) prime -> N(ret) = p
    for (ll c = 2;; c++) {
        L t = 1, x = c;
        for (ll e = (p - 1) / 4; e; e >>= 1, x = x * x % p)
            if (e & 1) t = t * x % p;
        if (t * t % p == p - 1) return gcd(GI{p, 0}, GI{t, 1});
    }
}
// pf = {{p,e},...} of n -> all (a,b), a,b>=0, a^2+b^2=n
vector<pair<ll, ll>> TwoSquare(const vector<pair<ll, int>> &pf) {
    vector<GI> cur{{1, 0}};
    for (auto [p, e] : pf) {
        if (p % 4 == 3 && e % 2) return {};
        GI w = p == 2 ? GI{1, 1} : p % 4 == 1 ? split(p) : GI{p, 0};
        vector<GI> nx, pw(e + 1, {1, 0}), pc = pw;
        for (int t = 1; t <= e; t++) pw[t] = pw[t - 1] * w, pc[t] = pc[t - 1] * w.cj();
        for (GI c : cur)
            if (p % 4 == 1) for (int t = 0; t <= e; t++) nx.pb(c * pw[t] * pc[e - t]);
            else nx.pb(c * pw[p == 2 ? e : e / 2]);
        cur.swap(nx);
    }
    set<pair<ll, ll>> r;
    for (GI z : cur) {
        while (z.a <= 0 || z.b < 0) z = z * GI{0, 1};
        r.insert({z.a, z.b});
        if (!z.b) r.insert({0, z.a});
    }
    return {iter(r)};
}
