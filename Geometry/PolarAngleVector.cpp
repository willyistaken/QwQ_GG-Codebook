P BS(0, 0), BSV(1, 0);
inline bool updn(P a) {
    int t = ori(BS, BS + BSV, a);
    return t ? t > 0 : BSV * (a - BS) > 0;
}
bool cmp(P a, P b) {
    bool ba = updn(a), bb = updn(b);
    return ba ^ bb ? ba : ori(BS, a, b) > 0;
}
