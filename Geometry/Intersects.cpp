inline bool within(P a, P b, P c) {
    return (b - a) * (c - a) < eps;
}
inline bool intersects(P a, P b, P c, P d) {
    int abc = ori(a, b, c);
    int abd = ori(a, b, d);
    int cda = ori(c, d, a);
    int cdb = ori(c, d, b);
    if (!abc && !abd)
        return within(a, c, d) || within(b, c, d) ||
               within(c, a, b) || within(d, a, b);
    return abc * abd <= 0 && cda * cdb <= 0;
}
inline P intersection(P a, P b, P c, P d) {
    auto abc = (b - a) ^ (c - a);
    auto abd = (b - a) ^ (d - a);
    return (d * abc - c * abd) / (abc - abd);
}