#include <bits/stdc++.h>
using namespace std;

mt19937 rng(static_cast<unsigned int>(chrono::steady_clock::now().time_since_epoch().count()));

int rand_int(int l, int r) {
    return uniform_int_distribution<int>(l, r)(rng);
}

long long rand_ll(long long l, long long r) {
    return uniform_int_distribution<long long>(l, r)(rng);
}

pair<int, int> normalize_edge(int u, int v) {
    if (u > v) {
        swap(u, v);
    }
    return {u, v};
}

int main() {
    // 変更用パラメータ:
    // N_MIN, N_MAX: 頂点数 N の範囲
    // M_MIN, M_MAX: 辺数 M の範囲
    // W_MIN, W_MAX: 重みの範囲
    // ONE_INDEXED: true なら頂点番号を 1-indexed で出力
    constexpr int N_MIN = 1;
    constexpr int N_MAX = 10;
    constexpr int M_MIN = 0;
    constexpr int M_MAX = 20;
    constexpr int W_MIN = 1;
    constexpr int W_MAX = 100;
    constexpr bool ONE_INDEXED = true;

    if (N_MIN <= 0 || N_MIN > N_MAX || M_MIN > M_MAX || W_MIN > W_MAX) {
        cerr << "invalid parameter range" << '\n';
        return 1;
    }

    const int N = rand_int(N_MIN, N_MAX);
    const long long min_edges = max(0, N - 1);
    const long long max_edges = 1LL * N * (N - 1) / 2;
    const long long lower = max<long long>(M_MIN, min_edges);
    const long long upper = min<long long>(M_MAX, max_edges);
    if (lower > upper) {
        cerr << "M range cannot make a connected weighted undirected graph" << '\n';
        return 1;
    }

    const int M = static_cast<int>(rand_ll(lower, upper));
    vector<int> order(N);
    iota(order.begin(), order.end(), 0);
    shuffle(order.begin(), order.end(), rng);

    vector<pair<int, int>> edges;
    set<pair<int, int>> used;
    for (int i = 1; i < N; ++i) {
        const int parent_index = rand_int(0, i - 1);
        const auto e = normalize_edge(order[parent_index], order[i]);
        edges.push_back(e);
        used.insert(e);
    }

    vector<pair<int, int>> candidates;
    for (int u = 0; u < N; ++u) {
        for (int v = u + 1; v < N; ++v) {
            const auto e = normalize_edge(u, v);
            if (!used.count(e)) {
                candidates.push_back(e);
            }
        }
    }
    shuffle(candidates.begin(), candidates.end(), rng);

    const int need = M - static_cast<int>(edges.size());
    edges.insert(edges.end(), candidates.begin(), candidates.begin() + need);
    shuffle(edges.begin(), edges.end(), rng);

    cout << N << ' ' << M << '\n';
    for (auto [u, v] : edges) {
        const int w = rand_int(W_MIN, W_MAX);
        if (ONE_INDEXED) {
            ++u;
            ++v;
        }
        cout << u << ' ' << v << ' ' << w << '\n';
    }
    return 0;
}
