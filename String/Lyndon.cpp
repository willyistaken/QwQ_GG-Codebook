// Duval: s = w1 w2 .. wk, wi Lyndon, w1 >= w2 >= ..; returns cuts 0..n
// min rotation of s: Lyndon(s+s), start = largest cut < n
vector<int> Lyndon(const string &s) {
    int n = size(s);
    vector<int> r{0};
    for (int i = 0; i < n;) {
        int j = i + 1, k = i;
        for (; j < n && s[j] >= s[k]; j++) k = s[j] == s[k] ? k + 1 : i;
        while (i <= k) r.pb(i += j - k);
    }
    return r;
}
