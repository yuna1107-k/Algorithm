# 選択ソート(昇順)
# 降順の際は if の条件を A[j] > A[minj] に変更
# ソート後の配列と、交換した回数を返す
def SelectionSort(n, A):
    cnt = 0  # 交換した回数

    # 最後の1つは、残りがすべて並んだ時点で正しい位置にあるので n - 1 回でよい
    for i in range(n - 1):
        # 未ソート部分(A[i]〜A[n-1])から最小値の位置 minj を探す
        minj = i
        for j in range(i, n):
            if A[j] < A[minj]:
                minj = j

        # 最小値を未ソート部分の先頭 A[i] と交換する
        # すでに先頭が最小値なら交換しない(回数にも数えない)
        if i != minj:
            A[i], A[minj] = A[minj], A[i]
            cnt += 1

    return A, cnt

# 入力: 1行目に要素数 n、2行目に n 個の整数
n = int(input())
A = list(map(int, input().split()))

A, cnt = SelectionSort(n, A)

# 1行目にソート結果(空白区切り)、2行目に交換した回数を出力
print(*A, sep=" ")
print(cnt)
