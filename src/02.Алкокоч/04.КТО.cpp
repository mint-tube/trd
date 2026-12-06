#include "template.hpp"

int egcd(int a, int b, int &x, int &y) {
  if (b == 0) { x = 1; y = 0; return a; }
  int x1, y1;
  int g = egcd(b, a % b, x1, y1);
  x = y1;
  y = x1 - (a / b) * y1;
  return g;
}

int modinv(int a, int m) {
  int x, y;
  int g = egcd(((a % m) + m) % m, m, x, y);
  return ((x % m) + m) % m;
}

pii crt(const vector<pii> &eq) {
  int x = 0, M = 1;
  for (auto [a, m] : eq) {
    a = ((a % m) + m) % m;
    int g = std::gcd(M, m);
    int diff = ((a - x) % m + m) % m;

    int m1 = M / g, m2 = m / g;
    int k = (__int128(diff / g) * modinv(m1 % m2, m2)) % m2;

    __int128 newx = (__int128)x + (__int128)M * k;
    __int128 newM = (__int128)M * m2;
    x = (int)(((newx % newM) + newM) % newM);
    M = (int)newM;
  }
  return {x, M};
}

int main() {
  cout << "(" << crt({{2,3},{3,5},{2,7}}).first << ", " << crt({{2,3},{3,5},{2,7}}).second << ")\n"; // (23, 105)
}