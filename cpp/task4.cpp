#include <iostream>
#include <string>

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int t;
    std::cin >> t;
    while (t--) {
        std::string n;
        std::cin >> n;
        long long ans = 0;

        while (true) {
            bool beautiful = true;
            // проверяем, красиво ли число
            for (char c : n) {
                if (c > '3') {
                    beautiful = false;
                    break;
                }
            }
            if (beautiful) break;

            // формируем число из троек, которое добавим
            std::string add(n.size(), '0');
            for (int i = 0; i < n.size(); ++i) {
                if (n[i] > '3') add[i] = '3';
            }

            // прибавляем add к n
            int carry = 0;
            for (int i = n.size() - 1; i >= 0; --i) {
                int sum = (n[i] - '0') + (add[i] - '0') + carry;
                n[i] = (sum % 10) + '0';
                carry = sum / 10;
            }
            if (carry > 0) n = char(carry + '0') + n;

            ans++;
        }

        std::cout << ans << "\n";
    }
    return 0;
}
