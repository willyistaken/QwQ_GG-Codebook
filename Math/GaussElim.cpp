int GaussElim(vector<vector<mi>> &a, int lim) { // pivot only in col < lim
	int h = size(a), w = size(a[0]), r = 0;
	assert(lim <= w);
	auto elim = [&](int t, int c, int lo, int hi) {
		vector<int> nz;
		for (int j = c; j < w; ++j)
			if (a[t][j]) nz.pb(j);
		mi inva = mi(1) / a[t][c];
		for (int i = lo; i < hi; ++i) {
			if (!a[i][c]) continue;
			mi coeff = -a[i][c] * inva;
			for (int j : nz)
				a[i][j] += coeff * a[t][j];
		}
	};
	for (int c = 0; c < lim; ++c) {
		int id = r;
		while (id < h && !a[id][c]) ++id;
		if (id == h) continue;
		if (id > r) {
			swap(a[r], a[id]);
			for (int j = c; j < w; ++j)
				a[id][j] = -a[id][j];
		}
		elim(r, c, r + 1, h);
		++r;
	}
	for (int t = h - 1; t >= 0; --t)
		for (int c = 0; c < lim; ++c)
			if (a[t][c]) {
				elim(t, c, 0, t);
				break;
			}
	return r; // rank
}
