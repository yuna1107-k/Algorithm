#include <stdio.h>
#include <stdlib.h>   // malloc, free を使うため
#include <stdbool.h>  // bool, true, false を使うため

// カード1枚を表す構造体
typedef struct {
    char suit;  // 絵柄(S, H, C, D のどれか1文字)
    int rank;   // 数字
    int order;  // 入力の順番(安定かを調べるために使う)
} Card;

// 関数の宣言(中身は main の後ろで定義)
int Partition(Card A[], int p, int r);
void QuickSort(Card A[], int p, int r);
bool IsStable(int n, Card A[]);

int main(void) {
    // 入力: 1行目にカードの枚数 n、続く n 行にカードの絵柄(S, H, C, D)と数字
    // n は 10^5 程度まで大きくなることがあるので、可変長配列(スタック)ではなく malloc で確保する
    int n;
    scanf("%d", &n);
    Card *cards = malloc(sizeof(Card) * n);
    if (cards == NULL) {
        return 1;  // メモリを確保できなかった
    }
    for (int i = 0; i < n; i++) {
        // " %c" の先頭の空白は、前の行の改行などを読み飛ばすため(%c は空白も1文字として読んでしまう)
        scanf(" %c %d", &cards[i].suit, &cards[i].rank);
        cards[i].order = i;
    }

    QuickSort(cards, 0, n - 1);

    // 1行目に安定かどうか、続く n 行に並べたカード(絵柄と数字)を出力
    printf("%s\n", IsStable(n, cards) ? "Stable" : "Not stable");
    for (int i = 0; i < n; i++) {
        printf("%c %d\n", cards[i].suit, cards[i].rank);
    }

    free(cards);
    return 0;
}

// カード A[p]〜A[r] を、末尾のカード A[r] の数字(基準 x)以下のグループと、x より大きいグループに分け、
// その間に A[r] を置く。A[r] を置いた位置を返す
int Partition(Card A[], int p, int r) {
    int x = A[r].rank;  // 基準の数字
    int i = p - 1;      // x 以下のグループの最後の位置(A[p]〜A[i] が x 以下)
    Card tmp;           // 交換に使う一時的な変数(構造体はまとめて代入できる)

    // A[j] を前から1つずつ見て、x 以下なら x 以下のグループの後ろ(A[i+1])と交換して、グループを1つ伸ばす
    for (int j = p; j < r; j++) {
        if (A[j].rank <= x) {
            i++;
            tmp = A[i];
            A[i] = A[j];
            A[j] = tmp;
        }
    }

    // 基準のカードを、2つのグループの間(x より大きいグループの先頭 A[i+1])と交換する
    tmp = A[i + 1];
    A[i + 1] = A[r];
    A[r] = tmp;

    return i + 1;
}

// A[p]〜A[r] をクイックソートで、数字の小さい順に並べる
// Partition で基準より小さい側と大きい側に分け、それぞれを(QuickSort 自身を呼び出して)並べる
// 基準のカードは、分けた時点で最終的な位置に来ているので、もう動かさない
void QuickSort(Card A[], int p, int r) {
    if (p < r) {  // 要素が2つ以上のときだけ(1つ以下なら、すでに並んでいる)
        int q = Partition(A, p, r);
        QuickSort(A, p, q - 1);
        QuickSort(A, q + 1, r);
    }
}

// 並べたカード A が安定か(同じ数字のカードが、入力と同じ順番のまま並んでいるか)を調べる
// 数字の順には並んでいるので、隣どうしで「数字が同じなのに、入力の順番が逆」の組がなければ安定
bool IsStable(int n, Card A[]) {
    for (int i = 1; i < n; i++) {
        if (A[i - 1].rank == A[i].rank && A[i - 1].order > A[i].order) {
            return false;
        }
    }
    return true;
}
