// ans_i = sum_{j | k = i, j & k = 0} a_j * b_k, size 2^n, O(2^n n^2)
template <typename T>
vector<T> SCONV(vector<T> a, vector<T> b) {
    int n = __lg(size(a));
    vector ha(n + 1, vector<T>(1 << n)), hb = ha, c = ha;
    for (int i = 0; i < 1 << n; i++) {
        int p = __builtin_popcount(i);
        ha[p][i] = a[i], hb[p][i] = b[i];
    }
    for (int i = 0; i <= n; i++)
        for (int d = 0; d < n; d++)
            FWT(ha[i], n, d, 2, 0), FWT(hb[i], n, d, 2, 0);
    for (int i = 0; i <= n; i++)
        for (int j = 0; i + j <= n; j++)
            for (int k = 0; k < 1 << n; k++)
                c[i + j][k] += ha[i][k] * hb[j][k];
    for (int i = 0; i <= n; i++)
        for (int d = 0; d < n; d++)
            FWT(c[i], n, d, 2, 1);
    for (int i = 0; i < 1 << n; i++)
        a[i] = c[__builtin_popcount(i)][i];
    return a;
}
