#pragma once

#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

// 計算結果がコンパイラの最適化で削除されるのを防ぐ
// 計算量: 時間 O(1), 空間 O(1)
template <class T>
void do_not_optimize(const T& val) {
    if constexpr ((std::is_integral_v<T> || std::is_pointer_v<T>) && sizeof(T) <= 8) {
        asm volatile("" : : "r"(val) : "memory");
    } else {
        const void* p = &val;
        asm volatile("" : : "r"(p) : "memory");
    }
}

// メモリ全体に対する最適化バリアを張る
// 計算量: 時間 O(1), 空間 O(1)
inline void clobber() {
    asm volatile("" : : : "memory");
}

namespace internal {

inline std::string format_ns(long double ns) {
    std::ostringstream oss;
    oss << std::fixed;
    if (ns < 1000.0L) {
        oss << std::setprecision(1) << ns << " ns";
    } else if (ns < 1'000'000.0L) {
        oss << std::setprecision(2) << (ns / 1000.0L) << " us";
    } else if (ns < 1'000'000'000.0L) {
        oss << std::setprecision(2) << (ns / 1'000'000.0L) << " ms";
    } else {
        oss << std::setprecision(3) << (ns / 1'000'000'000.0L) << " s";
    }
    return oss.str();
}

template <class F>
void call_and_keep(F& f) {
    if constexpr (std::is_void_v<decltype(f())>) {
        f();
        clobber();
    } else {
        decltype(auto) res = f();
        do_not_optimize(res);
    }
}

}  // namespace internal

// 経過時間計測用タイマー
// 計算量: 各操作 時間 O(1), 空間 O(1)
struct Timer {
    Timer() { reset(); }

    void reset() { start_ = std::chrono::steady_clock::now(); }

    long elapsed_ns() const {
        auto end = std::chrono::steady_clock::now();
        return static_cast<long>(std::chrono::duration_cast<std::chrono::nanoseconds>(end - start_).count());
    }

    long double elapsed_us() const { return static_cast<long double>(elapsed_ns()) / 1000.0L; }

    long double elapsed_ms() const { return static_cast<long double>(elapsed_ns()) / 1'000'000.0L; }

    long double elapsed_sec() const { return static_cast<long double>(elapsed_ns()) / 1'000'000'000.0L; }

    void dump() const {
#ifdef LOCAL
        std::cerr << "[Timer] " << internal::format_ns(static_cast<long double>(elapsed_ns())) << "\n";
#endif
    }

   private:
    std::chrono::steady_clock::time_point start_;
};

// スコープの生存期間を自動計測して std::cerr に出力するタイマー
// 計算量: 各操作 時間 O(1), 空間 O(1)
struct ScopeTimer {
    ScopeTimer(const std::string& name = "scope") : name_(name) {}

    ScopeTimer(const ScopeTimer&) = delete;
    ScopeTimer& operator=(const ScopeTimer&) = delete;

    ~ScopeTimer() {
        std::cerr << "[ScopeTimer: " << name_ << "] " << internal::format_ns(static_cast<long double>(timer_.elapsed_ns())) << "\n";
    }

    void dump() const {
#ifdef LOCAL
        std::cerr << "[ScopeTimer: " << name_ << " (running)] " << internal::format_ns(static_cast<long double>(timer_.elapsed_ns()))
                  << "\n";
#endif
    }

   private:
    std::string name_;
    Timer timer_;
};

// ベンチマーク1ケース分の統計結果
struct BenchResult {
    std::string name;
    long trials = 0;
    long iters_per_trial = 1;
    long double min_ns = 0.0L;
    long double med_ns = 0.0L;
    long double avg_ns = 0.0L;
    long double max_ns = 0.0L;
    long double total_ms = 0.0L;
};

namespace internal {

inline BenchResult make_result(const std::string& name, std::vector<long double>& samples, long iters_per_trial, long double total_ns) {
    long n = std::ssize(samples);
    assert(n > 0);
    std::sort(samples.begin(), samples.end());
    long double sum = 0.0L;
    for (long double x : samples)
        sum += x;
    long double med = (n % 2 == 1) ? samples[n / 2] : (samples[n / 2 - 1] + samples[n / 2]) / 2.0L;
    return BenchResult{
        name, n, iters_per_trial, samples.front(), med, sum / static_cast<long double>(n), samples.back(), total_ns / 1'000'000.0L,
    };
}

}  // namespace internal

// 複数アルゴリズムの計測・比較を行うベンチマーククラス
// 計算量: run は関数呼び出し O(trials + warmup) 回 + 統計処理 O(trials log trials), 空間 O(trials)
struct Benchmark {
    Benchmark(const std::string& title = "") : title_(title) {}

    // 指定回数実行して計測する
    // 事前条件: trials > 0, warmup >= 0
    template <class F>
    void run(const std::string& name, F f, long trials = 10, long warmup = 2) {
        assert(trials > 0);
        assert(warmup >= 0);

        for (long i = 0; i < warmup; ++i) {
            internal::call_and_keep(f);
        }

        std::vector<long double> samples(trials);
        long double total_ns = 0.0L;
        for (long i = 0; i < trials; ++i) {
            Timer t;
            internal::call_and_keep(f);
            long double ns = static_cast<long double>(t.elapsed_ns());
            samples[i] = ns;
            total_ns += ns;
        }
        results_.push_back(internal::make_result(name, samples, 1, total_ns));
    }

    // 各試行の前に setup() を計測外で実行し、その戻り値を f に渡して計測する
    // 事前条件: trials > 0, warmup >= 0
    template <class Setup, class F>
    void run_with_setup(const std::string& name, Setup setup, F f, long trials = 10, long warmup = 2) {
        assert(trials > 0);
        assert(warmup >= 0);

        auto exec_once = [&](auto& state) {
            if constexpr (std::is_void_v<decltype(f(state))>) {
                f(state);
                do_not_optimize(state);
            } else {
                decltype(auto) res = f(state);
                do_not_optimize(res);
            }
        };

        for (long i = 0; i < warmup; ++i) {
            decltype(auto) state = setup();
            exec_once(state);
        }

        std::vector<long double> samples(trials);
        long double total_ns = 0.0L;
        for (long i = 0; i < trials; ++i) {
            decltype(auto) state = setup();
            Timer t;
            exec_once(state);
            long double ns = static_cast<long double>(t.elapsed_ns());
            samples[i] = ns;
            total_ns += ns;
        }
        results_.push_back(internal::make_result(name, samples, 1, total_ns));
    }

    // 高速な関数向けに1試行あたりの反復回数を自動調整して計測する
    // 事前条件: min_ms > 0, trials > 0
    template <class F>
    void run_auto(const std::string& name, F f, long min_ms = 50, long trials = 10) {
        assert(min_ms > 0);
        assert(trials > 0);

        long double target_per_trial_ns =
            std::max(100'000.0L, static_cast<long double>(min_ms) * 1'000'000.0L / static_cast<long double>(trials));

        long iters = 1;
        while (iters < (1L << 30)) {
            Timer t;
            for (long i = 0; i < iters; ++i) {
                internal::call_and_keep(f);
            }
            long double elapsed = static_cast<long double>(t.elapsed_ns());
            if (elapsed >= target_per_trial_ns) break;
            iters *= 2;
        }

        std::vector<long double> samples(trials);
        long double total_ns = 0.0L;
        for (long i = 0; i < trials; ++i) {
            Timer t;
            for (long j = 0; j < iters; ++j) {
                internal::call_and_keep(f);
            }
            long double ns = static_cast<long double>(t.elapsed_ns());
            samples[i] = ns / static_cast<long double>(iters);
            total_ns += ns;
        }
        results_.push_back(internal::make_result(name, samples, iters, total_ns));
    }

    void clear() { results_.clear(); }

    const std::vector<BenchResult>& results() const { return results_; }

    void report(std::ostream& os = std::cerr) const {
        auto flags = os.flags();
        auto prec = os.precision();

        os << "=== Benchmark";
        if (!title_.empty()) os << ": " << title_;
        os << " ===\n";

        if (results_.empty()) {
            os << "(no results)\n\n";
            os.flags(flags);
            os.precision(prec);
            return;
        }

        long name_w = 4;
        for (const auto& r : results_) {
            name_w = std::max(name_w, std::ssize(r.name));
        }
        int nw = static_cast<int>(name_w);

        os << std::left << std::setw(nw) << "name" << " | " << std::right << std::setw(6) << "trials" << " | " << std::setw(8) << "iters"
           << " | " << std::setw(11) << "min" << " | " << std::setw(11) << "med" << " | " << std::setw(11) << "avg" << " | "
           << std::setw(11) << "max" << " | " << std::setw(8) << "ratio" << "\n";

        long line_len = name_w + 3 + 6 + 3 + 8 + 3 + 11 + 3 + 11 + 3 + 11 + 3 + 11 + 3 + 8;
        os << std::string(static_cast<std::size_t>(line_len), '-') << "\n";

        long double base_med = results_[0].med_ns;
        for (const auto& r : results_) {
            long double ratio = (base_med > 0.0L) ? (r.med_ns / base_med) : 0.0L;
            os << std::left << std::setw(nw) << r.name << " | " << std::right << std::setw(6) << r.trials << " | " << std::setw(8)
               << r.iters_per_trial << " | " << std::setw(11) << internal::format_ns(r.min_ns) << " | " << std::setw(11)
               << internal::format_ns(r.med_ns) << " | " << std::setw(11) << internal::format_ns(r.avg_ns) << " | " << std::setw(11)
               << internal::format_ns(r.max_ns) << " | " << std::setw(7) << std::fixed << std::setprecision(2) << ratio << "x\n";
        }
        os << "\n";

        os.flags(flags);
        os.precision(prec);
    }

    void dump() const {
#ifdef LOCAL
        report(std::cerr);
#endif
    }

   private:
    std::string title_;
    std::vector<BenchResult> results_;
};

// 単発ベンチマーク用ヘルパー関数
template <class F>
BenchResult bench(const std::string& name, F f, long trials = 10, long warmup = 2) {
    Benchmark bm;
    bm.run(name, f, trials, warmup);
    bm.report();
    return bm.results()[0];
}

template <class Setup, class F>
BenchResult bench_with_setup(const std::string& name, Setup setup, F f, long trials = 10, long warmup = 2) {
    Benchmark bm;
    bm.run_with_setup(name, setup, f, trials, warmup);
    bm.report();
    return bm.results()[0];
}

template <class F>
BenchResult bench_auto(const std::string& name, F f, long min_ms = 50, long trials = 10) {
    Benchmark bm;
    bm.run_auto(name, f, min_ms, trials);
    bm.report();
    return bm.results()[0];
}
