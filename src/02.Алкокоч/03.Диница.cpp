#include "template.hpp"

struct rib {
  int u, v, cap, cur;
};

int n;
vector<rib> ribs;
vector<vector<int>> gr;

int delta_floor = 1e9;
int cycle = 1;
vector<int> used;
int dfs(int i, int flow) {
  if (i == n) return flow;
  used[i] = cycle;

  for (int idx : gr[i]) {
    if (used[ribs[idx].v] == cycle) continue;

    int delta = ribs[idx].cap - ribs[idx].cur;
    if (delta < delta_floor) continue;

    if (int rv = dfs(ribs[idx].v, min(flow, delta))) {
      ribs[idx].cur += rv;
      ribs[idx ^ 1].cur -= rv;
      return rv;
    }
  }
  return 0;
}

int main() {
  ios::sync_with_stdio(false); cin.tie(nullptr);

  int k;
  cin >> n >> k;

  ribs.reserve(k);
  gr.resize(n + 1);

  while (k--) {
    int u, v, c;
    cin >> u >> v >> c;

    ribs.emplace_back(u, v, c, 0);
    ribs.emplace_back(v, u, 0, 0);
    gr[u].push_back(ribs.size() - 2);
    gr[v].push_back(ribs.size() - 1);

    ribs.emplace_back(v, u, c, 0);
    ribs.emplace_back(u, v, 0, 0);
    gr[v].push_back(ribs.size() - 2);
    gr[u].push_back(ribs.size() - 1);
  }

  int ans = 0;
  used.resize(n + 1);
  while (1) {
    int rv = dfs(1, 2e9);
    if (rv == 0) {
      if (delta_floor > 1) delta_floor /= 2;
      else                 break;
    }

    ans += rv;
    cycle++;
  }
  cout << ans << ln;
}