#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

std::string toRoman(int n) {
    if (n == 0) return "";
    std::string res = "";
    int values[] = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1};
    std::string symbols[] = {"M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX", "V", "IV", "I"};
    for (int i = 0; i < 13; ++i) {
        while (n >= values[i]) {
            res += symbols[i];
            n -= values[i];
        }
    }
    return res;
}

std::string makeNormal(std::string s) {
    std::string res = "";
    for (int i = 0; i < s.length(); ++i) {
        if (isdigit(s[i])) {
            int num = 0;
            while (i < s.length() && isdigit(s[i])) {
                num = num * 10 + (s[i] - '0');
                i++;
            }
            i--;
            res += toRoman(num);
        } else {
            res += s[i];
        }
    }
    return res;
}

int main() {
    freopen("bet.in", "r", stdin);
    freopen("bet.out", "w", stdout);

    std::string s1, s2;
    std::cin >> s1 >> s2;

    if (makeNormal(s1) == makeNormal(s2)) {
        std::cout << "YES\n";
    } else {
        std::cout << "NO\n";
    }
}