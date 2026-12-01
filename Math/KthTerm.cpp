// needs Poly; a_i = sum_{j=1}^{d} c[j-1] a_{i-j}, given a_0..a_{d-1} -> a_k, O(d lg d lg k)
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
