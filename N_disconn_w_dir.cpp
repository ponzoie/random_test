#include <bits/stdc++.h>
using namespace std;

mt19937 rng(static_cast<unsigned int>(chrono::steady_clock::now().time_since_epoch().count()));

int rand_int(int l, int r) {
    return uniform_int_distribution<int>(l, r)(rng);
}

long long rand_ll(long long l, long long r) {
    return uniform_int_distribution<long long>(l, r)(rng);
}

int main() {
    // 変更用パラメータ:
    // N_MIN, N_MAX: 頂点数 N の範囲
    // M_MIN, M_MAX: 辺数 M の範囲
    // W_MIN, W_MAX: 重みの範囲
    // ONE_INDEXED: true なら頂点番号を 1-indexed で出力
    // MAKE_EACH_COMPONENT_WEAKLY_CONNECTED: true なら各弱連結成分を弱連結にしてから余分な辺を足す
    // この生成器の「非連結」は弱連結ベース
    constexpr int N_MIN = 2;
    constexpr int N_MAX = 10;
    constexpr int M_MIN = 0;
    constexpr int M_MAX = 30;
    constexpr int W_MIN = 1;
    constexpr int W_MAX = 100;
    constexpr bool ONE_INDEXED = true;
    constexpr bool MAKE_EACH_COMPONENT_WEAKLY_CONNECTED = false;

    if (N_MIN < 2 || N_MIN > N_MAX || M_MIN > M_MAX || W_MIN > W_MAX) {
        cerr << "invalid parameter range" << '\n';
        return 1;
    }

    const int N = rand_int(N_MIN, N_MAX);
    vector<int> feasible_splits;
    for (int left_size = 1; left_size < N; ++left_size) {
        const int right_size = N - left_size;
        const long long min_edges = MAKE_EACH_COMPONENT_WEAKLY_CONNECTED
                                        ? max(0, left_size - 1) + max(0, right_size - 1)
                                        : 0;
        const long long max_edges = 1LL * left_size * (left_size - 1) +
                                    1LL * right_size * (right_size - 1);
        if (max<long long>(M_MIN, min_edges) <= min<long long>(M_MAX, max_edges)) {
            feasible_splits.push_back(left_size);
        }
    }
    if (feasible_splits.empty()) {
        cerr << "M range cannot make a weakly disconnected weighted directed graph" << '\n';
        return 1;
    }

    const int left_size = feasible_splits[rand_int(0, static_cast<int>(feasible_splits.size()) - 1)];
    const int right_size = N - left_size;
    const long long min_edges = MAKE_EACH_COMPONENT_WEAKLY_CONNECTED
                                    ? max(0, left_size - 1) + max(0, right_size - 1)
                                    : 0;
    const long long max_edges = 1LL * left_size * (left_size - 1) +
                                1LL * right_size * (right_size - 1);
    const int M = static_cast<int>(rand_ll(max<long long>(M_MIN, min_edges),
                                           min<long long>(M_MAX, max_edges)));

    vector<int> vertices(N);
    iota(vertices.begin(), vertices.end(), 0);
    shuffle(vertices.begin(), vertices.end(), rng);
    vector<int> left(vertices.begin(), vertices.begin() + left_size);
    vector<int> right(vertices.begin() + left_size, vertices.end());

    vector<pair<int, int>> edges;
    set<pair<int, int>> used;

    auto add_component_tree = [&](vector<int> component) {
        shuffle(component.begin(), component.end(), rng);
        for (int i = 1; i < static_cast<int>(component.size()); ++i) {
            const int parent_index = rand_int(0, i - 1);
            int u = component[parent_index];
            int v = component[i];
            if (rand_int(0, 1) == 1) {
                swap(u, v);
            }
            edges.emplace_back(u, v);
            used.emplace(u, v);
        }
    };

    if (MAKE_EACH_COMPONENT_WEAKLY_CONNECTED) {
        add_component_tree(left);
        add_component_tree(right);
    }

    vector<pair<int, int>> candidates;
    auto add_candidates = [&](const vector<int> &component) {
        for (int u : component) {
            for (int v : component) {
                if (u == v || used.count({u, v})) {
                    continue;
                }
                candidates.emplace_back(u, v);
            }
        }
    };

    add_candidates(left);
    add_candidates(right);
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
