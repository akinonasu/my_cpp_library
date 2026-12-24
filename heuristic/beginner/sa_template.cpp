// 焼き鈍しの練習：重りを箱0/1に分け、2箱の合計の差を小さくする。
// 入力: N、続いて重みN個 (0<=N<=2000, 0<=重み<=10^6)。出力: 箱番号N個を空白区切り。
// g++ -std=c++23 -O2 sa_template.cpp -o sa  (再現テスト: -DSA_STEPS=1000 を追加)
// 生成AIで事前作成。本番提出時の出典URL: 【開始前に公開したこのコードのURLに置換】
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

using namespace std;
using Clock = chrono::steady_clock;
using Score = long long;

// 変更① 状態と、必ず合法な初期解。
struct State { vector<int> box; };
State initial_state(int n) { return {vector<int>(n, 0)}; }

// 変更② 「大きいほどよい」点数。最小化したい量は負にする。
Score score(const State& s, const vector<int>& w) {
    Score sum[2] = {0, 0};
    for (int i = 0; i < int(w.size()); ++i) sum[s.box[i]] += w[i];
    return -abs(sum[0] - sum[1]);
}

// 変更③ 近傍 = 今の解を少しだけ変えた解。ここでは1個だけ箱を移す。
// Moveには「元に戻すのに必要な情報」を持たせる。
struct Move { int i; };
Move choose_move(const State& s, mt19937& rng) {
    return {uniform_int_distribution<int>(0, int(s.box.size()) - 1)(rng)};
}
void apply(State& s, Move m) { s.box[m.i] ^= 1; }
void undo(State& s, Move m) { s.box[m.i] ^= 1; }  // もう一度反転すると元どおり。

// ここから探索本体。最初はループを書き換えなくてよい。
State anneal(const vector<int>& w, [[maybe_unused]] Clock::time_point start) {
    State cur = initial_state(int(w.size())), best = cur;
    Score cur_score = score(cur, w), best_score = cur_score;
    if (w.empty()) return best;  // 合法な手がないなら終了。

    mt19937 rng(12345);
    uniform_real_distribution<double> unit(0.0, 1.0);
    // 調整: 初期温度は「1手で悪くなる点数」の桁に合わせる。これは重りの例の目安。
    const double t0 = max(1.0, 2.0 * accumulate(w.begin(), w.end(), 0LL) / w.size());
    const double t1 = 0.1;  // 終盤は悪化をほとんど受け入れない。必ず 0 < t1 <= t0。

    for (long long step = 0; ; ++step) {
#ifdef SA_STEPS
        // 練習用：固定回数＋固定seed。同じビルド・入力なら結果を再現しやすい。
        constexpr long long steps = SA_STEPS;
        if (step >= steps) break;
        double progress = double(step) / max(1LL, steps - 1);
#else
        constexpr double budget_ms = 200.0;  // 練習値。本番は問題のTLより短く設定！
        double elapsed = chrono::duration<double, milli>(Clock::now() - start).count();
        if (elapsed >= budget_ms) break;
        double progress = elapsed / budget_ms;
#endif
        double temp = t0 * pow(t1 / t0, progress);
        Move m = choose_move(cur, rng);  // この例では必ず合法。
        apply(cur, m);
        Score next_score = score(cur, w);  // 初版は毎回全計算。高速化は後回し。
        double delta = double(next_score) - double(cur_score);
        if (next_score >= cur_score || unit(rng) < exp(delta / temp)) {
            cur_score = next_score;  // 受理：悪くても、ときどき進む。
            if (cur_score > best_score) {
                best = cur;
                best_score = cur_score;
            }
        } else {
            undo(cur, m);  // 不採用：状態を戻す。cur_score は元のまま。
        }
    }
#ifdef LOCAL
    cerr << "best_score = " << best_score << '\n';  // 提出の標準出力には混ぜない。
#endif
    return best;  // 最後の cur ではなく、途中で見つけた最良の「合法な解」。
}

int main() {
    auto start = Clock::now();  // 入力などに使う時間も予算に含める。
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 変更④ 問題の入出力。点数でなく、問題が要求する解を書く。
    int n;
    if (!(cin >> n)) return 0;
    vector<int> w(n);
    for (int& x : w) cin >> x;
    State ans = anneal(w, start);
    for (int i = 0; i < n; ++i) cout << (i == 0 ? "" : " ") << ans.box[i];
    cout << '\n';
}
