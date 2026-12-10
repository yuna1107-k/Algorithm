#include <stdio.h>
#include <stdbool.h>  // bool, true, false を使うため

bool IsPrime(int x);  // 関数の宣言(中身は main の後ろで定義)

int main(void) {
    // 入力: 1行目に個数 n、続く n 行に1つずつ整数
    int n;
    scanf("%d", &n);

    // 素数の個数を数える
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        if (IsPrime(x)) {
            cnt++;
        }
    }

    printf("%d\n", cnt);
    return 0;
}

// 素数かどうかを判定する(試し割り法)
bool IsPrime(int x) {
    // 2 未満は素数ではない
    if (x < 2) {
        return false;
    }
    // 2 は唯一の偶数の素数
    if (x == 2) {
        return true;
    }
    // 2 以外の偶数は素数ではない
    if (x % 2 == 0) {
        return false;
    }

    // 3 以上の奇数で割り切れるかを √x まで調べる
    // x = a × b (a ≤ b) と分解できるなら a ≤ √x なので、√x より先は調べなくてよい
    // i * i <= x と書くと x が int の上限近くのとき i * i があふれるので、
    // 同じ意味の i <= x / i で判定する
    for (int i = 3; i <= x / i; i += 2) {
        if (x % i == 0) {
            return false;
        }
    }

    // どの数でも割り切れなければ素数
    return true;
}
