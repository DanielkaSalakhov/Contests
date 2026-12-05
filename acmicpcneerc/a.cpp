#include <iostream>
#include <string>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    std::string N;
    int K;
    
    std::cin >> N >> K;

    std::string P = "";

    for (char digit : N) {
        while (K > 0 && !P.empty() && P.back() < digit) {
            P.pop_back();
            K--;
        }
        P.push_back(digit);
    }

    if (K > 0) {
        P = P.substr(0, P.length() - K);
    }

    std::cout << P << "\n";

    return 0;
}