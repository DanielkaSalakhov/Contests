#include <iostream>

using namespace std;

int main() {
    //freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    int a, b;
    cin >> a >> b;

    if (b == 0) {
        cout << "0\n";
    } else {
        cout << min(b, a + 1) << "\n";
    }
}