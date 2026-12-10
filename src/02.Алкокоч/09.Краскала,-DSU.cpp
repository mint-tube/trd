vi unc;
vi w;

int root(int u) {
  if (unc[u] == u) return u;
  return unc[u] = root(unc[u]);
}

bool merge(int u, int v) {
  u = root(u), v = root(v);
  if (u == v) return false;

  if (w[u] < w[v]) swap(u, v);

  unc[v] = u;
  w[u] += w[v];
  return true;
}

int main() {
  int n;
  cin >> n;

  unc.resize(n + 1);
  w.resize(n + 1, 1);
  rep1(i, n) unc[i] = i;

  int m;
  cin >> m;
  vector<tuple<int, int, int>> g(m);
  rep(i, m) {
    int u, v, cost;
    cin >> u >> v >> cost;
    g[i] = {cost, v, u};
  }
  sort(all(g));

  ll rv = 0;
  rep(i, m) {
    auto [cost, v, u] = g[i];
    if (merge(u, v)) rv += cost;
  }
  cout << rv << ln;
}

