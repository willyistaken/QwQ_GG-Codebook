typedef double T; // ll if no division (hull, in hull, polar, Minkowski)
struct P {
#define eps 1e-9
    T x, y;
    P() { x = y = 0; }
    P(T x, T y) : x(x), y(y) {}
    friend bool operator<(P a, P b) { return a.x == b.x ? a.y < b.y : a.x < b.x; }
    friend bool operator==(P a, P b) { return a.x == b.x && a.y == b.y; }
    P operator+(P b) { return P(x + b.x, y + b.y); }
    P operator-(P b) { return P(x - b.x, y - b.y); }
    P operator*(T b) { return P(x * b, y * b); }
    P operator/(T b) { return P(x / b, y / b); }
    T operator*(P b) { return x * b.x + y * b.y; }
    T operator^(P b) { return x * b.y - y * b.x; }
    double lth() { return sqrt(x * x + y * y); }
    friend istream &operator>>(istream &is, P &a) { return is >> a.x >> a.y; }
    friend ostream &operator<<(ostream &os, P a) { return os << a.x << ' ' << a.y; }
};
inline int ori(P a, P b, P c) {
    auto k = (b - a) ^ (c - a);
    return (k >= eps) - (k <= -eps);
}
