# 線形探索で、T の要素のうち S に含まれるものの個数を数える
# T の各要素 t について、S を先頭から1つずつ調べ、同じ値が見つかったら数える
def LinearSearch(S, T):
    cnt = 0
    for t in T:
        for s in S:
            if t == s:
                cnt += 1
                break  # 見つかったら残りは調べない(S に同じ値がいくつあっても1回だけ数える)

    return cnt

# 入力: 1行目に S の個数 n、2行目に S の要素(空白区切り)
#       3行目に T の個数 q、4行目に T の要素(空白区切り、互いに異なる)
n = int(input())
S = list(map(int, input().split()))
q = int(input())
T = list(map(int, input().split()))

print(LinearSearch(S, T))
