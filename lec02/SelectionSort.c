#include <stdio.h>

int SelectionSort(int n, int A[]);  // 関数の宣言(中身は main の後ろで定義)

int main(void) {
    // 入力: 1行目に要素数 n、2行目に n 個の整数
    int n;
    scanf("%d", &n);

    int A[n];  // 要素数を実行時に決める配列(可変長配列)
    for (int i = 0; i < n; i++) {
        scanf("%d", &A[i]);
    }

    int cnt = SelectionSort(n, A);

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

// 選択ソート(昇順)
// 降順の際は if の条件を A[j] > A[minj] に変更
// C では配列を渡すと元の配列が直接書き換わるので、戻り値は交換した回数だけにする
int SelectionSort(int n, int A[]) {
    int cnt = 0;  // 交換した回数

    // 最後の1つは、残りがすべて並んだ時点で正しい位置にあるので n - 1 回でよい
    for (int i = 0; i < n - 1; i++) {
        // 未ソート部分(A[i]〜A[n-1])から最小値の位置 minj を探す
        int minj = i;
        for (int j = i; j < n; j++) {
            if (A[j] < A[minj]) {
                minj = j;
            }
        }

        // 最小値を未ソート部分の先頭 A[i] と交換する
        // すでに先頭が最小値なら交換しない(回数にも数えない)
        // C には同時代入がないので、tmp に退避してから入れ替える
        if (i != minj) {
            int tmp = A[i];
            A[i] = A[minj];
            A[minj] = tmp;
            cnt++;
        }
    }

    return cnt;
}
