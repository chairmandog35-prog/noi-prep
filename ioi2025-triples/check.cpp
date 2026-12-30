// Verifies every construction file.
#include "triples.cpp"
int main() {
    for (auto [M, K] : vector<pair<int, long long>>{{20, 30}, {500, 2000}, {5000, 50000}, {30000, 700000}, {100000, 2000000}, {200000, 12000000}}) {
        ifstream f("out_" + to_string(M) + ".txt");
        int n = 0; f >> n; vector<int> H(n);
        bool valid = n >= 3 && n <= M;
        for (int& h : H) valid &= bool(f >> h) && h >= 1 && h <= n - 1;
        long long T = valid ? count_triples(H) : 0;
        printf("M=%-6d K=%-8lld got %-8lld %s\n", M, K, T, T >= K ? "FULL" : "SHORT");
    }
}
