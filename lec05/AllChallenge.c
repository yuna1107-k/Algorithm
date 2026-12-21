#include <stdio.h>
#include <stdbool.h>  // bool, true, false を使うため

#define MAX_N 20       // 数列の長さの上限
#define MAX_Q 200      // 質問の数の上限
#define MAX_SUM 40000  // 和の最大値(要素の上限 2000 × 20 個)

// 作れる和の集合を、bool の配列で表す(can[s] が true なら、和 s を作れる)
// C には Python の set のようなものがないが、和は 0〜MAX_SUM の整数なので、配列の位置で表せる
// 関数の外に置いた配列は、すべて 0(false)で始まる
// static は「このファイルの中だけで使う」という意味。付けないと、macOS の clang では
// 「reducing alignment of section __DATA,__common」という警告が出る(動作には影響しない)
static bool can[MAX_SUM + 1];

void AllChallenge(int n, int A[]);  // 関数の宣言(中身は main の後ろで定義)

int main(void) {
    // 入力: 1行目に数列の長さ n、2行目に数列 A の要素(空白区切り)
    //       3行目に質問の数 q、4行目に作れるか調べたい数 m(空白区切り)
    int n, q;
    int A[MAX_N], M[MAX_Q];
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &A[i]);
    }
    scanf("%d", &q);
    for (int i = 0; i < q; i++) {
        scanf("%d", &M[i]);
    }

    AllChallenge(n, A);

    // 質問ごとに、作れるなら yes、作れないなら no を1行ずつ出力
    // 配列の範囲(0〜MAX_SUM)の外の数は、作れないものとする
    for (int i = 0; i < q; i++) {
        if (0 <= M[i] && M[i] <= MAX_SUM && can[M[i]]) {
            printf("yes\n");
        } else {
            printf("no\n");
        }
    }
    return 0;
}

// 数列 A から要素をいくつか選んで(1つも選ばなくてもよい)足したときに作れる和を、すべて求めて can に記録する
// 各要素について「使う」「使わない」の2通りがあるので、選び方は全部で 2^n 通りある
// ここでは、作れる和の集合 can を、要素 A[i] を1つずつ足しながら広げていく
//   A[i] を使わない: 今までに作れた和 s のまま(can[s] はそのまま)
//   A[i] を使う:     s + A[i](can[s + A[i]] を true にする)
void AllChallenge(int n, int A[]) {
    can[0] = true;  // 何も選ばないときの和 0
    for (int i = 0; i < n; i++) {
        // 大きい和から順に見る
        // 小さい方から見ると、今 true にした can[s + A[i]] を後でまた s として使ってしまい、
        // 同じ A[i] を2回以上足したことになる
        for (int s = MAX_SUM - A[i]; s >= 0; s--) {
            if (can[s]) {
                can[s + A[i]] = true;
            }
        }
    }
}
