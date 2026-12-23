# Algorithm

アルゴリズムの講義で使われたアルゴリズムを、Python・JavaScript・C の3言語で実装したリポジトリです。

## ディレクトリ構成

```
.
├── README.md
├── lec01/
│   ├── README.md                               # アルゴリズムの解説
│   ├── GreatestCommonDivisor.{py,js,c}         # 最大公約数
│   ├── InsertionSort.{py,js,c}                 # 挿入ソート
│   ├── PrimeNumber.{py,js,c}                   # 素数の個数
│   └── MaxProfit.{py,js,c}                     # 最大利益
├── lec02/
│   ├── README.md                               # アルゴリズムの解説
│   ├── BubbleSort.{py,js,c}                    # バブルソート
│   ├── SelectionSort.{py,js,c}                 # 選択ソート
│   ├── StableSort.{py,js,c}                    # 安定なソートの判定
│   └── ShellSort.{py,js,c}                     # シェルソート
├── lec03/
│   ├── README.md                               # アルゴリズムの解説
│   ├── Stack.{py,js,c}                         # スタック（逆ポーランド記法の計算）
│   ├── Queue.{py,js,c}                         # キュー（ラウンドロビンスケジューリング）
│   ├── InteractiveList.{py,js,c}               # 双方向連結リスト
│   └── AreaOnTheCrossSectionDiagram.{py,js,c}  # 断面図の面積
├── lec04/
│   ├── README.md                               # アルゴリズムの解説
│   ├── LinearSearch.{py,js,c}                  # 線形探索
│   ├── BinarySearch.{py,js,c}                  # 二分探索
│   ├── Dictionary.{py,js,c}                    # 辞書（ハッシュ表）
│   └── Allocation.{py,js,c}                    # 割り当て（答えの二分探索）
├── lec05/
│   ├── README.md                               # アルゴリズムの解説
│   ├── AllChallenge.{py,js,c}                  # 全探索（数の和を作れるか）
│   ├── MergeSort.{py,js,c}                     # マージソート
│   ├── KochCurve.{py,js,c}                     # コッホ曲線
│   └── MergeCount.{py,js,c}                    # 反転数（マージソートで数える）
└── lec06/
    ├── README.md                               # アルゴリズムの解説
    ├── CountingSort.{py,js,c}                  # 計数ソート
    ├── Partition.{py,js,c}                     # 分割
    ├── QuickSort.{py,js,c}                     # クイックソート（安定かの判定つき）
    └── MinimumCostSort.{py,js,c}               # 最小コストソート
```

## 収録アルゴリズム

### lec01

| アルゴリズム | ファイル名 | 計算量 |
|---|---|---|
| 最大公約数（ユークリッドの互除法） | `GreatestCommonDivisor` | O(log min(x, y)) |
| 挿入ソート（昇順） | `InsertionSort` | 最悪・平均 O(n²)、最良 O(n) |
| 素数の個数（試し割り法） | `PrimeNumber` | 1つの数 x あたり O(√x) |
| 最大利益 | `MaxProfit` | O(n) |

### lec02

| アルゴリズム | ファイル名 | 計算量 |
|---|---|---|
| バブルソート（昇順） | `BubbleSort` | 最悪・平均 O(n²)、最良 O(n) |
| 選択ソート（昇順） | `SelectionSort` | 常に O(n²) |
| 安定なソートの判定（バブルソートと選択ソート） | `StableSort` | ソート O(n²)、判定 O(n⁴) |
| シェルソート（昇順） | `ShellSort` | 最悪 O(n^1.5)（間隔 1, 4, 13, 40, … の場合） |

### lec03

| アルゴリズム | ファイル名 | 計算量 |
|---|---|---|
| スタック（逆ポーランド記法の計算） | `Stack` | O(トークン数) |
| キュー（ラウンドロビンスケジューリング） | `Queue` | O(n + 処理時間の合計 / q) |
| 双方向連結リスト | `InteractiveList` | insert・deleteFirst・deleteLast は O(1)、delete は O(n) |
| 断面図の面積 | `AreaOnTheCrossSectionDiagram` | O(n)（n は文字列の長さ） |

### lec04

| アルゴリズム | ファイル名 | 計算量 |
|---|---|---|
| 線形探索 | `LinearSearch` | O(nq)（n は S の個数、q は T の個数） |
| 二分探索 | `BinarySearch` | O(q log q + q log n)（T の並べ替えを含む） |
| 辞書（ハッシュ表・オープンアドレス法） | `Dictionary` | 1回の命令あたり平均 O(1) |
| 割り当て（トラックの最大積載量の最小値） | `Allocation` | O(n log(荷物の重さの合計)) |

### lec05

| アルゴリズム | ファイル名 | 計算量 |
|---|---|---|
| 全探索（数の和を作れるか） | `AllChallenge` | O(n × 和の最大値 + q) |
| マージソート（昇順） | `MergeSort` | O(n log n) |
| コッホ曲線 | `KochCurve` | O(4^n) |
| 反転数（マージソートで数える） | `MergeCount` | O(n log n) |

### lec06

| アルゴリズム | ファイル名 | 計算量 |
|---|---|---|
| 計数ソート（昇順） | `CountingSort` | O(n + k)（k は値の最大値） |
| 分割 | `Partition` | O(n) |
| クイックソート（昇順、安定かの判定つき） | `QuickSort` | 平均 O(n log n)、最悪 O(n²) |
| 最小コストソート | `MinimumCostSort` | O(n log n) |

各アルゴリズムの解説は、各ディレクトリの README（[lec01](lec01/README.md)、[lec02](lec02/README.md)、[lec03](lec03/README.md)、[lec04](lec04/README.md)、[lec05](lec05/README.md)、[lec06](lec06/README.md)）にあります。

動作確認環境：Python 3.14 / Node.js 26 / Apple clang 21（macOS）

## 注意点

- JavaScript 版は、標準入力を最後（EOF）まで読んでから処理を始めます。パイプを使わずに実行したときは、入力したあとに `Ctrl + D` を押してください。
- JavaScript 版は `/dev/stdin` から読むので、Windows ではそのままでは動きません。
- C 版は値を `int` で扱うので、入力は 10^9 程度までを想定しています。
