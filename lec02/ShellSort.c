#include <stdio.h>
#include <stdlib.h>  // malloc, free を使うため

// 関数の宣言(中身は main の後ろで定義)
void InsertionSort(int n, int A[], int g, int *cnt);
int ShellSort(int n, int A[], int G[], int *cnt);

int main(void) {
    // 入力: 1行目に要素数 n、続く n 行に1つずつ整数
    int n;
    scanf("%d", &n);

    // n は 10^6 程度まで大きくなることがあるので、可変長配列(スタック)ではなく
    // malloc でヒープに確保する(スタックは数 MB しかなく、あふれると落ちるため)
    int *A = malloc(sizeof(int) * n);
    if (A == NULL) {
        return 1;  // メモリを確保できなかった
    }
    for (int i = 0; i < n; i++) {
        scanf("%d", &A[i]);
    }

    // 間隔は 1, 4, 13, 40, ... と約3倍ずつ増えるので、int の範囲なら 20 個以下で足りる
    int G[32];
    int cnt = 0;
    int m = ShellSort(n, A, G, &cnt);  // &cnt で cnt の場所(アドレス)を渡す

    // 間隔の個数 m、間隔の列 G(空白区切り)、移動回数 cnt、ソート結果(1行に1つ)の順に出力
    printf("%d\n", m);
    for (int i = 0; i < m; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", G[i]);
    }
    printf("\n");
    printf("%d\n", cnt);
    for (int i = 0; i < n; i++) {
        printf("%d\n", A[i]);
    }

    free(A);  // malloc で確保したメモリを解放する
    return 0;
}

// 間隔 g の挿入ソート
// A[i], A[i+g], A[i+2g], ... という g おきの列を、それぞれ挿入ソートする
// 要素を後ろへずらすたびに *cnt を1増やす
// C は戻り値を1つしか返せないので、cnt はポインタで受け取り、呼び出し元の変数を直接書き換える
void InsertionSort(int n, int A[], int g, int *cnt) {
    for (int i = g; i < n; i++) {
        int v = A[i];
        int j = i - g;  // 同じ列のソート済み部分(i から g ずつ前)の末尾から比較する

        // v より大きい要素を g 個先へずらす
        while (j >= 0 && A[j] > v) {
            A[j + g] = A[j];
            j -= g;
            (*cnt)++;  // *cnt でポインタの指す先(呼び出し元の cnt)を1増やす
        }

        // 空いた位置に v を挿入
        A[j + g] = v;
    }
}

// シェルソート(昇順)
// 間隔 g を大きい方から順に変えながら InsertionSort をくり返す
// 間隔の列を G に入れ、移動回数を *cnt に足し、間隔の個数 m を返す
int ShellSort(int n, int A[], int G[], int *cnt) {
    // 間隔の列 G を 1, 4, 13, 40, ... (h = 3h + 1) で、n 以下の範囲で作る
    int m = 0;
    for (int h = 1; h <= n; h = 3 * h + 1) {
        G[m] = h;
        m++;
    }

    // 大きい間隔から使うので逆順にする(最後は g = 1 のふつうの挿入ソートになる)
    // C には reverse がないので、両端から順に入れ替える
    for (int i = 0; i < m / 2; i++) {
        int tmp = G[i];
        G[i] = G[m - 1 - i];
        G[m - 1 - i] = tmp;
    }

    for (int i = 0; i < m; i++) {
        InsertionSort(n, A, G[i], cnt);  // cnt はすでにポインタなので、そのまま渡す
    }

    return m;
}
