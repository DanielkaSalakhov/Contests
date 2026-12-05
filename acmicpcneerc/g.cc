#include <iostream>
#include <string>
#include <vector>
#include <cctype>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::string s;
    std::getline(std::cin, s);

    std::vector<int> tags; // 1 = UP, 2 = DOWN
    std::string result = "";

    for (size_t i = 0; i < s.length(); ) {
        if (s[i] == '<') {
            if (s.substr(i, 4) == "<UP>") {
                tags.push_back(1);
                i += 4;
            } else if (s.substr(i, 6) == "<DOWN>") {
                tags.push_back(2);
                i += 6;
            } else if (s.substr(i, 5) == "</UP>") {
                if (!tags.empty()) tags.pop_back();
                i += 5;
            } else if (s.substr(i, 7) == "</DOWN>") {
                if (!tags.empty()) tags.pop_back();
                i += 7;
            }
        } else {
            char c = s[i];
            if (!tags.empty()) {
                if (tags.back() == 1) {
                    c = toupper(c);
                } else if (tags.back() == 2) {
                    c = tolower(c);
                }
            }
            result += c;
            i++;
        }
    }

    std::cout << result << "\n";

    return 0;
}