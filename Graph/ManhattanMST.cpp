void slv(vector<pii> &ar, vector<pii> &e){
	int n=size(ar);
	vector<int> od(n);
	iota(iter(od), 0);
	sort(iter(od), [&](int a, int b){return ar[a].first+ar[a].second<ar[b].first+ar[b].second;});
	set<pii> st;
	for (int i:od){
		for (auto it=st.lower_bound(pii(-ar[i].first, INT_MIN));it!=st.end();it=st.erase(it)){
			int j=it->second;
			if (ar[j].first-ar[j].second<ar[i].first-ar[i].second)break;
			e.pb(pii(i, j));
		}
		st.insert(pii(-ar[i].first, i));
	}
}

void mmst(vector<pii> ar, vector<pii> &e){
	for (int t=0;t<2;t++){
		slv(ar, e);
		for (pii &i:ar)swap(i.first, i.second);
		slv(ar, e);
		for (pii &i:ar)i.first=-i.first;
	}
}
