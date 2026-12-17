# 二分探索で、T の要素のうち S に含まれるものの個数を数える
# S は小さい順に並んでいる必要がある
def BinarySearch(n, S, T):
    cnt = 0
    start = 0  # 探す範囲の左端

    # T も小さい順に並べておく(sorted は並べ替えた新しいリストを返すので、元の T は変わらない)
    # ある t が S[index] で見つかったら、次の t(t より大きい)は index より右にしかないので、
    # 次からは index + 1 より右だけを探せばよい
    for t in sorted(T):
        # S[left]〜S[right] の範囲で t を探す
        left = start
        right = n - 1
        index = -1  # t が見つかった位置(見つからなければ -1 のまま)
        while left <= right:
            mid = (left + right) // 2  # 範囲の真ん中
            if S[mid] == t:
                index = mid
                break
            elif S[mid] < t:
                # S[mid] とそれより左はすべて t より小さいので、右半分に絞る
                left = mid + 1
            else:
                # S[mid] とそれより右はすべて t より大きいので、左半分に絞る
                right = mid - 1

        if index != -1:
            cnt += 1
            start = index + 1

    return cnt

# 入力: 1行目に S の個数 n、2行目に S の要素(空白区切り、小さい順)
#       3行目に T の個数 q、4行目に T の要素(空白区切り、互いに異なる)
n = int(input())
S = list(map(int, input().split()))
q = int(input())
T = list(map(int, input().split()))

print(BinarySearch(n, S, T))
