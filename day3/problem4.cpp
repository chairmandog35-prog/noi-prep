#include <iostream>

int main(){
    int n;
    std::cin >> n;
    while(n--){
        int total = 9 * (9+1) / 2;
        int x;
        for(int i = 0; i < 9; i++){
            std::cin >> x;
            total -= x;
        }
        std::cout << total << std::endl;
    }
    std::cout << std::endl;
}