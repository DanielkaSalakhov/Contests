#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

struct Figure {
    int x;
    int y;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    Figure king;
    Figure first;
    Figure second;

    cin >> king.x >> king.y;
    cin >> first.x >> first.y;
    cin >> second.x >> second.y;

    string name;

    for (int i = 0; i < 50; i++) {
        pair<int, int> move;
        cin >> name >> move.first >> move.second;

        // choosing the best move for one of rooks to mat king

        cout << name << " " << move.first << " " << move.second << "\n";
        cout.flush();
    }
}