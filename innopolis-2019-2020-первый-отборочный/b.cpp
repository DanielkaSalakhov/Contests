#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n;
    cin >> n;
    vector<string> words(n);
    vector<int> sizes(n);

    for (int i = 0; i < n; i++) {
        cin >> words[i];
        sizes[i] = words[i].size();
    }
    
    // макисмальная длина и будет максимальной длинной дерева
    int maxLen = 0;
    for (int i : sizes) {
        maxLen = max(i, maxLen);
    }

    // теперь нужна оптимальная первая буква, те та которая встречается чаще

    int changes = 0;

    for (int pos = 0; pos < maxLen; pos++) {
        int countChars[26] = {0};
        int wordsAtPosition = 0;

        for (int i = 0; i < n; i++) {
            if (pos < sizes[i]) {
                countChars[words[i][pos] - 'a']++;
                wordsAtPosition++;
            }
        }

        int seenOften = 0;

        for (int j = 0; j < 26; j++) {
            seenOften = max(seenOften, countChars[j]);
        }

        changes += (wordsAtPosition - seenOften);
    }
    
    cout << changes << "\n";
}