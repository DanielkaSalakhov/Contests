#include <iostream>
#include <algorithm>
#include <cmath>

typedef long long ll;
const ll mod = 1e9;

struct Matrix {
    ll mat [3][3];
    Matrix() {
        //std::cout << "Consructor is working!" << "\n";
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                mat[i][j] = 0;
            }
        }
    }
};

Matrix mul(Matrix a, Matrix b) {
    Matrix C;
    
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            for (int k = 0; k < 3; ++k) {
                C.mat[i][j] = (C.mat[i][j] + a.mat[i][k] * b.mat[k][j] % mod) % mod;
            }
        }
    }
    return C;
}

Matrix pow(Matrix a, ll p) {
    Matrix res;
    for (int i = 0; i < 3; ++i) {
        res.mat[i][i] = 1;
    }

    while (p) {
        if (p & 1) {
            res = mul(res, a);
        }
        a = mul(a, a);
        p >>= 1;
    }
    return res;
}

int main() {
    //freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    ll n;
    std::cin >> n;

    ll a[3];
    for (int i = 0; i < 3; ++i) {
        std::cin >> a[i];
    }

    if (n < 3) {
        std::cout << a[n] % mod << "\n";
        return 0;
    }

    // a_k     = 0*a_{k-1} + 1*a_{k-2} + 1*a_{k-3}
    // a_{k-1} = 1*a_{k-1} + 0*a_{k-2} + 0*a_{k-3}
    // a_{k-2} = 0*a_{k-1} + 1*a_{k-2} + 0*a_{k-3}

    Matrix M;
    M.mat[0][0] = 0; M.mat[0][1] = 1; M.mat[0][2] = 1;
    M.mat[1][0] = 1; M.mat[1][1] = 0; M.mat[1][2] = 0;
    M.mat[2][0] = 0; M.mat[2][1] = 1; M.mat[2][2] = 0;

    Matrix matrix = pow(M, n - 2);

    ll ans = (matrix.mat[0][0] * (a[2] % mod)) % mod;
    ans = (ans + matrix.mat[0][1] * (a[1] % mod)) % mod;
    ans = (ans + matrix.mat[0][2] * (a[0] % mod)) % mod;

    std::cout << ans << "\n";

    return 0;
}