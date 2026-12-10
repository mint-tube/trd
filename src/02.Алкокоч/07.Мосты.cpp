vi to;
vector<vi> g;

vector<char> seen;
vi depth;
vi up;
vi bridges;
void dfs(int u, int unc) {
  seen[u] = 1;
  lg("u=", u, ", unc=", unc);
  up[u] = depth[u] = depth[unc] + 1;

  for (int idx : g[u]) {
    int v = to[idx];
    if (v == unc) continue; // не кратные рёбра
    if (seen[v]) {
      lg(u, "-", v, " is a blue rib");
      up[u] = min(up[u], depth[v]);
    } else {
      lg(u, "-", v, " is a red rib");
      dfs(v, u);
      up[u] = min(up[u], up[v]);
      if (depth[u] < up[v]) {
        lg(u, "-", v, " is a bridge");
        bridges.push_back((idx - 1) / 2);
      }
    }
  }
}