#include <stdio.h>
#include <string.h>  // strlen(文字列の長さ)を使うため

#define MAX 20000  // 断面図の文字数の上限

// 水たまり1つを表す構造体
typedef struct {
    int start;  // 左端の "\" の位置
    int area;   // 面積
} Pool;

int AreaOnTheCrossSectionDiagram(char s[], int areas[]);  // 関数の宣言(中身は main の後ろで定義)

int main(void) {
    // 入力: 断面図を表す1行の文字列("\", "/", "_" からなる)
    char s[MAX + 1];  // 文字列の終わりを表す '\0' の分、1つ多く確保する
    scanf("%20000s", s);

    int areas[MAX];
    int k = AreaOnTheCrossSectionDiagram(s, areas);  // k は水たまりの数

    // 1行目に面積の合計
    int total = 0;
    for (int i = 0; i < k; i++) {
        total += areas[i];
    }
    printf("%d\n", total);

    // 2行目に水たまりの数と、各水たまりの面積(左から順、空白区切り)を出力
    // 水たまりがないときは、2行目は 0 だけになる
    printf("%d", k);
    for (int i = 0; i < k; i++) {
        printf(" %d", areas[i]);
    }
    printf("\n");
    return 0;
}

// 断面図に雨が降ったときにできる、水たまりの面積を求める
// 断面図は "\"(下り)、"/"(上り)、"_"(平ら)の並びで表す
// 各水たまりの面積を左から順に areas に入れ、水たまりの数を返す
int AreaOnTheCrossSectionDiagram(char s[], int areas[]) {
    int n = strlen(s);

    // まだ組になる "/" が見つかっていない "\" の位置を積むスタック
    int downStack[MAX];
    int downTop = 0;  // 次に積む位置

    // 見つかった水たまりを積むスタック
    Pool pools[MAX];
    int poolTop = 0;  // 次に積む位置

    for (int i = 0; i < n; i++) {
        if (s[i] == '\\') {  // C の文字では \ を '\\' と書く
            downStack[downTop] = i;
            downTop++;
        } else if (s[i] == '/' && downTop > 0) {
            // いちばん近い "\"(位置 j)と組になり、その間に高さ1段分の水 i - j がたまる
            downTop--;
            int j = downStack[downTop];
            int area = i - j;

            // j より右から始まる水たまりは、今回の水たまりの中に含まれるので合体する
            while (poolTop > 0 && pools[poolTop - 1].start > j) {
                poolTop--;
                area += pools[poolTop].area;
            }

            pools[poolTop].start = j;
            pools[poolTop].area = area;
            poolTop++;
        }
    }

    // 残った水たまりの面積を、左から順に areas に入れる
    for (int i = 0; i < poolTop; i++) {
        areas[i] = pools[i].area;
    }
    return poolTop;
}
