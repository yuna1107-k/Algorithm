#include <stdio.h>
#include <stdlib.h>  // malloc, free を使うため

#define MAX 500000         // 要素の数の上限
#define INFTY 1000000001   // 番兵(入力の値の上限 10^9 より大きい数。int に収まる)

// Merge で左半分・右半分をコピーしておく配列(半分 + 番兵の分だけあればよい)
// Merge を呼ぶたびに確保し直すと遅いので、関数の外に1つだけ用意して使い回す
int L[MAX / 2 + 2];
int R[MAX / 2 + 2];
int count = 0;  // Merge で比べた回数の合計(n log n 程度、約 10^7 なので int に収まる)

// 関数の宣言(中身は main の後ろで定義)
void Merge(int A[], int left, int mid, int right);
void MergeSort(int A[], int left, int right);

int main(void) {
    // 入力: 1行目に要素の数 n、2行目に数列 S の要素(空白区切り)
    // n は 5 × 10^5 程度まで大きくなることがあるので、可変長配列(スタック)ではなく malloc で確保する
    int n;
    scanf("%d", &n);
    int *S = malloc(sizeof(int) * n);
    if (S == NULL) {
        return 1;  // メモリを確保できなかった
    }
    for (int i = 0; i < n; i++) {
        scanf("%d", &S[i]);
    }

    MergeSort(S, 0, n);

    // 1行目に並べた数列(空白区切り)、2行目に Merge で比べた回数を出力
    for (int i = 0; i < n; i++) {
        if (i > 0) {
            printf(" ");  // 2つ目からは、前に空白を入れる
        }
        printf("%d", S[i]);
    }
    printf("\n");
    printf("%d\n", count);

    free(S);
    return 0;
}

// 並んでいる A[left]〜A[mid-1] と A[mid]〜A[right-1] を合わせて、A[left]〜A[right-1] を小さい順に並べる
void Merge(int A[], int left, int mid, int right) {
    int n1 = mid - left;   // 左半分の要素の数
    int n2 = right - mid;  // 右半分の要素の数

    // 左半分を L、右半分を R にコピーし、それぞれの末尾に番兵 INFTY を置く
    // 番兵はどの値よりも大きいので、片方を使い切ると、残りはもう片方から選ばれる
    // (「使い切ったか」を毎回調べなくてよい)
    for (int i = 0; i < n1; i++) {
        L[i] = A[left + i];
    }
    for (int i = 0; i < n2; i++) {
        R[i] = A[mid + i];
    }
    L[n1] = INFTY;
    R[n2] = INFTY;

    // L と R の先頭どうしを比べて、小さい方を A に戻していく
    int i = 0;
    int j = 0;
    for (int k = left; k < right; k++) {
        count++;
        if (L[i] <= R[j]) {  // 同じ値なら L を先に取るので、同じ値どうしの順番は変わらない(安定)
            A[k] = L[i];
            i++;
        } else {
            A[k] = R[j];
            j++;
        }
    }
}

// A[left]〜A[right-1] をマージソートで小さい順に並べる
// 半分に分けて、それぞれを(MergeSort 自身を呼び出して)並べてから、Merge で1つに合わせる
void MergeSort(int A[], int left, int right) {
    if (left + 1 < right) {  // 要素が2つ以上のときだけ分ける(1つなら、すでに並んでいる)
        int mid = (left + right) / 2;
        MergeSort(A, left, mid);
        MergeSort(A, mid, right);
        Merge(A, left, mid, right);
    }
}
