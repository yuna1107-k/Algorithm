#include <stdio.h>
#include <stdlib.h>   // qsort を使うため
#include <stdbool.h>  // bool, true, false を使うため

#define MAX_N 1000   // 荷物の数の上限
#define MAX_W 10000  // 荷物の重さの上限

// 関数の宣言(中身は main の後ろで定義)
int Compare(const void *a, const void *b);
int MinimumCostSort(int n, int w[]);

int main(void) {
    // 入力: 1行目に荷物の数 n、2行目に荷物の重さ w(空白区切り、互いに異なる)
    int n;
    int w[MAX_N];
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &w[i]);
    }

    // コストは多くても 2 × 10^7 程度(重さの合計 10^7 の2倍まで)なので int に収まる
    printf("%d\n", MinimumCostSort(n, w));
    return 0;
}

// qsort に渡す比較関数(int を小さい順に並べる)
// a が前なら負の数、b が前なら正の数、同じなら 0 を返す
int Compare(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

// 2つの荷物を交換するたびに、その2つの重さの合計がコストとしてかかるとき、
// 荷物 w(重さは互いに異なる)を軽い順に並べるのにかかるコストの最小値を求める
//
// 各荷物について「今の位置 → 並べたあとに行くべき位置」をたどると、いくつかの輪(サイクル)に分かれる
// 輪ごとに、次の2つのやり方のうち安い方を選んで、その合計が答え
//   1. 輪の中でいちばん軽い荷物を使って、ほかの荷物を1つずつ正しい位置へ動かす
//   2. 全体でいちばん軽い荷物を輪の中に借りてきて、それを使って動かし、最後に元へ戻す
int MinimumCostSort(int n, int w[]) {
    // 並べたあとの順番(w をコピーしてから、qsort で並べ替える)
    int sw[MAX_N];
    for (int i = 0; i < n; i++) {
        sw[i] = w[i];
    }
    qsort(sw, n, sizeof(int), Compare);

    // pos[v]: 重さ v の荷物が、並べたあとに行くべき位置
    // 重さは 0〜MAX_W の整数なので、Python の dict の代わりに配列の位置で表せる
    int pos[MAX_W + 1];
    for (int i = 0; i < n; i++) {
        pos[sw[i]] = i;
    }

    bool vi[MAX_N] = {false};  // vi[i]: 位置 i をもう輪に入れたか(= {false} ですべて false で始まる)
    int gm = sw[0];            // 全体でいちばん軽い荷物の重さ
    int tc = 0;                // コストの合計

    for (int i = 0; i < n; i++) {
        if (vi[i] || pos[w[i]] == i) {
            continue;  // もう調べた輪にある、または最初から正しい位置にある(動かさなくてよい)
        }

        int cl = 0;          // 輪の長さ(荷物の数)
        int cs = 0;          // 輪の中の荷物の重さの合計
        int cm = MAX_W + 1;  // 輪の中でいちばん軽い荷物の重さ(最初はどの重さよりも大きくしておく)
        int cr = i;          // 今見ている位置

        // 位置 i から、行くべき位置をたどって輪を1周する
        while (!vi[cr]) {
            vi[cr] = true;
            int vl = w[cr];  // 今の位置にある荷物の重さ
            cl++;
            cs += vl;

            if (vl < cm) {
                cm = vl;
            }

            cr = pos[vl];  // この荷物が行くべき位置へ進む
        }

        // 1. 輪の中でいちばん軽い荷物 cm を、ほかの cl - 1 個とそれぞれ1回ずつ交換する
        //    コスト: (cs - cm) + cm × (cl - 1) = cs + (cl - 2) × cm
        int c1 = cs + (cl - 2) * cm;
        // 2. 全体でいちばん軽い gm を cm と交換して輪に入れ、ほかの cl - 1 個と交換し、最後に cm と交換して戻す
        //    コスト: (cs - cm) + gm × (cl - 1) + 2 × (cm + gm) = cs + cm + (cl + 1) × gm
        int c2 = cs + cm + (cl + 1) * gm;
        tc += (c1 < c2) ? c1 : c2;  // 小さい方を足す
    }

    return tc;
}
