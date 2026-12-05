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

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    // 1 - alice
    // 2 - bob

    int minEllement = *min_element(a.begin(), a.end());

    int countMin = count(a.begin(), a.end(), minEllement);

    if (countMin > n / 2) {
        cout << "Bob\n";
    } else {
        cout << "Alice\n";
    }

    return 0;
}