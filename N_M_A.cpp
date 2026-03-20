#include <bits/stdc++.h>
using namespace std;

mt19937 rng(static_cast<unsigned int>(chrono::steady_clock::now().time_since_epoch().count()));

int rand_int(int l, int r) {
    return uniform_int_distribution<int>(l, r)(rng);
}

int main() {
    // 変更用パラメータ:
    // N_MIN, N_MAX: 要素数 N の範囲
    // M_MIN, M_MAX: 追加で出力する値 M の範囲
    // A_MIN, A_MAX: 数列 A の各要素の範囲
    constexpr int N_MIN = 1;
    constexpr int N_MAX = 10;
    constexpr int M_MIN = 0;
    constexpr int M_MAX = 10;
    constexpr int A_MIN = -100;
    constexpr int A_MAX = 100;

    if (N_MIN <= 0 || N_MIN > N_MAX || M_MIN > M_MAX || A_MIN > A_MAX) {
        cerr << "invalid parameter range" << '\n';
        return 1;
    }

    const int N = rand_int(N_MIN, N_MAX);
    const int M = rand_int(M_MIN, M_MAX);
    vector<int> A(N);
    for (int &x : A) {
        x = rand_int(A_MIN, A_MAX);
    }

    cout << N << ' ' << M << '\n';
    for (int i = 0; i < N; ++i) {
        if (i > 0) {
            cout << ' ';
        }
        cout << A[i];
    }
    cout << '\n';
    return 0;
}
