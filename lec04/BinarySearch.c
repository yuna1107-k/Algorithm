#include <stdio.h>
#include <stdlib.h>  // malloc, free, qsort を使うため

int Compare(const void *a, const void *b);         // 関数の宣言(中身は main の後ろで定義)
int BinarySearch(int n, int S[], int q, int T[]);

int main(void) {
    // 入力: 1行目に S の個数 n、2行目に S の要素(空白区切り、小さい順)
    //       3行目に T の個数 q、4行目に T の要素(空白区切り、互いに異なる)
    // n は 10^5 程度まで大きくなることがあるので、可変長配列(スタック)ではなく malloc で確保する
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

    printf("%d\n", BinarySearch(n, S, q, T));

    free(S);
    free(T);
    return 0;
}

// qsort に渡す比較関数(int を小さい順に並べる)
// a が前なら負の数、b が前なら正の数、同じなら 0 を返す
// return x - y と書くと、差が int に収まらないときに正しく比べられないので、大小を比べて返す
int Compare(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

// 二分探索で、T の要素のうち S に含まれるものの個数を数える
// S は小さい順に並んでいる必要がある
int BinarySearch(int n, int S[], int q, int T[]) {
    int cnt = 0;
    int start = 0;  // 探す範囲の左端

    // T も小さい順に並べておく(T そのものを並べ替える)
    // ある T[i] が S[index] で見つかったら、次の T[i + 1](T[i] より大きい)は index より右にしかないので、
    // 次からは index + 1 より右だけを探せばよい
    qsort(T, q, sizeof(int), Compare);

    for (int i = 0; i < q; i++) {
        // S[left]〜S[right] の範囲で T[i] を探す
        int left = start;
        int right = n - 1;
        int index = -1;  // T[i] が見つかった位置(見つからなければ -1 のまま)
        while (left <= right) {
            int mid = (left + right) / 2;  // 範囲の真ん中(int どうしの割り算は切り捨て)
            if (S[mid] == T[i]) {
                index = mid;
                break;
            } else if (S[mid] < T[i]) {
                // S[mid] とそれより左はすべて T[i] より小さいので、右半分に絞る
                left = mid + 1;
            } else {
                // S[mid] とそれより右はすべて T[i] より大きいので、左半分に絞る
                right = mid - 1;
            }
        }

        if (index != -1) {
            cnt++;
            start = index + 1;
        }
    }

    return cnt;
}
