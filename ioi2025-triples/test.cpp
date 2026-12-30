#include "triples.cpp"
long long brute(const vector<int>& H) {
    int n = H.size(); long long t = 0;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++) {
        multiset<int> a = {H[i], H[j], H[k]}, b = {j - i, k - j, k - i};
        t += a == b;
    }
    return t;
}
int main() {
    assert(count_triples({4, 1, 4, 3, 2, 6, 1}) == 3);
    mt19937 r(1);
    for (int it = 0; it < 200000; it++) {
        int n = 3 + r() % 30, m = 1 + r() % (n - 1);
        vector<int> H(n);
        for (int& h : H) h = 1 + r() % m;
        if (it % 3 == 0) sort(H.begin(), H.end());
        // force big meeting-point groups so the "try every j" branch runs
        if (it % 3 == 1) { int s = r() % n; for (int p = 0; p < n; p++) if (p != s && r() % 4) H[p] = abs(p - s); }
        if (count_triples(H) != brute(H)) { printf("FAIL n=%d it=%d\n", n, it); return 1; }
    }
    puts("200000 random tests passed");
    int n = 200000;
    for (int t = 0; t < 4; t++) {
        vector<int> H(n);
        for (int p = 0; p < n; p++) {
            if (t == 0) H[p] = 1 + r() % 10;
            if (t == 1) H[p] = 1 + r() % (n - 1);
            if (t == 2) H[p] = max(1, abs(p - n / 2));
            if (t == 3) H[p] = max(1, abs(p % 900 - 450));
        }
        clock_t c = clock();
        long long v = count_triples(H);
        printf("big test %d: %lld in %.2fs\n", t, v, double(clock() - c) / CLOCKS_PER_SEC);
    }
}
