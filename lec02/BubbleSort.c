#include <stdio.h>
#include <stdbool.h>  // bool, true, false を使うため

int BubbleSort(int n, int A[]);  // 関数の宣言(中身は main の後ろで定義)

int main(void) {
    // 入力: 1行目に要素数 n、2行目に n 個の整数
    int n;
    scanf("%d", &n);

    int A[n];  // 要素数を実行時に決める配列(可変長配列)
    for (int i = 0; i < n; i++) {
        scanf("%d", &A[i]);
    }

    int cnt = BubbleSort(n, A);

    // 1行目にソート結果を空白区切りで出力(末尾に空白を付けない)
    for (int i = 0; i < n; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", A[i]);
    }
    printf("\n");

    // 2行目に交換した回数を出力
    printf("%d\n", cnt);
    return 0;
}

// バブルソート(昇順)
// 降順の際は if の条件を A[i] > A[i - 1] に変更
// C では配列を渡すと元の配列が直接書き換わるので、戻り値は交換した回数だけにする
int BubbleSort(int n, int A[]) {
    int cnt = 0;       // 交換した回数
    bool flag = true;  // 直前の1周で交換が起きたかどうか

    // 1周しても交換が起きなくなったら、すべて並んでいるので終了
    while (flag) {
        flag = false;
        for (int i = 1; i < n; i++) {
            // 隣どうしを比べて、順番が逆なら交換する
            // C には同時代入がないので、tmp に退避してから入れ替える
            if (A[i] < A[i - 1]) {
                int tmp = A[i];
                A[i] = A[i - 1];
                A[i - 1] = tmp;
                cnt++;
                flag = true;
            }
        }
    }

    return cnt;
}
