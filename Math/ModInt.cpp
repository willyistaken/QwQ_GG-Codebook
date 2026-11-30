const int M = 998244353; // change
struct mi {
    int v;
    mi(ll x = 0) : v((x % M + M) % M) {}
    mi &operator+=(mi o) { if ((v += o.v) >= M) v -= M; return *this; }
    mi &operator-=(mi o) { if ((v -= o.v) < 0) v += M; return *this; }
    mi &operator*=(mi o) { v = (ll)v * o.v % M; return *this; }
    mi pow(ll n) const {
        mi r = 1, a = *this;
        for (; n; n >>= 1, a *= a)
            if (n & 1) r *= a;
        return r;
    }
    mi &operator/=(mi o) { return *this *= o.pow(M - 2); } // M prime
    friend mi operator+(mi a, mi b) { return a += b; }
    friend mi operator-(mi a, mi b) { return a -= b; }
    friend mi operator*(mi a, mi b) { return a *= b; }
    friend mi operator/(mi a, mi b) { return a /= b; }
    mi operator-() const { return mi() - *this; }
    explicit operator bool() const { return v; }
    friend ostream &operator<<(ostream &os, mi m) { return os << m.v; }
    friend istream &operator>>(istream &is, mi &m) { ll x; is >> x, m = x; return is; }
};
