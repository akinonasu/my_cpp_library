#include "data_structure/concat_dag.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <sstream>
#include <string>
#include <vector>

int main() {
    std::ostringstream out;
    auto old = std::cerr.rdbuf(out.rdbuf());
    ConcatDag<char> s;
    assert(s.size() == 0);
    s.dump();
    int a = s.singleton('a'), b = s.singleton('b');
    int ab = s.concat(a, b);
    assert(a == 0 && b == 1 && ab == 2);
    assert(s.length(a) == 1 && s.get(a, 0) == 'a');
    assert(s.length(ab) == 2 && s.get(ab, 0) == 'a' && s.get(ab, 1) == 'b');
    s.dump();
    struct Key {
        int x;
    };
    ConcatDag<Key> keys;
    int k = keys.singleton({42});
    assert(keys.get(k, 0).x == 42);
    keys.dump();
    std::cerr.rdbuf(old);
#ifdef LOCAL
    assert(out.str() == "[]\n[0:1=a 1:1=b 2:2=(0,1)]\n[0:1=leaf]\n");
#else
    assert(out.str().empty());
#endif

    // 長さとジャンプ先の開始位置がそれぞれ long を超えるケース。
    constexpr long half = 1L << 62;
    for (int i = 0; i < 61; ++i) {
        a = s.concat(a, a);
        b = s.concat(b, b);
    }
    int block = a;
    a = s.concat(a, a);
    b = s.concat(b, b);
    int root = s.concat(a, b);
    assert(s.length(root) == LONG_MAX);
    assert(s.get(root, half - 1) == 'a' && s.get(root, half) == 'b');
    assert(s.get(root, LONG_MAX - 1) == 'b');
    for (int i = 0; i < 8; ++i) root = s.concat(block, root);
    assert(s.get(root, LONG_MAX - 1) == 'a');

    // 途中で葉も追加しながら分岐し、飽和後も含めて過去の全列を実際に展開して照合。
    std::mt19937 rng(417);
    for (int cap : {1, 2, 3, 7, 8, 13, 31, 32, 33, 100}) {
        ConcatDag<char> dag(cap);
        std::vector<std::string> text;
        for (int i = 0; i < 1000; ++i) {
            int id;
            if (i < 2 || rng() % 20 == 0) {
                char x = char('a' + rng() % 26);
                id = dag.singleton(x);
                text.emplace_back(1, x);
            } else {
                int l = rng() % i, r = rng() % i;
                id = dag.concat(l, r);
                text.push_back((text[l] + text[r]).substr(0, cap));
            }
            assert(id == i && dag.size() == i + 1);
        }
        for (int i = 0; i < dag.size(); ++i) {
            assert(dag.length(i) == long(text[i].size()));
            for (int j = 0; j < dag.length(i); ++j) assert(dag.get(i, j) == text[i][j]);
        }
    }

    // 片側だけに伸ばし続けても、再帰せずに最深部を参照できる。
    ConcatDag<int> chain;
    int x = chain.singleton(0), y = chain.singleton(1);
    for (int i = 1; i <= 50000; ++i) {
        x = chain.concat(y, x);
        assert(chain.get(x, i) == 0 && chain.get(x, i - 1) == 1);
    }
}
