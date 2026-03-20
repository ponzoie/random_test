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
    // DIRECT_FROM_PARENT_TO_CHILD: true なら親 -> 子, false なら各辺の向きをランダムにする
    constexpr int N_MIN = 1;
    constexpr int N_MAX = 10;
    constexpr bool ONE_INDEXED = true;
    constexpr bool DIRECT_FROM_PARENT_TO_CHILD = true;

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
        if (!DIRECT_FROM_PARENT_TO_CHILD && rand_int(0, 1) == 1) {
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
