// IOI 2025 "Triple Peaks", Part I. O(N * sqrt(N)).
#include <bits/stdc++.h>
using namespace std;

long long count_triples(vector<int> H) {
    int n = H.size();
    long long total = 0;

    // Is (i, j, k) mythical? Also rejects indices that are out of range.
    auto ok = [&](int i, int j, int k) {
        if (i < 0 || j <= i || k <= j || k >= n) return false;
        array<int, 3> h = {H[i], H[j], H[k]}, d = {j - i, k - j, k - i};
        sort(h.begin(), h.end());
        sort(d.begin(), d.end());
        return h == d;
    };

    // Case A: the LEFT peak has the longest distance, so k = i + H[i].
    for (int i = 0; i < n; i++) {
        int k = i + H[i];
        if (k >= n) continue;
        int j1 = k - H[k], j2 = i + H[k];
        total += ok(i, j1, k);
        if (j2 != j1) total += ok(i, j2, k);
    }
    // Case B: the RIGHT peak has the longest distance, so i = k - H[k].
    for (int k = 0; k < n; k++) {
        int i = k - H[k];
        if (i < 0) continue;
        int j1 = i + H[i], j2 = k - H[i];
        total += ok(i, j1, k);
        if (j2 != j1) total += ok(i, j2, k);
    }
    // Case C1: MIDDLE is longest, H[i] = j - i and H[k] = k - j.
    for (int i = 0; i < n; i++) {
        int j = i + H[i];
        if (j >= n) continue;
        int k = i + H[j];
        if (k > j && k < n && H[k] == k - j) total++;
    }
    // Case C2: MIDDLE is longest, H[i] = k - j = x and H[k] = j - i = y.
    // Then i + x == k - y. Call that meeting point s.
    vector<vector<int>> L(2 * n), R(2 * n);
    for (int p = 0; p < n; p++) {
        L[p + H[p]].push_back(p);
        if (p - H[p] >= 0) R[p - H[p]].push_back(p);
    }
    for (int s = 0; s < n; s++) {
        if ((long long)L[s].size() * R[s].size() <= n) {
            // Few pairs: try every (i, k).
            for (int i : L[s])
                for (int k : R[s]) {
                    int x = H[i], y = H[k], j = i + y;
                    // x == y was already counted in case C1.
                    if (x != y && j < n && H[j] == x + y) total++;
                }
        } else {
            // Many pairs (rare): try every middle peak j instead.
            for (int j = 0; j < n; j++) {
                int twoY = H[j] + j - s, twoX = H[j] - j + s;
                if (twoX <= 0 || twoY <= 0 || (twoY & 1)) continue;
                int x = twoX / 2, y = twoY / 2, i = s - x, k = s + y;
                if (x != y && i >= 0 && k < n && H[i] == x && H[k] == y) total++;
            }
        }
    }
    return total;
}

#if __INCLUDE_LEVEL__ == 0  // only when this file is run directly, not when another file includes it
int main() {
    cout << "Type N, then the N heights (example: 7  4 1 4 3 2 6 1)\n";
    int n;
    if (!(cin >> n)) return 0;
    vector<int> H(n);
    for (int& h : H) cin >> h;
    cout << count_triples(H) << " mythical triples\n";
}
#endif
