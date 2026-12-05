#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

typedef long long ll;

using namespace std;

char f(const string& s) {
    if (s.length() == 1) {
        return s[0];
    }
    
    vector<char> stack;
    stack.reserve(s.length());

    for (char c : s) {
        if (c == '(') {
            continue;
        } 
        else if (c == ')') {
            char right = stack.back();
            stack.pop_back();
            char op = stack.back();
            stack.pop_back();
            char left = stack.back();
            stack.pop_back();

            char res = '0';
            if (op == '&') {
                res = (left == '1' && right == '1') ? '1' : '0';
            } else if (op == '|') {
                res = (left == '1' || right == '1') ? '1' : '0';
            } else if (op == '^') {
                res = (left != right) ? '1' : '0';
            }
            stack.push_back(res);
        } 
        else {
            // кладем '0', '1', '&', '|', '^'
            stack.push_back(c);
        }
    }
    return stack.back();
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);

    string s;
    cin >> s;

    int m;
    cin >> m;

    string result = "";
    result.reserve(m + 1);

    result.push_back(f(s));

    for (int i = 0; i < m; i++) {
        int pos;
        char c;
        cin >> pos >> c;
        
        s[pos - 1] = c;
        
        result.push_back(f(s));
    }

    cout << result << "\n";

    return 0;
}
