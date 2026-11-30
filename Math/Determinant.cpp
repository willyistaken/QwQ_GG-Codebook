mi Determinant(vector<vector<mi>> &a) {
	assert(size(a) == size(a[0]));
	GaussElim(a, size(a));
	mi d = 1;
	for (int i = 0; i < size(a); ++i)
		d *= a[i][i];
	return d;
}

