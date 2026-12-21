#include <stdio.h>
#include <stdlib.h>  // malloc, free を使うため

// 合わせた結果を一時的に入れておく作業用の配列(main で n 個分を確保する)
int *tmp;

long long MergeCount(int A[], int left, int right);  // 関数の宣言(中身は main の後ろで定義)

int main(void) {
    // 入力: 1行目に要素の数 n、2行目に数列 A の要素(空白区切り、互いに異なる)
    // n は 2 × 10^5 程度まで大きくなることがあるので、可変長配列(スタック)ではなく malloc で確保する
    int n;
    scanf("%d", &n);
    int *A = malloc(sizeof(int) * n);
    tmp = malloc(sizeof(int) * n);
    if (A == NULL || tmp == NULL) {
        return 1;  // メモリを確保できなかった
    }
    for (int i = 0; i < n; i++) {
        scanf("%d", &A[i]);
    }

    // 反転数は最大で n(n-1)/2 ≈ 2 × 10^10 になり int に収まらないので、long long で受け取る
    printf("%lld\n", MergeCount(A, 0, n));

    free(A);
    free(tmp);
    return 0;
}

// A[left]〜A[right-1] の反転数(i < j なのに A[i] > A[j] になっている組の数)を、マージソートをしながら数える
// A[left]〜A[right-1] は小さい順に並べ替えられる
// Python 版・JavaScript 版は前半・後半をコピーして新しい配列を返すが、
// C 版は配列を作り直さずに、範囲 left〜right-1 を指定して A の中で並べ替える
long long MergeCount(int A[], int left, int right) {
    if (right - left <= 1) {
        return 0;  // 1つ以下なら、並んでいて反転もない
    }

    // 前半 A[left]〜A[mid-1] と後半 A[mid]〜A[right-1] に分け、
    // それぞれを並べながら、それぞれの中にある反転数を数える
    int mid = (left + right) / 2;
    long long inv = MergeCount(A, left, mid) + MergeCount(A, mid, right);

    // あとは「前半から1つ、後半から1つ」選んだ組の反転数を、合わせながら数える
    // 合わせた結果は tmp[left]〜tmp[right-1] に入れていく
    int i = left;  // 前半で次に見る位置
    int j = mid;   // 後半で次に見る位置
    int k = left;  // tmp で次に入れる位置
    while (i < mid && j < right) {
        if (A[i] <= A[j]) {
            tmp[k] = A[i];
            i++;
        } else {
            // A[j] の方が小さいので先に取る
            // このとき前半に残っている A[i]〜A[mid-1] は、どれも A[j] より大きく、
            // 元の数列では A[j] より前にあったので、mid - i 個の反転がある
            tmp[k] = A[j];
            inv += mid - i;
            j++;
        }
        k++;
    }

    // どちらかが残っていたら、そのまま後ろにつなげる(残りはもう並んでいる)
    while (i < mid) {
        tmp[k] = A[i];
        i++;
        k++;
    }
    while (j < right) {
        tmp[k] = A[j];
        j++;
        k++;
    }

    // 合わせた結果を A に書き戻す
    for (k = left; k < right; k++) {
        A[k] = tmp[k];
    }

    return inv;
}
