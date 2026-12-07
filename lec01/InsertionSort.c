#include <stdio.h>

void InsertionSort(int n, int L[]);  // 関数の宣言(中身は main の後ろで定義)

int main(void) {
    // 入力: 1行目に要素数 n、2行目に n 個の整数
    int n;
    scanf("%d", &n);

    int L[n];  // 要素数を実行時に決める配列(可変長配列)
    for (int i = 0; i < n; i++) {
        scanf("%d", &L[i]);
    }

    InsertionSort(n, L);

    // ソート結果を空白区切りで出力(末尾に空白を付けない)
    for (int i = 0; i < n; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", L[i]);
    }
    printf("\n");
    return 0;
}

// 挿入ソート(昇順)
// 降順の際は while の条件を L[k] < s に変更
// C では配列を渡すと元の配列が直接書き換わるので、戻り値は不要
void InsertionSort(int n, int L[]) {
    for (int i = 0; i < n; i++) {
        int s = L[i];
        int k = i - 1;  // ソート済み部分(L[0]〜L[i-1])の末尾から比較する

        // s より大きい要素を1つずつ右へずらす
        // k >= 0 を先に判定するので、範囲外の L[-1] にはアクセスしない
        while (k >= 0 && L[k] > s) {
            L[k + 1] = L[k];
            k--;
        }

        // 空いた位置に s を挿入
        L[k + 1] = s;
    }
}
