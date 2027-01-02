#include <algorithm>
#include <iostream>
#include <string>

int main() {
    int testCount;
    std::cin >> testCount;
    while (testCount--) {
        int length, maxChanges;
        std::string word;
        std::cin >> length >> maxChanges >> word;

        int lastLPosition = -1;
        for (int i = 0; i < length; i++)
            if (word[i] == 'l') lastLPosition = i;

        int oCountBefore = 0;
        int longestOwl = 0;
        for (int wPosition = 0; wPosition < length - 1; wPosition++) {
            bool mustMakeW = word[wPosition] != 'w';
            bool mustMakeL = lastLPosition <= wPosition;
            int changesForWL = mustMakeW + mustMakeL;

            if (changesForWL <= maxChanges) {
                int changesLeft = maxChanges - changesForWL;
                int usableO = std::min(wPosition, oCountBefore + changesLeft);
                if (usableO >= 1)
                    longestOwl = std::max(longestOwl, usableO + 2);
            }

            if (word[wPosition] == 'o') oCountBefore++;
        }
        std::cout << longestOwl << '\n';
    }
}