constexpr int PEAK = 1 << 17;
int parent[PEAK], depth[PEAK], sz[PEAK], heavy[PEAK], head[PEAK], pos[PEAK];
vi g[PEAK];
int timer = 0;

int dfs_hld(int u, int unc) {
  parent[u] = unc, sz[u] = 1;
  depth[u] = depth[unc] + 1;
  int max_sz = 0;
  for (int v : g[u]) if (v != unc) {
    sz[u] += dfs_hld(v, u);
    if (sz[v] > max_sz) {
      max_sz = sz[v];
      heavy[u] = v;
    }
  }
  return sz[u];
}

void dfs_pos(int u, int heavy_path) {
  head[u] = heavy_path;
  pos[u] = timer++;
  if (heavy[u]) dfs_pos(heavy[u], heavy_path);
  for (int v : g[u]) {
    if (v != parent[u] && v != heavy[u]) {
      dfs_pos(v, v);
    }
  }
}

struct sumtree {
  int tree[2 * PEAK]{};

  void upd(int idx, int val) {
    idx += PEAK;
    tree[idx] = val;
    for (idx /= 2; idx > 0; idx /= 2) tree[idx] = tree[2 * idx] + tree[2 * idx + 1];
  }

  int get(int node, int il, int ir, int ql, int qr) {
    if (ql >= ir or qr <= il) return 0;
    if (ql <= il and ir <= qr) return tree[node];
    int im = (il + ir) / 2;
    return get(2 * node, il, im, ql, qr) + get(2 * node + 1, im, ir, ql, qr);
  }

  int get_path(int u, int v) {
    int rv = 0;
    while (head[u] != head[v]) {
      if (depth[head[u]] < depth[head[v]]) swap(u, v);
      rv += get(1, 0, PEAK, pos[head[u]], pos[u] + 1);
      u = parent[head[u]];
    }
    if (depth[u] > depth[v]) {
      swap(u, v);
    }
    rv += get(1, 0, PEAK, pos[u], pos[v] + 1);
    return rv;
  }
};

int main() {
  int n;
  cin >> n;
  rep(i, n - 1) {
    int u, v;
    cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }

  dfs_hld(1, 0);
  dfs_pos(1, 1);

  sumtree s;
  int q;
  cin >> q;
  while (q--) {
    int t;
    cin >> t;
    if (t == 0) {
      int i, x;
      cin >> i >> x;
      s.upd(pos[i], x);
    } else if (t == 1) {
      int u, v;
      cin >> u >> v;
      cout << s.get_path(u, v) << ln;
    }
  }
}