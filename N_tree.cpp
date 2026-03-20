#include <bits/stdc++.h>
using namespace std;

mt19937 rng(static_cast<unsigned int>(chrono::steady_clock::now().time_since_epoch().count()));

int rand_int(int l, int r) {
    return uniform_int_distribution<int>(l, r)(rng);
}

int main() {
    // 変更用パラメータ:
    // N_MIN, N_MAX: 頂点数 N の範囲
    // ONE_INDEXED: true なら頂点番号を 1-indexed で出力
    constexpr int N_MIN = 1;
    constexpr int N_MAX = 10;
    constexpr bool ONE_INDEXED = true;

    if (N_MIN <= 0 || N_MIN > N_MAX) {
        cerr << "invalid parameter range" << '\n';
        return 1;
    }

    const int N = rand_int(N_MIN, N_MAX);
    vector<int> order(N);
    iota(order.begin(), order.end(), 0);
    shuffle(order.begin(), order.end(), rng);

    vector<pair<int, int>> edges;
    for (int i = 1; i < N; ++i) {
        const int parent_index = rand_int(0, i - 1);
        int u = order[parent_index];
        int v = order[i];
        if (u > v) {
            swap(u, v);
        }
        edges.emplace_back(u, v);
    }
    shuffle(edges.begin(), edges.end(), rng);

    cout << N << '\n';
    for (auto [u, v] : edges) {
        if (ONE_INDEXED) {
            ++u;
            ++v;
        }
        cout << u << ' ' << v << '\n';
    }
    return 0;
}
