#include <iostream>
#include <string>
#include <algorithm>
#include <cmath>

typedef long long ll;

std::string toBinary(ll n) {
    if (n == 0) return "0";
    std::string s = "";
    while (n > 0) {
        s += (n % 2 == 0 ? '0' : '1');
        n /= 2;
    }
    std::reverse(s.begin(), s.end());
    return s;
}

ll buildPalindrome(ll prefix, int targetLen) {
    std::string pStr = toBinary(prefix);

    int expectedPrefixLen = (targetLen + 1) / 2;
    if (pStr.length() < (size_t)expectedPrefixLen) {
        return (1LL << (targetLen - 1)) - 1;
    }

    std::string res = pStr;
    std::string rev = pStr;
    std::reverse(rev.begin(), rev.end());

    if (targetLen % 2 == 0) {
        res += rev;
    } else {
        res += rev.substr(1);
    }
    
    return stoll(res, nullptr, 2);
}

int main() {
    ll n;
    if (!(std::cin >> n)) return 0;

    if (n == 0) {
        std::cout << 0 << std::endl;
        return 0;
    }

    std::string s = toBinary(n);
    int len = s.length();
    int k = (len + 1) / 2;

    // извлекаем префикс (первую половину бит)
    ll prefix = stoll(s.substr(0, k), nullptr, 2);

    ll v1 = buildPalindrome(prefix, len);

    if (v1 <= n) {
        std::cout << v1 << std::endl;
    } else {
        if (prefix == 1LL << (k - 1) && len > 1) {
            // случай, состоящий из 1
            std::cout << (1LL << (len - 1)) - 1 << std::endl;
        } else {
            std::cout << buildPalindrome(prefix - 1, len) << std::endl;
        }
    }

    return 0;
}