# 文字グリッド

[トップ](../README.md) · [ヘッダ・機能一覧](library-index.md#section-grid-tiling)

グリッド上の探索や累積和は [格子グラフ](grid-graph.md) にあります。

<details>
<summary>このページの使用例</summary>

- [小さな盤面にピースを敷き詰める](#example-grid-tiling)
- [回転・切り出し・衝突を確認して配置](#example-grid-tiling-2)

</details>

<a name="example-grid-tiling"></a>

## 小さな盤面にピースを敷き詰める
盤面の `.` を全ピースで過不足なく埋めます。ピース側の `.` は透明です。既定では回転・反転を両方許します。探索時間は最悪でピース数に対して階乗的に増えます。

```cpp
#include "grid_graph/rectangle/grid_tiling.hpp"
#include <cassert>
#include <vector>

int main() {
    StringGrid board{"..#", "..."};
    std::vector<StringGrid> pieces{{"##"}, {"###"}};
    TilingOptions opt{.allow_flip = false};  // 回転だけ許す
    assert(board.can_tile(pieces, opt));

    auto [ok, ans] = board.solve_tiling(pieces, opt);
    if (ok) ans.print();  // AA# と BBB の 2 行

    // ピース番号で取得する場合。障害物は -1。
    auto [found, id] = board.solve_tiling_ids(pieces, opt);
    assert(found && id[0][0] == 0 && id[0][2] == -1 && id[1][0] == 1);

    // 同じピースを必要な個数だけ使う場合
    auto [filled, result] = StringGrid(2, 3).tile_with_single_piece({"##"});
    assert(filled && result.count('.') == 0);
}
```

<a name="example-grid-tiling-2"></a>

## 回転・切り出し・衝突を確認して配置
```cpp
#include "grid_graph/rectangle/grid_tiling.hpp"
#include <cassert>

int main() {
    StringGrid board{"...", ".#."};
    StringGrid piece{".XX.", "...."};
    auto vertical = piece.trim().rotate(-1);  // 余白を除いて反時計回りに 90 度
    if (board.can_place(0, 0, vertical)) board.place(0, 0, vertical);
    assert(!board.place(0, 1, vertical));  // 障害物に重なるので変更しない
    auto left = board.subgrid(0, 0, 2, 1);  // 行 [0, 2)、列 [0, 1)
    assert(left == vertical);
    board.dump();  // -DLOCAL で標準エラーに出力
}
```
