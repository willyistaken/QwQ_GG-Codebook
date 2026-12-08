P BASE(0, 0), BASEV(1, 0);
inline bool updown(P a) {
    int tmp = ori(BASE, BASE + BASEV, a);
    if (!tmp)
        return BASEV * (a - BASE) > 0;
    return tmp > 0;
}
bool cmp(P a, P b) {
    bool ba = updown(a), bb = updown(b);
    if (ba ^ bb)
        return ba;
    return ori(BASE, a, b) > 0;
}
