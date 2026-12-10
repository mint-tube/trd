struct minsparse {
  vector<vi> t;

  minsparse(const vi &a) {
    int pw = __lg(a.size()) + 1;
    t.resize(a.size(), vi(pw));
    rep(i, a.size()) t[i][0] = a[i];
    rep1(j, pw - 1) rep(i, a.size() - (1 << j) + 1) {
      t[i][j] = min(t[i][j - 1], t[i + (1 << (j - 1))][j - 1]);
    }
  }

  int get(int l, int r) {
    int pw = __lg(r - l + 1);
    return min(t[l - 1][pw], t[r - (1 << pw) + 1][pw]);
  }
};