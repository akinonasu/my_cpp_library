// ビームサーチ練習用。単体で実行: g++ -std=c++23 -O2 beam_template.cpp -o beam
// 入力: N C と N 行の「重さ 価値」。出力: 長さ N の 01 列（1=採用、0=見送り）。
// 重さ合計 <= C で価値合計を最大化する。例題はナップサック。ビームは最適を保証しない。
// N=0..200、C と重さは 0..10^9、価値は -10^9..10^9。
// AI生成コード。短期AHCで使うなら開始前にコードを公開し、提出の該当箇所に実URLを記載。
// 出典URL: 【公開後、提出時にここを公開コードのURLへ置き換える】
#include <algorithm>
#include <cassert>
#include <chrono>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using Clock = std::chrono::steady_clock;
constexpr int WIDTH = 16;      // 1なら各ターンで1候補だけ残す。初めは小さく。
constexpr int TIME_MS = 100;   // 練習用。本番は入出力・重い1回分の余裕を残す。

// ① 問題の入力、途中状態、「何を出力すればその状態になるか」。
struct Problem {
    int n;
    long long capacity;
    std::vector<long long> weight, value;
};
struct State {
    long long weight = 0, value = 0;
    std::string actions;  // 例: "01" は1個目を見送り、2個目を採用
};

// ② 合法な手だけを列挙し、その手を子のコピーに適用する。
std::vector<int> legal_moves(const Problem& p, const State& s, int turn) {
    std::vector<int> moves{0};  // 見送りは常に可能
    if (s.weight + p.weight[turn] <= p.capacity) moves.push_back(1);
    return moves;
}
void apply_move(const Problem& p, State& s, int turn, int move) {
    s.actions.push_back(move == 1 ? '1' : '0');
    if (move == 1) {
        s.weight += p.weight[turn];
        s.value += p.value[turn];
    }
}

// ③ 枝を残すための仮評価。大きいほど有望。例では次の1個だけ先読みする。
long long evaluate(const Problem& p, const State& s, int next_turn) {
    if (next_turn < p.n && s.weight + p.weight[next_turn] <= p.capacity)
        return s.value + std::max(0LL, p.value[next_turn]);
    return s.value;
}

// ④ 提出できる形に完成させて、本当の得点で比較する。仮評価は使わない。
// この例は「残りを全部見送る」が必ず合法。他の問題では合法な完成方法に変える。
State finish(const Problem& p, State s) {
    s.actions.resize(p.n, '0');
    return s;
}
long long final_score(const State& complete) { return complete.value; }

// ここからは共通の探索。beam = 今の層、next = 1手進めた子を全部集めた層。
State beam_search(const Problem& p, int width, Clock::time_point deadline) {
    assert(width >= 1);
    State initial;
    State best = finish(p, initial);  // 開始直後に時間切れでも合法解がある
    std::vector<State> beam{initial};
    struct Candidate {
        long long rank;
        State state;
    };
    for (int turn = 0; turn < p.n; ++turn) {
        std::vector<Candidate> next;
        for (const State& parent : beam) {
            if (Clock::now() >= deadline) return best;
            for (int move : legal_moves(p, parent, turn)) {
                if (Clock::now() >= deadline) return best;
                State child = parent;  // 親は変更しない。兄弟同士も影響しない。
                apply_move(p, child, turn, move);

                State complete = finish(p, child);
                if (final_score(complete) > final_score(best)) best = std::move(complete);

                long long rank = evaluate(p, child, turn + 1);
                next.push_back({rank, std::move(child)});
            }
        }
        if (next.empty()) break;  // 行き止まり。未完成の状態は出力しない。
        // 同点は生成順。幅を絞るのは、全ての親の子を集めてから。
        std::stable_sort(next.begin(), next.end(),
            [](const Candidate& a, const Candidate& b) { return a.rank > b.rank; });
        beam.clear();
        for (int i = 0; i < width && i < static_cast<int>(next.size()); ++i)
            beam.push_back(std::move(next[i].state));
    }
    return best;
}

// ⑤ 入出力。提出時の標準出力には答えだけ。診断は -DLOCAL で標準エラーへ。
int main() {
    const auto start = Clock::now();
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    Problem p;
    if (!(std::cin >> p.n >> p.capacity)) return 0;
    p.weight.resize(p.n);
    p.value.resize(p.n);
    for (int i = 0; i < p.n; ++i) std::cin >> p.weight[i] >> p.value[i];
    State ans = beam_search(p, WIDTH, start + std::chrono::milliseconds(TIME_MS));
    std::cout << ans.actions << '\n';
#ifdef LOCAL
    std::cerr << "weight=" << ans.weight << " value=" << final_score(ans) << '\n';
#endif
}
