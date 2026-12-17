#include <stdio.h>
#include <stdlib.h>   // malloc, free を使うため
#include <stdbool.h>  // bool, true, false を使うため

// 関数の宣言(中身は main の後ろで定義)
bool CanLoad(int n, int w[], int k, int P);
int Allocation(int n, int k, int w[]);

int main(void) {
    // 入力: 1行目に荷物の数 n とトラックの台数 k
    //       続く n 行に、荷物の重さを前から順に1つずつ
    // n は 10^5 程度まで大きくなることがあるので、可変長配列(スタック)ではなく malloc で確保する
    int n, k;
    scanf("%d %d", &n, &k);
    int *w = malloc(sizeof(int) * n);
    if (w == NULL) {
        return 1;  // メモリを確保できなかった
    }
    for (int i = 0; i < n; i++) {
        scanf("%d", &w[i]);
    }

    printf("%d\n", Allocation(n, k, w));

    free(w);
    return 0;
}

// 最大積載量 P のトラック k 台で、荷物 w をすべて積めるかどうか
// 荷物は前から順に、今のトラックに積めるだけ積み、積めなくなったら次のトラックに移る
bool CanLoad(int n, int w[], int k, int P) {
    int trucks = 1;  // 使ったトラックの台数
    int cl = 0;      // 今のトラックに積んだ重さの合計
    for (int i = 0; i < n; i++) {
        if (w[i] > P) {
            // 1つで P を超える荷物は、どのトラックにも積めない
            // (Allocation では P が w の最大値以上なので起きないが、CanLoad だけで使うときのために残す)
            return false;
        }
        if (cl + w[i] <= P) {
            cl += w[i];  // 今のトラックに積める
        } else {
            // 積めないので、次のトラックに移ってそこに積む
            trucks++;
            cl = w[i];
            if (trucks > k) {
                return false;  // k 台では足りない
            }
        }
    }

    return true;
}

// k 台のトラックで荷物をすべて積むのに必要な、最大積載量 P の最小値を求める
// P が大きいほど積みやすいので、ある P で積めるなら、それより大きい P でも必ず積める
// そこで「積める」と「積めない」の境目を、P の範囲を半分ずつに絞る二分探索で探す
int Allocation(int n, int k, int w[]) {
    int left = 0;   // いちばん重い荷物を積めないといけないので、P はこれ以上
    int right = 0;  // 1台にすべて積めるので、P はこれ以下で十分
    for (int i = 0; i < n; i++) {
        if (w[i] > left) {
            left = w[i];
        }
        right += w[i];  // 重さ 10^4 × 10^5 個 = 10^9 までなので int に収まる
    }

    // 答えが left〜right の中にあるように保ちながら、範囲を狭めていく
    while (left < right) {
        // (left + right) / 2 は、left + right が int の上限(約 2.1 × 10^9)を超えると正しく計算できない
        // この問題では 10^9 程度までなので収まるが、あふれない書き方として、差の半分を left に足す
        int mid = left + (right - left) / 2;
        if (CanLoad(n, w, k, mid)) {
            right = mid;     // mid で積めるので、答えは mid 以下
        } else {
            left = mid + 1;  // mid では積めないので、答えは mid より大きい
        }
    }

    return left;  // left == right になったところが答え
}
