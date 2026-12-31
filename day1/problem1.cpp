#include <iostream>

int main() {
    int n;
    std::cin >> n;
    for (int k = 1; n > 0; k++)
        for (const char* word : {"PAK", "GANERN"})
            for (int i = 0; i < k && n > 0; i++, n--)
                std::cout << word << '\n';
}