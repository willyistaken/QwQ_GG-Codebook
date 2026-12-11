struct VertexBCC { // self loop: BCCofE = -1
	int n, dft, nbcc;
	vector<int> low, dfn, bln, is_ap, st, BCCofE;
	vector<pii> E;
	vector<vector<pii>> G;
	vector<vector<int>> bcc, nG;
	void dfs(int u, int f) {
		int child = 0;
		low[u] = dfn[u] = ++dft;
		for (auto [v, id] : G[u])
			if (!dfn[v]) {
				st.pb(id), ++child;
				dfs(v, id), tmin(low[u], low[v]);
				if (dfn[u] <= low[v]) {
					is_ap[u] = 1, bcc.pb();
					int e;
					do {
						e = st.back(), st.pop_back(), BCCofE[e] = nbcc;
						for (int x : {E[e].first, E[e].second})
							if (bln[x] != nbcc) bln[x] = nbcc, bcc.back().pb(x);
					} while (e != id);
					++nbcc;
				}
			} else if (id != f && dfn[v] < dfn[u])
				st.pb(id), tmin(low[u], dfn[v]);
		if (f == -1) {
			if (child < 2) is_ap[u] = 0;
			if (!child) bcc.pb(vector<int>{u}), bln[u] = nbcc++;
		}
	}
	VertexBCC(int _n) : n(_n), low(n), G(n) {}
	void add_edge(int u, int v) {
		G[u].pb(v, size(E)), G[v].pb(u, size(E)), E.pb(u, v);
	}
	void slv() {
		is_ap.assign(n, 0), dfn = is_ap, bln.assign(n, -1), dft = nbcc = 0;
		st.clear(), BCCofE.assign(size(E), -1);
		for (int i = 0; i < n; ++i)
			if (!dfn[i]) dfs(i, -1);
	}
	void block_cut_tree() {
		int t = nbcc;
		for (int i = 0; i < n; ++i)
			if (is_ap[i]) bln[i] = t++;
		nG.clear(), nG.resize(t);
		for (int i = 0; i < nbcc; ++i)
			for (int j : bcc[i])
				if (is_ap[j]) nG[i].pb(bln[j]), nG[bln[j]].pb(i);
	} // up to 2 * n - 2 nodes!! bln[i] for id
};
