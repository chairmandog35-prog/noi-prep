#include <iostream>
#include <string>

int main() {
    int n;
    std::cin >> n;
    while (n--) {
        std::string word;
        std::cin >> word;
        if (word.size() > 10)
            std::cout << word.front() << word.size() - 2 << word.back() << '\n';
        else
            std::cout << word << '\n';
    }
}
