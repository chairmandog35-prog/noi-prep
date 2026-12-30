// M=20: hill climbing on the heights (change one or two, keep if not worse, restart when stuck).
#include "triples.cpp"
int main() {
    mt19937 r(1); int n = 20; long long top = 0;
    for (int run = 0; run < 3000 && top < 30; run++) {
        vector<int> H(n);
        for (int& h : H) h = 1 + r() % (n - 1);
        long long cur = count_triples(H);
        for (int it = 0; it < 20000; it++) {
            vector<int> G = H;
            for (int c = 1 + r() % 2; c--;) G[r() % n] = 1 + r() % (n - 1);
            long long v = count_triples(G);
            if (v >= cur) cur = v, H = G;
        }
        if (cur > top) {
            top = cur; FILE* f = fopen("out_20.txt", "w");
            fprintf(f, "%d\n", n); for (int h : H) fprintf(f, "%d ", h); fclose(f);
            printf("%lld\n", top); fflush(stdout);
        }
    }
}
