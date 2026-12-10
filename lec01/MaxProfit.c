#include <stdio.h>

int MaxProfit(int n, int R[]);  // 関数の宣言(中身は main の後ろで定義)

int main(void) {
    // 入力: 1行目に個数 n (n ≥ 2)、続く n 行に1つずつ整数
    int n;
    scanf("%d", &n);

    int R[n];  // 要素数を実行時に決める配列(可変長配列)
    for (int i = 0; i < n; i++) {
        scanf("%d", &R[i]);
    }

    printf("%d\n", MaxProfit(n, R));
    return 0;
}

// 最大利益を求める
// R[i] で買って R[j] で売る (i < j) ときの R[j] - R[i] の最大値
int MaxProfit(int n, int R[]) {
    int minR = R[0];              // これまでに見た値の最小値(買い値の候補)
    int maxProfit = R[1] - R[0];  // 利益は負になることもあるので、0 ではなく実際の差で初期化する

    for (int j = 1; j < n; j++) {
        // R[j] で売るなら、それより前の最小値で買うのが最善
        if (R[j] - minR > maxProfit) {
            maxProfit = R[j] - minR;
        }
        // R[j] を、次以降の買い値の候補に加える
        if (R[j] < minR) {
            minR = R[j];
        }
    }

    return maxProfit;
}
