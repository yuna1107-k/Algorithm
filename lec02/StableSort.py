# カードは "H4" のような文字列で、1文字目が絵柄、2文字目が数字
# どちらのソートも、カードの数字だけを見て昇順に並べる

# バブルソート(カードの数字で昇順)
def BubbleSort(n, A):
    flag = True  # 直前の1周で交換が起きたかどうか

    # 1周しても交換が起きなくなったら、すべて並んでいるので終了
    while flag:
        flag = False
        for i in range(1, n):
            # 隣どうしの数字を比べて、順番が逆なら交換する
            if int(A[i][1]) < int(A[i-1][1]):
                A[i], A[i-1] = A[i-1], A[i]
                flag = True

    return A

# 選択ソート(カードの数字で昇順)
def SelectionSort(n, A):
    for i in range(n - 1):
        # 未ソート部分(A[i]〜A[n-1])から、数字が最小のカードの位置 minj を探す
        minj = i
        for j in range(i, n):
            if int(A[j][1]) < int(A[minj][1]):
                minj = j

        # そのカードを未ソート部分の先頭 A[i] と交換する
        if i != minj:
            A[i], A[minj] = A[minj], A[i]

    return A

# ソート結果が安定かどうかを判定する
# 安定 = 同じ数字のカードどうしが、入力と同じ順番で並んでいること
# 同じカード(絵柄も数字も同じもの)は2枚ないものとする
def IsStable(n, inList, outList):
    for i in range(n):
        for j in range(i + 1, n):
            # 入力で inList[i] が inList[j] より前にある、同じ数字のカードの組だけを調べる
            if inList[i][1] != inList[j][1]:
                continue

            # 出力でその2枚の順番が逆になっていれば (a < b で outList[a] が inList[j]、outList[b] が inList[i]) 安定ではない
            for a in range(n):
                for b in range(a + 1, n):
                    if inList[i] == outList[b] and inList[j] == outList[a]:
                        return False

    return True

# 入力: 1行目にカードの枚数 n、2行目に n 枚のカード(空白区切り)
n = int(input())
A = input().split()

# 元の A は IsStable で使うので、コピー A[:] を渡してソートする
# それぞれ、1行目にソート結果、2行目に安定かどうかを出力
bubble = BubbleSort(n, A[:])
print(*bubble, sep=" ")
print("Stable" if IsStable(n, A, bubble) else "Not stable")

selection = SelectionSort(n, A[:])
print(*selection, sep=" ")
print("Stable" if IsStable(n, A, selection) else "Not stable")
