# バブルソート(昇順)
# 降順の際は if の条件を A[i] > A[i-1] に変更
# ソート後の配列と、交換した回数を返す
def BubbleSort(n, A):
    cnt = 0      # 交換した回数
    flag = True  # 直前の1周で交換が起きたかどうか

    # 1周しても交換が起きなくなったら、すべて並んでいるので終了
    while flag:
        flag = False
        for i in range(1, n):
            # 隣どうしを比べて、順番が逆なら交換する
            if A[i] < A[i-1]:
                A[i], A[i-1] = A[i-1], A[i]
                cnt += 1
                flag = True

    return A, cnt

# 入力: 1行目に要素数 n、2行目に n 個の整数
n = int(input())
A = list(map(int, input().split()))

A, cnt = BubbleSort(n, A)

# 1行目にソート結果(空白区切り)、2行目に交換した回数を出力
print(*A, sep=" ")
print(cnt)
