#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

int main() {
    int t;
    std::cin >> t;
    
    while (t--) {
        std::string s;
        std::cin >> s;
        
        long long ans = 0;
        long long carry = 0;
        
        for (int i = s.size() - 1; i >= 0; i--) {
            int digit = s[i] - '0';
            digit += carry;
            
            if (digit > 3) {
                int add = 0;
                while ((digit + add) % 10 > 3) {
                    add++;
                }
                ans += add;
                carry = (digit + add) / 10;
            } else {
                carry = 0;
            }
        }
        
        while (carry > 0) {
            int add = 0;
            while ((carry + add) % 10 > 3) {
                add++;
            }
            ans += add;
            carry = (carry + add) / 10;
        }
        
        std::cout << ans << "\n";
    }
    
    return 0;
}