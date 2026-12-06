struct frac { // d > 0, gcd(n, d) = 1
    ll n, d;
    frac(ll a = 0, ll b = 1) {
        ll g = gcd(a, b) * (b < 0 ? -1 : 1);
        n = a / g, d = b / g;
    }
    frac operator-() const { return {-n, d}; }
#define OP(o, a, b)                                  \
    frac operator o(frac f) const { return {a, b}; } \
    frac &operator o##=(frac f) {                    \
        return *this = *this o f;                    \
    }
    OP(+, n * f.d + f.n * d, d * f.d)
    OP(-, n * f.d - f.n * d, d * f.d)
    OP(*, n * f.n, d * f.d)
    OP(/, n * f.d, d * f.n)
    bool operator<(frac f) const {
        return n * f.d < f.n * d;
    }
    bool operator==(frac f) const {
        return n == f.n && d == f.d;
    }
    friend ostream &operator<<(ostream &o, frac f) {
        if (f.d == 1) return o << f.n;
        return o << f.n << '/' << f.d;
    }
};
