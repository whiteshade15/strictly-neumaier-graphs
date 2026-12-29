/* local_search.cpp -- decides the system (R1)-(R3) of PROOF.md by exhaustive search. No solver, no symmetry used.
 *
 * Usage: ./local_search m t [enum]
 *   m : number of indices (3, 4 or 5; the proof uses 5)
 *   t : 1 = also require (T), i.e. the two vertices of P_01 are adjacent;  0 = do not
 *   enum : count all solutions instead of stopping at the first one
 *
 * The variable attached to a vertex is its whole adjacency row inside the substructure (a mask of n = m(m-1) bits).
 * (R1), (R2), (T) involve one row: the domain of a vertex is found by trying all 2^n masks.
 * (R3) and symmetry of adjacency involve two rows: they are tabulated from the definition.
 * Search: branch on one undecided adjacency, restore arc consistency at every node. */
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
typedef uint64_t U; typedef uint32_t Mask;
int m, n, I_[20], J_[20], W[20];
vector<Mask> rows[20];
vector<U> sup[20][20];                 // sup[b][a][q*W[a]..]: rows of a compatible with row q of b
unsigned long long nodes = 0, solutions = 0; bool countAll = false, stopNow = false;
typedef vector<vector<U>> Dom;

bool has(int x, int k) { return I_[x] == k || J_[x] == k; }
int shared(int x, int y) { int c = 0; for (int k = 0; k < m; k++) c += has(x, k) && has(y, k); return c; }

bool rowOk(int x, Mask r, bool T) {    // do o(x,.) and far(x) in {0,1} exist with (R1), (R2)?
  if (r >> x & 1) return false;
  if (T && x <= 1 && !(r >> (x ^ 1) & 1)) return false;             // (T): vertices 0 and 1 form P_01
  int inside = 0, outside = 0;
  for (int y = 0; y < n; y++) if ((r >> y & 1) && shared(x, y) == 0) inside++;
  for (int k = 0; k < m; k++) if (!has(x, k)) {
    int c = 0; for (int y = 0; y < n; y++) if ((r >> y & 1) && has(y, k)) c++;
    int o = 2 - c; if (o < 0 || o > 1) return false; outside += o;  // (R2)
  }
  int far = (int)(r >> (x ^ 1) & 1) - inside - outside;             // (R1)
  return far == 0 || far == 1;
}
bool pairOk(int x, Mask r, int y, Mask q) {
  bool e = r >> y & 1; if (e != (bool)(q >> x & 1)) return false;   // symmetry
  return e || __builtin_popcount(r & q) + shared(x, y) <= 2;        // (R3)
}
int size(const vector<U>& d) { int c = 0; for (U w : d) c += __builtin_popcountll(w); return c; }

bool arcConsistent(Dom& D, U changed) {
  while (changed) {
    int a = __builtin_ctzll(changed); changed &= changed - 1;
    for (int b = 0; b < n; b++) if (b != a) {
      bool ch = false, empty = true;
      for (int i = 0; i < W[b]; i++) {
        U keep = D[b][i];
        for (U w = D[b][i]; w; w &= w - 1) {
          int t = __builtin_ctzll(w); const U* s = &sup[b][a][(size_t)(i * 64 + t) * W[a]];
          bool ok = false; for (int j = 0; j < W[a] && !ok; j++) ok = s[j] & D[a][j];
          if (!ok) { keep &= ~(1ull << t); ch = true; }
        }
        D[b][i] = keep; if (keep) empty = false;
      }
      if (empty) return false;
      if (ch) changed |= 1ull << b;
    }
  }
  return true;
}
void search(Dom& D) {
  nodes++;
  int x = -1, best = 1 << 30;
  for (int a = 0; a < n; a++) { int c = size(D[a]); if (c > 1 && c < best) { best = c; x = a; } }
  if (x < 0) { solutions++; if (!countAll) stopNow = true; return; } // all rows fixed and pairwise compatible
  int y = -1, bal = -1;                                              // most balanced undecided adjacency of x
  for (int b = 0; b < n; b++) {
    int c1 = 0;
    for (int i = 0; i < W[x]; i++) for (U w = D[x][i]; w; w &= w - 1) c1 += rows[x][i * 64 + __builtin_ctzll(w)] >> b & 1;
    int q = c1 < best - c1 ? c1 : best - c1; if (q > bal) { bal = q; y = b; }
  }
  for (int v = 1; v >= 0 && !stopNow; v--) {
    Dom E = D;
    for (int i = 0; i < W[x]; i++) for (U w = D[x][i]; w; w &= w - 1) {
      int t = __builtin_ctzll(w); if ((int)(rows[x][i * 64 + t] >> y & 1) != v) E[x][i] &= ~(1ull << t);
    }
    if (arcConsistent(E, 1ull << x)) search(E);
  }
}
int main(int argc, char** argv) {
  if (argc < 3) { puts("usage: local_search m t [enum]"); return 2; }
  m = atoi(argv[1]); bool T = atoi(argv[2]); countAll = argc > 3;
  if (m < 3 || m > 5) { puts("m must be 3, 4 or 5"); return 2; }
  for (int i = 0; i < m; i++) for (int j = i + 1; j < m; j++) for (int t = 0; t < 2; t++) { I_[n] = i; J_[n] = j; n++; }
  Dom D(n); bool empty = false;
  for (int a = 0; a < n; a++) {
    for (Mask r = 0; r < (1u << n); r++) if (rowOk(a, r, T)) rows[a].push_back(r);
    W[a] = (rows[a].size() + 63) / 64; D[a].assign(W[a], 0); empty |= rows[a].empty();
    for (size_t i = 0; i < rows[a].size(); i++) D[a][i / 64] |= 1ull << (i % 64);
  }
  for (int b = 0; b < n; b++) for (int a = 0; a < n; a++) if (a != b) {
    sup[b][a].assign(rows[b].size() * W[a], 0);
    for (size_t q = 0; q < rows[b].size(); q++) for (size_t r = 0; r < rows[a].size(); r++)
      if (pairOk(a, rows[a][r], b, rows[b][q])) sup[b][a][q * W[a] + r / 64] |= 1ull << (r % 64);
  }
  if (!empty && arcConsistent(D, (1ull << n) - 1)) search(D);
  printf("m=%d T=%d: %s", m, (int)T, solutions ? "SATISFIABLE" : "NO SOLUTION");
  if (countAll) printf(", %llu solutions", solutions);
  printf(" (%llu nodes)\n", nodes);
}
