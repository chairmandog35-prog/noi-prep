// Part II: put edge (u,v) at position u+v with height v-u; every triangle u<s<v is a mythical triple.
// usage: build [M vertices passes seed]  -> writes out_M.txt (no numbers: the M=500 case)
#include "triples.cpp"
typedef unsigned long long u64;
int main(int argc, char** argv) {
    int N = argc > 4 ? atoi(argv[1]) : 500, m = argc > 4 ? atoi(argv[2]) : 160, passes = argc > 4 ? atoi(argv[3]) : 30;
    mt19937 rng(argc > 4 ? atoi(argv[4]) : 1);
    // vertices: random numbers in [0, N), kept distinct
    vector<int> A(N), idx(N, -1);
    iota(A.begin(), A.end(), 0);
    shuffle(A.begin(), A.end(), rng);
    A.resize(m); sort(A.begin(), A.end());
    for (int a = 0; a < m; a++) idx[A[a]] = a;
    int W = (m + 63) / 64;
    vector<u64> adj((size_t)m * W, 0);
    vector<int> deg(m), E(N, -1), order(N), H(N, 1), best = H;
    iota(order.begin(), order.end(), 0);
    auto flip = [&](int a, int b, int d) {
        adj[(size_t)a * W + b / 64] ^= 1ULL << (b % 64);
        adj[(size_t)b * W + a / 64] ^= 1ULL << (a % 64);
        deg[a] += d; deg[b] += d;
    };
    long long bestT = 0;
    for (int pass = 1; pass <= passes; pass++) {
        shuffle(order.begin(), order.end(), rng);
        for (int t : order) {
            if (E[t] >= 0) flip(E[t], idx[t - A[E[t]]], -1), E[t] = -1;
            double top = -1; int bu = -1, bv = -1;
            for (int a = 0; a < m && 2 * A[a] < t; a++) {
                int b = idx[t - A[a]];
                if (b < 0) continue;
                int c = 0;
                for (int w = 0; w < W; w++) c += __builtin_popcountll(adj[(size_t)a * W + w] & adj[(size_t)b * W + w]);
                double score = c + (deg[a] + deg[b]) * 0.002 + (rng() % 1000) * 1e-6;
                if (score > top) top = score, bu = a, bv = b;
            }
            if (bu >= 0) flip(bu, bv, 1), E[t] = bu;
        }
        for (int t = 0; t < N; t++) H[t] = E[t] < 0 ? 1 : t - 2 * A[E[t]];
        long long T = count_triples(H);
        if (T > bestT) bestT = T, best = H;
        fprintf(stderr, "M=%d m=%d pass %d: %lld\n", N, m, pass, T);
    }
    FILE* f = fopen(("out_" + to_string(N) + ".txt").c_str(), "w");
    fprintf(f, "%d\n", N);
    for (int h : best) fprintf(f, "%d ", h);
    fclose(f);
}
