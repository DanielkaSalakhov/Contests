#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

typedef long long ll;

using namespace std;

ll getTimeBetweenFloors(ll f1, ll f2) {
    if (f1 == f2) return 0;
    
    ll stairs = abs(f1 - f2) * 5;
    
    ll elevator = 10 + abs(f1 - f2) * 1;
    
    return min(stairs, elevator);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);

    ll n, m, k;
    cin >> n >> m >> k;

    ll a, b;
    cin >> a >> b;

    a = a - 1;
    b = b - 1;

    ll flatsInOneEntarance = m * k;

    ll entrance1 = a / flatsInOneEntarance;
    ll entrance2 = b / flatsInOneEntarance;

    ll floor1 = (a % flatsInOneEntarance) / k;
    ll floor2 = (b % flatsInOneEntarance) / k;

    // 1
    ll timeDown = getTimeBetweenFloors(floor1, 0);

    // 2
    ll distClockwise = abs(entrance1 - entrance2);
    ll distCounterClockwise = n - distClockwise;
    ll minEntranceDist = min(distClockwise, distCounterClockwise);
    ll timeStreet = minEntranceDist * 15;

    // 3
    ll timeUp = getTimeBetweenFloors(0, floor2);

    ll totalTime = timeDown + timeStreet + timeUp;

    if (entrance1 == entrance2) {
        ll directTime = getTimeBetweenFloors(floor1, floor2);
        totalTime = min(totalTime, directTime);
    }

    cout << totalTime << "\n";

    return 0;
}