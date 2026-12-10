# 最大利益を求める
# R[i] で買って R[j] で売る (i < j) ときの R[j] - R[i] の最大値
def MaxProfit(n, R):
    minR = R[0]              # これまでに見た値の最小値(買い値の候補)
    maxProfit = R[1] - R[0]  # 利益は負になることもあるので、0 ではなく実際の差で初期化する

    for j in range(1, n):
        # R[j] で売るなら、それより前の最小値で買うのが最善
        maxProfit = max(maxProfit, R[j] - minR)
        # R[j] を、次以降の買い値の候補に加える
        minR = min(minR, R[j])

    return maxProfit

# 入力: 1行目に個数 n (n ≥ 2)、続く n 行に1つずつ整数
n = int(input())
R = [int(input()) for _ in range(n)]

print(MaxProfit(n, R))
