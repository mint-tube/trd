#include "template.hpp"

struct dot {
  int x, y;

  constexpr dot() {};
  constexpr dot(int x, int y) : x(x), y(y) {}

  constexpr dot operator+(const dot &other) const { return dot(x + other.x, y + other.y); }
  constexpr dot operator-(const dot &other) const { return dot(x - other.x, y - other.y); }

  constexpr int operator^(const dot &other) const { return x * other.y - y * other.x; }
  constexpr int len() const { return x * x + y * y; }
};

dot start;
bool unclockwise(const dot &a, const dot &b) {
  int rv = ((a - start) ^ (b - start));
  if (rv) return rv > 0;
  else    return (a - start).len() < (b - start).len();
};

int main() {
  ios::sync_with_stdio(false); cin.tie(nullptr);

  int n;
  cin >> n;

  vector<dot> a(n);
  rep(i, n) {
    int x, y;
    cin >> x >> y;
    a[i] = {x, y};
  }

  start = a[0];
  rep1(i, n - 1) {
    if (a[i].y < start.y or (a[i].y == start.y and a[i].x < start.x)) start = a[i];
  }

  vector<dot> pts;
  for (auto p : a) {
    if (!(p.x == start.x && p.y == start.y)) {
      pts.push_back(p);
    }
  }

  sort(all(pts), unclockwise);

  if (pts.empty()) {
    cout << 1 << ln;
    cout << a[0].x << ' ' << a[0].y << ln;
    return 0;
  }

  vector<dot> hull({start, pts[0]});
  rep1(i, pts.size() - 1) {
    dot next = pts[i];

    while (hull.size() != 1 and ((next - hull[hull.size() - 2]) ^ (hull.back() - hull[hull.size() - 2])) >= 0) {
      hull.pop_back();
    }
    hull.push_back(next);
  }

  // hull - ответ
}