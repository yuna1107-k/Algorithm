#include <stdio.h>

int GreatestCommonDivisor(int x, int y);

int main(void) {
    // 入力: x y の2つの整数(空白区切り)
    int x, y;
    scanf("%d %d", &x, &y);
    printf("%d\n", GreatestCommonDivisor(x, y));
    return 0;
}

// 最大公約数を求める(ユークリッドの互除法)
int GreatestCommonDivisor(int x, int y) {
    // x を大きい方、y を小さい方にそろえる
    if (x < y) {
        int tmp = x;
        x = y;
        y = tmp;
    }

    // y が 0 になるまで (x, y) を (y, x % y) に置き換える
    // C には同時代入がないので、tmp に y を退避してから入れ替える
    while (y != 0) {
        int tmp = y;
        y = x % y;
        x = tmp;
    }

    // y が 0 になったときの x が最大公約数
    return x;
}
