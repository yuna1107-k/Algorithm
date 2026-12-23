#include <stdio.h>
#include <stdlib.h>  // malloc, free を使うため

#define K 10000  // 値の最大値

void CountingSort(int A[], int B[], int n);  // 関数の宣言(中身は main の後ろで定義)

int main(void) {
    // 入力: 1行目に要素の数 n、2行目に数列 A の要素(空白区切り、0〜10000 の整数)
    // n は 2 × 10^6 程度まで大きくなることがあるので、可変長配列(スタック)ではなく malloc で確保する
    int n;
    scanf("%d", &n);
    int *A = malloc(sizeof(int) * n);
    int *B = malloc(sizeof(int) * n);
    if (A == NULL || B == NULL) {
        return 1;  // メモリを確保できなかった
    }
    for (int i = 0; i < n; i++) {
        scanf("%d", &A[i]);
    }

    CountingSort(A, B, n);

    // 並べた数列を空白区切りで出力
    for (int i = 0; i < n; i++) {
        if (i > 0) {
            printf(" ");  // 2つ目からは、前に空白を入れる
        }
        printf("%d", B[i]);
    }
    printf("\n");

    free(A);
    free(B);
    return 0;
}

// 計数ソートで、0〜K の整数からなる数列 A(n 個)を小さい順に並べて B に入れる
// 値どうしを比べずに、「各値がいくつあるか」を数えて、それぞれの値を置く位置を決める
void CountingSort(int A[], int B[], int n) {
    int C[K + 1] = {0};  // C[x]: はじめは値 x の個数、あとで「x 以下の値の個数」(= {0} ですべて 0 で始まる)

    // 各値の個数を数える
    for (int j = 0; j < n; j++) {
        C[A[j]]++;
    }

    // 前から足していき、C[x] を「x 以下の値の個数」にする
    // すると、値 x は B[C[x] - 1] から前に向かって置いていけばよいことになる
    for (int i = 1; i <= K; i++) {
        C[i] += C[i - 1];
    }

    // A を後ろから見て、値 x を B[C[x] - 1] に置き、C[x] を1減らす
    // 後ろから置くので、同じ値どうしは元の順番のまま並ぶ(安定)
    for (int j = n - 1; j >= 0; j--) {
        int x = A[j];
        C[x]--;
        B[C[x]] = x;
    }
}
