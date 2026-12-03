// Non-dominated sorting, d in {2,3,4}, n up to 2e5.
// Divide-and-conquer (Jensen/Fortin): split on obj0 by index over the
// lex-sorted points; cross-update lower half -> upper half on the remaining
// objectives. The cross step peels one dimension via CDQ and bottoms out in a
// Fenwick prefix-max over a compressed coordinate.

#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

static const int MAXM = 200005;

static int D, M;
static int X[4][MAXM];   // distinct coordinates per objective
static int C[4][MAXM];   // compressed coordinate per objective
static int distinctCnt[4];
static int rk[MAXM];

// Fenwick prefix-max, reset in O(1) via a version stamp.
static int bitVal[MAXM];
static int bitVer[MAXM];
static int curVer = 0;
static int bitN = 0;

static inline void bitUpdate(int i, int v) {
    for (++i; i <= bitN; i += i & (-i)) {
        if (bitVer[i] != curVer) { bitVer[i] = curVer; bitVal[i] = v; }
        else if (bitVal[i] < v) { bitVal[i] = v; }
    }
}
static inline int bitQuery(int i) {
    int r = -1;
    for (++i; i > 0; i -= i & (-i)) {
        if (bitVer[i] == curVer && bitVal[i] > r) r = bitVal[i];
    }
    return r;
}

// 2D cross: targets in H pick up max rank from sources in L that dominate them
// on (dimA, dimB); earlier objectives already guaranteed satisfied.
static void cross2D(vector<int>& L, vector<int>& H, int dimA, int dimB) {
    if (L.empty() || H.empty()) return;
    const int* xa = X[dimA];
    if ((long long)L.size() * H.size() <= 1024) {
        const int* xb = X[dimB];
        for (int h : H) {
            int a = xa[h], b = xb[h], best = -1;
            for (int l : L)
                if (xa[l] <= a && xb[l] <= b && rk[l] > best) best = rk[l];
            if (best + 1 > rk[h]) rk[h] = best + 1;
        }
        return;
    }
    // sort copies: callers (selfRank) need L/H order preserved afterwards.
    vector<int> Ls(L), Hs(H);
    sort(Ls.begin(), Ls.end(), [&](int p, int q){ return xa[p] < xa[q]; });
    sort(Hs.begin(), Hs.end(), [&](int p, int q){ return xa[p] < xa[q]; });
    ++curVer;
    bitN = distinctCnt[dimB];
    const int* cb = C[dimB];
    int si = 0, ns = (int)Ls.size();
    for (int h : Hs) {
        int ah = xa[h];
        while (si < ns && xa[Ls[si]] <= ah) { bitUpdate(cb[Ls[si]], rk[Ls[si]]); ++si; }
        int q = bitQuery(cb[h]);
        if (q + 1 > rk[h]) rk[h] = q + 1;
    }
}

// 3D cross over (d1,d2,d3): CDQ on d1, cross2D on (d2,d3) at each merge.
static int gd2, gd3;
static vector<pair<int,int>> ev;   // (d1 value, packed: idx<<1 | isTarget)

static void cdq(int lo, int hi) {
    if (hi - lo <= 1) return;
    int mid = (lo + hi) >> 1;
    cdq(lo, mid);
    cdq(mid, hi);
    vector<int> L, H;
    for (int i = lo; i < mid; i++) if ((ev[i].second & 1) == 0) L.push_back(ev[i].second >> 1);
    for (int i = mid; i < hi; i++) if (ev[i].second & 1) H.push_back(ev[i].second >> 1);
    cross2D(L, H, gd2, gd3);
}

static void cross3D(vector<int>& L, vector<int>& H, int d1, int d2, int d3) {
    if (L.empty() || H.empty()) return;
    if ((long long)L.size() * H.size() <= 1024) {
        const int *x1 = X[d1], *x2 = X[d2], *x3 = X[d3];
        for (int h : H) {
            int a = x1[h], b = x2[h], c = x3[h], best = -1;
            for (int l : L)
                if (x1[l] <= a && x2[l] <= b && x3[l] <= c && rk[l] > best) best = rk[l];
            if (best + 1 > rk[h]) rk[h] = best + 1;
        }
        return;
    }
    gd2 = d2; gd3 = d3;
    ev.clear();
    ev.reserve(L.size() + H.size());
    for (int l : L) ev.push_back({X[d1][l], (l << 1)});
    for (int h : H) ev.push_back({X[d1][h], (h << 1) | 1});
    sort(ev.begin(), ev.end());   // ties: source (even) before target (odd)
    cdq(0, (int)ev.size());
}

// helperA: ranks within S (lex-sorted), splitting obj0 by index.
static void selfRank(vector<int>& S) {
    int n = (int)S.size();
    if (n < 2) return;
    if (n <= 64) {
        for (int a = 0; a < n; a++) {
            int ia = S[a], r1 = rk[ia] + 1;
            for (int b = a + 1; b < n; b++) {
                int ib = S[b];
                bool dom = true;
                for (int k = 0; k < D; k++) if (X[k][ia] > X[k][ib]) { dom = false; break; }
                if (dom && r1 > rk[ib]) rk[ib] = r1;
            }
        }
        return;
    }
    int mid = n >> 1;
    vector<int> L(S.begin(), S.begin() + mid);
    vector<int> H(S.begin() + mid, S.end());
    selfRank(L);
    if (D == 3) cross2D(L, H, 1, 2);
    else        cross3D(L, H, 1, 2, 3);
    selfRank(H);
}

// d=2: single sweep over lex order with Fenwick prefix-max on obj1.
static void rank2D(vector<int>& order) {
    ++curVer;
    bitN = distinctCnt[1];
    const int* c1 = C[1];
    for (int i : order) {
        int q = bitQuery(c1[i]);
        rk[i] = (q >= 0) ? q + 1 : 0;
        bitUpdate(c1[i], rk[i]);
    }
}

// ---- fast input (buffered fread; portable across libc/MinGW) ----
static char inBuf[1 << 22];
static int inLen = 0, inPos = 0;
static inline int gc() {
    if (inPos == inLen) {
        inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen == 0) return -1;
    }
    return inBuf[inPos++];
}
static inline int readInt() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) { if (c == -1) return 0; c = gc(); }
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sgn;
}

int main() {
    int n = readInt();
    D = readInt();

    static int raw[MAXM][4];
    for (int i = 0; i < n; i++)
        for (int k = 0; k < D; k++) raw[i][k] = readInt();

    // deduplicate identical coordinate tuples
    vector<int> idx(n);
    for (int i = 0; i < n; i++) idx[i] = i;
    sort(idx.begin(), idx.end(), [&](int a, int b){
        for (int k = 0; k < D; k++) if (raw[a][k] != raw[b][k]) return raw[a][k] < raw[b][k];
        return false;
    });
    vector<int> group(n);
    M = 0;
    for (int t = 0; t < n; t++) {
        int i = idx[t];
        bool same = M > 0;
        if (same) for (int k = 0; k < D; k++) if (X[k][M-1] != raw[i][k]) { same = false; break; }
        if (!same) { for (int k = 0; k < D; k++) X[k][M] = raw[i][k]; M++; }
        group[i] = M - 1;
    }

    // compress each objective
    for (int k = 0; k < D; k++) {
        vector<int> vals(X[k], X[k] + M);
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        distinctCnt[k] = (int)vals.size();
        for (int i = 0; i < M; i++)
            C[k][i] = (int)(lower_bound(vals.begin(), vals.end(), X[k][i]) - vals.begin());
    }

    for (int i = 0; i < M; i++) rk[i] = 0;

    vector<int> order(M);
    for (int i = 0; i < M; i++) order[i] = i;
    sort(order.begin(), order.end(), [&](int a, int b){
        for (int k = 0; k < D; k++) if (X[k][a] != X[k][b]) return X[k][a] < X[k][b];
        return false;
    });

    if (D == 2) rank2D(order);
    else selfRank(order);

    // output
    string out;
    out.reserve((size_t)n * 7);
    char buf[16];
    for (int i = 0; i < n; i++) {
        int v = rk[group[i]];
        int len = 0;
        if (v == 0) buf[len++] = '0';
        else { while (v) { buf[len++] = '0' + v % 10; v /= 10; } }
        while (len) out.push_back(buf[--len]);
        out.push_back(i + 1 < n ? ' ' : '\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
