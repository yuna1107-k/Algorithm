#include <stdio.h>
#include <stdlib.h>  // atoi(文字列 → 整数)を使うため
#include <string.h>  // strcmp(文字列の比較)を使うため

#define MAX 200  // トークン(数と演算子)の個数の上限
#define LEN 16   // トークン1つの文字数の上限(文字列の終わりを表す '\0' を含む)

int StackCalc(int n, char tokens[][LEN]);  // 関数の宣言(中身は main の後ろで定義)

int main(void) {
    // 入力: 逆ポーランド記法の式(数と演算子 +, -, * を空白区切りで1行)
    // scanf の %s は空白で区切って1つずつ読むので、読めなくなる(EOF)まで読み続ける
    char tokens[MAX][LEN];
    int n = 0;  // 読んだトークンの個数
    while (n < MAX && scanf("%15s", tokens[n]) == 1) {
        n++;
    }

    printf("%d\n", StackCalc(n, tokens));
    return 0;
}

// 逆ポーランド記法の式をスタックで計算する
// 例: "1 2 + 3 4 - *" は (1 + 2) * (3 - 4) = -3
// 数ならスタックに積み、演算子ならスタックから2つ取り出して計算し、結果を積む
int StackCalc(int n, char tokens[][LEN]) {
    // 配列 stack と、次に積む位置 top でスタックを表す
    // 積む(push)ときは stack[top] に入れて top を1増やし、
    // 取り出す(pop)ときは top を1減らして stack[top] を読む
    int stack[MAX];
    int top = 0;

    for (int i = 0; i < n; i++) {
        // C の文字列は == で比べられないので、strcmp で比べる(等しいと 0 を返す)
        if (strcmp(tokens[i], "+") == 0 || strcmp(tokens[i], "-") == 0 || strcmp(tokens[i], "*") == 0) {
            // 後から積んだ方が演算子の右側の数なので、b、a の順に取り出す
            top--;
            int b = stack[top];
            top--;
            int a = stack[top];

            int result;
            if (strcmp(tokens[i], "+") == 0) {
                result = a + b;
            } else if (strcmp(tokens[i], "-") == 0) {
                result = a - b;
            } else {
                result = a * b;
            }

            // 計算した結果を積む
            stack[top] = result;
            top++;
        } else {
            // 数はそのまま積む
            stack[top] = atoi(tokens[i]);
            top++;
        }
    }

    // 最後にスタックに1つだけ残った値が答え
    top--;
    return stack[top];
}
