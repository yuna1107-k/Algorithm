# 挿入ソート(昇順)
# 降順の際は while の条件を L[k] < s に変更
def InsertionSort(n, L):
    for i in range(n):
        s = L[i]
        k = i - 1  # ソート済み部分(L[0]〜L[i-1])の末尾から比較する

        # s より大きい要素を1つずつ右へずらす
        while k >= 0 and L[k] > s:
            L[k+1] = L[k]
            k -= 1

        # 空いた位置に s を挿入
        L[k+1] = s
    return L

# 入力: 1行目に要素数 n、2行目に n 個の整数
n = int(input())
L = list(map(int, input().split()))

print(*InsertionSort(n, L), sep=" ")
