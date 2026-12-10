#include <stdio.h>
#include <stdbool.h>  // bool, true, false を使うため

// カード1枚を表す構造体(絵柄と数字の組)
// どちらのソートも、カードの数字(value)だけを見て昇順に並べる
typedef struct {
    char suit;  // 絵柄(S, H, C, D の1文字)
    int value;  // 数字
} Card;

// 関数の宣言(中身は main の後ろで定義)
void BubbleSort(int n, Card A[]);
void SelectionSort(int n, Card A[]);
bool IsStable(int n, Card inList[], Card outList[]);
bool SameCard(Card x, Card y);
void PrintCards(int n, Card A[]);

int main(void) {
    // 入力: 1行目にカードの枚数 n、2行目に n 枚のカード(空白区切り、"H4" のように絵柄 + 数字)
    int n;
    scanf("%d", &n);

    Card A[n];  // 要素数を実行時に決める配列(可変長配列)
    for (int i = 0; i < n; i++) {
        // " %c" の先頭の空白で、直前の空白や改行を読み飛ばしてから絵柄を1文字読む
        scanf(" %c%d", &A[i].suit, &A[i].value);
    }

    // 元の A は IsStable で使うので、コピーを作ってソートする
    Card bubble[n], selection[n];
    for (int i = 0; i < n; i++) {
        bubble[i] = A[i];  // 構造体は = でまるごとコピーできる
        selection[i] = A[i];
    }

    // それぞれ、1行目にソート結果、2行目に安定かどうかを出力
    BubbleSort(n, bubble);
    PrintCards(n, bubble);
    printf("%s\n", IsStable(n, A, bubble) ? "Stable" : "Not stable");

    SelectionSort(n, selection);
    PrintCards(n, selection);
    printf("%s\n", IsStable(n, A, selection) ? "Stable" : "Not stable");
    return 0;
}

// バブルソート(カードの数字で昇順)
// C では配列を渡すと元の配列が直接書き換わるので、戻り値は不要
void BubbleSort(int n, Card A[]) {
    bool flag = true;  // 直前の1周で交換が起きたかどうか

    // 1周しても交換が起きなくなったら、すべて並んでいるので終了
    while (flag) {
        flag = false;
        for (int i = 1; i < n; i++) {
            // 隣どうしの数字を比べて、順番が逆なら交換する
            if (A[i].value < A[i - 1].value) {
                Card tmp = A[i];
                A[i] = A[i - 1];
                A[i - 1] = tmp;
                flag = true;
            }
        }
    }
}

// 選択ソート(カードの数字で昇順)
void SelectionSort(int n, Card A[]) {
    for (int i = 0; i < n - 1; i++) {
        // 未ソート部分(A[i]〜A[n-1])から、数字が最小のカードの位置 minj を探す
        int minj = i;
        for (int j = i; j < n; j++) {
            if (A[j].value < A[minj].value) {
                minj = j;
            }
        }

        // そのカードを未ソート部分の先頭 A[i] と交換する
        if (i != minj) {
            Card tmp = A[i];
            A[i] = A[minj];
            A[minj] = tmp;
        }
    }
}

// ソート結果が安定かどうかを判定する
// 安定 = 同じ数字のカードどうしが、入力と同じ順番で並んでいること
// 同じカード(絵柄も数字も同じもの)は2枚ないものとする
bool IsStable(int n, Card inList[], Card outList[]) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            // 入力で inList[i] が inList[j] より前にある、同じ数字のカードの組だけを調べる
            if (inList[i].value != inList[j].value) {
                continue;
            }

            // 出力でその2枚の順番が逆になっていれば (a < b で outList[a] が inList[j]、outList[b] が inList[i]) 安定ではない
            for (int a = 0; a < n; a++) {
                for (int b = a + 1; b < n; b++) {
                    if (SameCard(inList[i], outList[b]) && SameCard(inList[j], outList[a])) {
                        return false;
                    }
                }
            }
        }
    }

    return true;
}

// 2枚のカードが同じかどうかを判定する
// 構造体は == で比べられないので、絵柄と数字をそれぞれ比べる
bool SameCard(Card x, Card y) {
    return x.suit == y.suit && x.value == y.value;
}

// カードを空白区切りで出力(末尾に空白を付けない)
void PrintCards(int n, Card A[]) {
    for (int i = 0; i < n; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%c%d", A[i].suit, A[i].value);
    }
    printf("\n");
}
