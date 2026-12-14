#pragma once
#include <cassert>
#include <vector>

// Gale–Shapley 法。左 n 人、右 m 人で左側に最適な安定マッチングを求める。
// left[i], right[j] は反対側全員の番号を希望順に並べた順列。同順位なし、未成立より全員を優先。
// 左の各人に対し右の相手の番号を返す。未成立は -1。空も可。時間・追加空間 O(nm+n+m)。
inline std::vector<int> stable_matching(const std::vector<std::vector<int>>& left, const std::vector<std::vector<int>>& right) {
    int n = int(left.size()), m = int(right.size());
    std::vector<std::vector<int>> rank(m, std::vector<int>(n));
    for (int j = 0; j < m; ++j) {
        assert(int(right[j].size()) == n);
        for (int k = 0; k < n; ++k) {
            int i = right[j][k];
            assert(0 <= i && i < n);
            rank[j][i] = k;
        }
    }

    std::vector<int> next(n), partner(m, -1);
    for (int s = 0; s < n; ++s) {
        assert(int(left[s].size()) == m);
        int i = s;
        while (i != -1 && next[i] < m) {
            int j = left[i][next[i]++];
            assert(0 <= j && j < m);
            int old = partner[j];
            if (old != -1 && rank[j][old] < rank[j][i]) continue;
            partner[j] = i;
            i = old; // 断られた人は前回の続きから申し込む。
        }
    }
    std::vector<int> mate(n, -1);
    for (int j = 0; j < m; ++j) {
        if (partner[j] != -1) mate[partner[j]] = j;
    }
    return mate;
}
