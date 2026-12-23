#include <stdio.h>
#include <stdlib.h>  // malloc, free を使うため

int Partition(int A[], int p, int r);  // 関数の宣言(中身は main の後ろで定義)

int main(void) {
    // 入力: 1行目に要素の数 n、2行目に数列 A の要素(空白区切り)
    // n は 10^5 程度まで大きくなることがあるので、可変長配列(スタック)ではなく malloc で確保する
    int n;
    scanf("%d", &n);
    int *A = malloc(sizeof(int) * n);
    if (A == NULL) {
        return 1;  // メモリを確保できなかった
    }
    for (int i = 0; i < n; i++) {
        scanf("%d", &A[i]);
    }

    int q = Partition(A, 0, n - 1);

    // 分けたあとの数列を空白区切りで出力する。基準 x(位置 q)だけは [ ] で囲む
    for (int i = 0; i < n; i++) {
        if (i > 0) {
            printf(" ");  // 2つ目からは、前に空白を入れる
        }
        if (i == q) {
            printf("[%d]", A[i]);
        } else {
            printf("%d", A[i]);
        }
    }
    printf("\n");

    free(A);
    return 0;
}

// A[p]〜A[r] を、末尾の A[r](基準 x)以下のグループと、x より大きいグループに分け、
// その間に x を置く。x を置いた位置を返す
// 並べ替えたあとは A[p]〜A[q-1] ≤ x = A[q] < A[q+1]〜A[r] になる(q は返す位置)
int Partition(int A[], int p, int r) {
    int x = A[r];   // 基準の値
    int i = p - 1;  // x 以下のグループの最後の位置(A[p]〜A[i] が x 以下)
    int tmp;        // 交換に使う一時的な変数

    // A[j] を前から1つずつ見て、x 以下なら x 以下のグループの後ろ(A[i+1])と交換して、グループを1つ伸ばす
    // x より大きいときは何もしない(A[i+1]〜A[j] が x より大きいグループになる)
    for (int j = p; j < r; j++) {
        if (A[j] <= x) {
            i++;
            tmp = A[i];
            A[i] = A[j];
            A[j] = tmp;
        }
    }

    // x を、2つのグループの間(x より大きいグループの先頭 A[i+1])と交換する
    tmp = A[i + 1];
    A[i + 1] = A[r];
    A[r] = tmp;

    return i + 1;
}
