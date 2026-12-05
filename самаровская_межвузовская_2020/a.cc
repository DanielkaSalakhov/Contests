#include <iostream>
#include <vector>

typedef long long ll;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    ll n;
    std::cin >> n;

    ll hash = 0;
    // при изучении хеша обнаружилось что элементы в самом конце располагаются в порядке убывания
    // с чередованием знаков
    // для четных ничего не меняется когда мы прибавляем к ним u, все самоуничтожается
    // для нечетных остается либо +u, либо -u
    // мы не можем наивно прибавлять тк элементов 10^9, поэтому поддерживаем хеш в зависимости от четности

    std::vector<ll> a(n);
    for (int i = 0; i < n; i++) {
        std::cin >> a[i];

        if ((n - 1 - i) % 2 == 0) {
            hash += a[i];
        } else {
            hash -= a[i];
        }
    }

    ll q;
    std::cin >> q;

    for (int i = 0; i < q; i++) {
        ll l, r, u;
        std::cin >> l >> r >> u;

        int len = r - l + 1;
        if (len % 2 != 0) {
            if ((n - l) % 2 == 0) {
                hash += u;
            } else {
                hash -= u;
            }
        }
        std::cout << hash << "\n";
    }

    return 0;
}