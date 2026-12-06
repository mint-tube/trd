#include "template.hpp"

vector<vi> kids;
vector<int> seen;
vi match;
int t;

bool dfs(int v) {
  if (seen[v] == t) return false;
  seen[v] = t;

  for (int kid : kids[v]) {
    if (match[kid] == -1 or dfs(match[kid])) {
      match[kid] = v;
      return true;
    }
  }
  return false;
}

int main() {
  ios::sync_with_stdio(false); cin.tie(nullptr);

  int n, m;
  cin >> n >> m;
  seen.resize(n + 1);
  kids.resize(n + 1);
  match.resize(m + 1, -1);
  rep1(u, n) {
    while (true) {
      int v;
      cin >> v;
      if (v == 0) break;

      kids[u].push_back(v);
    }
  }

  int rv = 0;
  t = 1;
  rep1(i, n) {
    if (dfs(i)) {
      rv++;
      t++;
    }
  }

  cout << rv << ln;
  rep1(v, m) {
    if (match[v] != -1) cout << match[v] << ' ' << v << ln;
  }
}