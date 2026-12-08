struct P {
#define eps 1e-9
    double x, y;
    P() { x = y = 0; }
    P(double x, double y) : x(x), y(y) {}
    friend bool operator<(P a, P b) { return a.x == b.x ? a.y < b.y : a.x < b.x; }
    friend bool operator==(P a, P b) { return a.x == b.x && a.y == b.y; }
    P operator+(P b) { return P(x + b.x, y + b.y); }
    P operator-(P b) { return P(x - b.x, y - b.y); }
    P operator*(double b) { return P(x * b, y * b); }
    P operator/(double b) { return P(x / b, y / b); }
    double operator*(P b) { return x * b.x + y * b.y; }
    double operator^(P b) { return x * b.y - y * b.x; }
    double lth() { return sqrt(x * x + y * y); }
    friend istream &operator>>(istream &is, P &a) { return is >> a.x >> a.y; }
    friend ostream &operator<<(ostream &os, P a) { return os << a.x << ' ' << a.y; }
};
inline int ori(P a, P b, P c) {
    double k = (b - a) ^ (c - a);
    if (fabs(k) < eps)
        return 0;
    return k > 0 ? 1 : -1;
}
