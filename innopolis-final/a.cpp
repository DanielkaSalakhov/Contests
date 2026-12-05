#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

typedef long long ll;

void solve() {
    int k;
    cin >> k;
    
    string word;
    cin >> word;
    
    vector<char> childs;
    int totalMistakes = 0;
    
    for (char i : word) {
        int bestMinChildIndex = -1;
        int minMistakes = 1000000000;
        
        for (int idx = 0; idx < childs.size(); ++idx) {
            char j = childs[idx];
            
            if (j < i) {
                int mistakes = i - j - 1;
                if (mistakes < minMistakes) {
                    minMistakes = mistakes;
                    bestMinChildIndex = idx;
                }
            }
        }
        
        if (bestMinChildIndex != -1) {
            totalMistakes += minMistakes;
            
            childs[bestMinChildIndex] = i;
        } else if (bestMinChildIndex == -1) {
            totalMistakes += i - 'A';
        } else {
            childs.push_back(i);
        }
    }
    
    if (totalMistakes <= k) {
        cout << childs.size() << "\n";
    } else {
        cout << "Impossible\n";
    }
}


int main() {
    // Alphabet Contest
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    //freopen("input.txt", "r", stdin);
    
    solve();
}