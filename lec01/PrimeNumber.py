# 素数かどうかを判定する(試し割り法)
def IsPrime(x):
    # 2 未満は素数ではない
    if x < 2:
        return False
    # 2 は唯一の偶数の素数
    if x == 2:
        return True
    # 2 以外の偶数は素数ではない
    if x % 2 == 0:
        return False

    # 3 以上の奇数で割り切れるかを √x まで調べる
    # x = a × b (a ≤ b) と分解できるなら a ≤ √x なので、√x より先は調べなくてよい
    i = 3
    while i * i <= x:
        if x % i == 0:
            return False
        i += 2

    # どの数でも割り切れなければ素数
    return True

# 入力: 1行目に個数 n、続く n 行に1つずつ整数
n = int(input())

# 素数の個数を数える
cnt = 0
for _ in range(n):
    if IsPrime(int(input())):
        cnt += 1

print(cnt)
