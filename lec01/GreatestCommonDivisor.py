# 最大公約数を求める(ユークリッドの互除法)
def GreatestCommonDivisor(x, y):
    # x を大きい方、y を小さい方にそろえる
    x, y = max(x, y), min(x, y)

    # y が 0 になるまで (x, y) を (y, x % y) に置き換える
    while y != 0:
        x, y = y, x % y

    # y が 0 になったときの x が最大公約数
    return x

# 入力: x y の2つの整数(空白区切り)
x, y = map(int, input().split())
print(GreatestCommonDivisor(x, y))
