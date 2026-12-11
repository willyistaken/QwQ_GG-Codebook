struct LiChaoMin {
    struct line {
        ll m, k, id;
        ll at(ll x) { return m * x + k; }
    };
    struct node {
        node *l, *r;
        line f;
    };
    node *root;
    int sz;
    ll bid;
    void insert(node *&x, int l, int r, line &ln) {
        if (!x) {
            x = new node{0, 0, ln};
            return;
        }
        ll trl = x->f.at(l), trr = x->f.at(r);
        ll vl = ln.at(l), vr = ln.at(r);
        if (trl <= vl && trr <= vr)
            return;
        if (trl > vl && trr > vr) {
            x->f = ln;
            return;
        }
        if (trl > vl)
            swap(x->f, ln);
        int mid = (l + r) >> 1;
        if (x->f.at(mid) < ln.at(mid))
            insert(x->r, mid + 1, r, ln);
        else
            swap(x->f, ln), insert(x->l, l, mid, ln);
    }
    void insert_seg(node *&x, int l, int r, int ql, int qr, line ln) {
        if (qr < l || r < ql)
            return;
        if (ql <= l && r <= qr)
            return insert(x, l, r, ln);
        if (!x)
            x = new node{0, 0, {0, LLONG_MAX, -1}};
        int mid = (l + r) >> 1;
        insert_seg(x->l, l, mid, ql, qr, ln), insert_seg(x->r, mid + 1, r, ql, qr, ln);
    }
    ll query(node *x, int l, int r, ll idx) {
        if (!x)
            return LLONG_MAX;
        ll res = x->f.at(idx);
        if (l < r) {
            int mid = (l + r) >> 1;
            ll sub = mid >= idx ? query(x->l, l, mid, idx) : query(x->r, mid + 1, r, idx);
            if (sub < res)
                return sub;
        }
        bid = x->f.id;
        return res;
    }
    LiChaoMin(int _sz) : root(NULL), sz(_sz + 1) {}
    void add_line(ll m, ll k, ll id = 0) {
        line ln{m, k, id};
        insert(root, -sz, sz, ln);
    } // -sz <= query_x <= sz
    void add_seg(int ql, int qr, ll m, ll k, ll id = 0) { // O(lg^2)
        line ln{m, k, id};
        insert_seg(root, -sz, sz, ql, qr, ln);
    }
    ll query(ll idx) { return query(root, -sz, sz, idx); }
};
