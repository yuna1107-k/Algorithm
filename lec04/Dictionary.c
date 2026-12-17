#include <stdio.h>
#include <string.h>   // strcmp(文字列の比較)、strcpy(文字列のコピー)を使うため
#include <stdbool.h>  // bool, true, false を使うため

#define M 1046527  // ハッシュ表の大きさ(素数)
#define LEN 13     // 文字列の長さの上限 12 + 文字列の終わりを表す '\0'

// ハッシュ表。関数の外に置いた配列は、すべて 0('\0')で始まるので、どの場所も空の文字列 "" になる
// 1046527 × 13 バイト(約 13MB)と大きいので、main の中(スタック)ではなく外に置く
// static は「このファイルの中だけで使う」という意味。付けないと、macOS の clang では
// 「reducing alignment of section __DATA,__common」という警告が出る(動作には影響しない)
static char dic[M][LEN];

// 関数の宣言(中身は main の後ろで定義)
long long GetKey(char str[]);
void Insert(char str[]);
bool Find(char str[]);

int main(void) {
    // 入力: 1行目に命令の数 n、続く n 行に命令("insert 文字列" か "find 文字列")
    //       文字列は A, C, G, T からなる 12 文字以下
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        char cmd[7], str[LEN];
        scanf("%6s %12s", cmd, str);  // %6s, %12s で文字数を制限する

        // C の文字列は == で比べられないので、strcmp で比べる(等しいと 0 を返す)
        if (strcmp(cmd, "insert") == 0) {
            Insert(str);
        } else {
            // find の結果を1行ずつ出力
            printf("%s\n", Find(str) ? "yes" : "no");
        }
    }
    return 0;
}

// 文字列を整数(キー)に変換する
// A, C, G, T を 1, 2, 3, 4 に置き換え、i 文字目(0 から数える)を 10^i の位に置く
// 例: "AGT" → 1 × 1 + 3 × 10 + 4 × 100 = 431
// どの位も 1〜4 で 0 を使わないので、違う文字列は必ず違う整数になる
// (A を 0 にすると、"A" も "AA" も 0 になってしまう)
// 12 文字だと 4444...4(12 桁)まで大きくなり int に収まらないので、long long を使う
long long GetKey(char str[]) {
    long long key = 0;
    long long p = 1;  // 10^i
    for (int i = 0; str[i] != '\0'; i++) {
        int k;
        if (str[i] == 'A') {
            k = 1;
        } else if (str[i] == 'C') {
            k = 2;
        } else if (str[i] == 'G') {
            k = 3;
        } else {  // 'T'
            k = 4;
        }
        key += k * p;
        p *= 10;
    }
    return key;
}

// オープンアドレス法(ダブルハッシュ)で、i 回目(0 から数える)に調べる位置は (h1 + i × h2) % M
// h1 から始めて、場所が埋まっていたら h2 ずつ飛ばして次を調べる
// M は素数で h2 は 1〜M-1 なので、M 回のうちに表のすべての場所を1回ずつ調べられる
// i × h2 は最大で約 10^12 になり int に収まらないので、long long で計算する

// 辞書に str を追加する(すでに入っていれば何もしない)
void Insert(char str[]) {
    long long key = GetKey(str);
    long long h1 = key % M;
    long long h2 = 1 + key % (M - 1);  // 0 だと同じ場所ばかり調べてしまうので、1 以上にする
    for (long long i = 0; i < M; i++) {
        long long pos = (h1 + i * h2) % M;
        if (strcmp(dic[pos], str) == 0) {
            return;  // すでに入っている
        }
        if (dic[pos][0] == '\0') {
            strcpy(dic[pos], str);  // 空いている場所に入れる(C の文字列は = で代入できない)
            return;
        }
    }
}

// 辞書に str が入っているかどうか
bool Find(char str[]) {
    long long key = GetKey(str);
    long long h1 = key % M;
    long long h2 = 1 + key % (M - 1);
    for (long long i = 0; i < M; i++) {
        long long pos = (h1 + i * h2) % M;
        if (strcmp(dic[pos], str) == 0) {
            return true;
        }
        if (dic[pos][0] == '\0') {
            // str が入っているなら、Insert が同じ順番で調べて、この空き場所より手前に入れたはず
            // (削除はしないので、途中に空きができることもない)。だからここで空なら入っていない
            return false;
        }
    }
    return false;
}
