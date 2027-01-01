#include <iostream>
#include <string>

int main(){
    int n;
    std::cin >> n;
    std::string s;
    int x = 0;
    while(n--){
        std::cin >> s;
        if(s == "X++" || s == "++X"){
            x++;
        } else if(s == "X--" || s == "--X"){
            x--;
        }
    }
    std::cout << x << std::endl;
}