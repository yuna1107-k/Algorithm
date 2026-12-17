#include <stdio.h>
#include <stdlib.h>  // malloc, free を使うため

int LinearSearch(int n, int S[], int q, int T[]);  // 関数の宣言(中身は main の後ろで定義)

int main(void) {
    // 入力: 1行目に S の個数 n、2行目に S の要素(空白区切り)
    //       3行目に T の個数 q、4行目に T の要素(空白区切り、互いに異なる)
    int n, q;
    scanf("%d", &n);
    int *S = malloc(sizeof(int) * n);
    if (S == NULL) {
        return 1;  // メモリを確保できなかった
    }
    for (int i = 0; i < n; i++) {
        scanf("%d", &S[i]);
    }

    scanf("%d", &q);
    int *T = malloc(sizeof(int) * q);
    if (T == NULL) {
        free(S);
        return 1;
    }
    for (int i = 0; i < q; i++) {
        scanf("%d", &T[i]);
    }

    printf("%d\n", LinearSearch(n, S, q, T));

    free(S);
    free(T);
    return 0;
}

// 線形探索で、T の要素のうち S に含まれるものの個数を数える
// T の各要素 T[i] について、S を先頭から1つずつ調べ、同じ値が見つかったら数える
int LinearSearch(int n, int S[], int q, int T[]) {
    int cnt = 0;
    for (int i = 0; i < q; i++) {
        for (int j = 0; j < n; j++) {
            if (T[i] == S[j]) {
                cnt++;
                break;  // 見つかったら残りは調べない(S に同じ値がいくつあっても1回だけ数える)
            }
        }
    }

    return cnt;
}
