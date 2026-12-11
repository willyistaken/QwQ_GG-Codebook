// fdiv = max q <= %*$\frac{a}{b}$*), cdiv = min q >= %*$\frac{a}{b}$*)
ll fdiv(ll a, ll b) { return a / b - ((a ^ b) < 0 && a % b); }
ll cdiv(ll a, ll b) { return a / b + ((a ^ b) > 0 && a % b); }
