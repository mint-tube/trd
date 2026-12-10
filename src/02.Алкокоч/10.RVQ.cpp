struct sumtree {
  int N;
  vi tree;
  vi lazy;

  sumtree(const vi &src) : N(bit_ceil((unsigned)src.size())),
    tree(2 * N), lazy(2 * N) {
    for (int i = 0; i < (int)src.size(); ++i) {
      tree[i + N] = src[i];
    }
    for (int i = N - 1; i > 0; --i) {
      tree[i] = tree[2 * i] + tree[2 * i + 1];
    }
  }

  void push(int i, int il, int ir) {
    if (i < N and lazy[i]) {
      tree[2 * i] += lazy[i] * (ir - il) / 2;
      tree[2 * i + 1] += lazy[i] * (ir - il) / 2;

      lazy[2 * i] += lazy[i];
      lazy[2 * i + 1] += lazy[i];
    }
    lazy[i] = 0;
  }

  int upd(int i, int il, int ir, int ql, int qr, int x) {
    if (ql <= il and ir <= qr) {
      lazy[i] += x;
      tree[i] += (int)x * (ir - il);
      return tree[i];
    }
    if (ql >= ir or il >= qr) {
      return tree[i];
    }

    push(i, il, ir);
    int im = (il + ir) / 2;
    return tree[i] = upd(2 * i, il, im, ql, qr, x) + upd(2 * i + 1, im, ir, ql, qr, x);
  }

  int get(int i, int il, int ir, int ql, int qr) {

    if (ql <= il and ir <= qr) {
      return tree[i];
    }
    if (ql >= ir or il >= qr) {
      return 0;
    }

    push(i, il, ir);
    int im = (il + ir) / 2;
    return get(2 * i, il, im, ql, qr) + get(2 * i + 1, im, ir, ql, qr);
  }
};

int main() {
  int n;
  cin >> n;
  vi src(n);
  cin >> src;
  sumtree d(src);

  int q;
  cin >> q;
  while (q--) {
    int t;
    cin >> t;
    if (t == 1) {
      int l, r, x;
      cin >> l >> r >> x;
      d.upd(1, 0, d.N, l - 1, r, x);
    } else {
      int l, r;
      cin >> l >> r;
      cout << d.get(1, 0, d.N, l - 1, r) << ln;
    }
  }
}