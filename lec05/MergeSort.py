INFTY = 10**9 + 1  # 番兵(入力の値の上限 10^9 より大きい数)
count = 0          # Merge で比べた回数の合計

# 並んでいる A[left]〜A[mid-1] と A[mid]〜A[right-1] を合わせて、A[left]〜A[right-1] を小さい順に並べる
def Merge(A, left, mid, right):
    global count  # 関数の外にある count を書き換えるため

    # 左半分を L、右半分を R にコピーし、それぞれの末尾に番兵 INFTY を置く
    # 番兵はどの値よりも大きいので、片方を使い切ると、残りはもう片方から選ばれる
    # (「使い切ったか」を毎回調べなくてよい)
    L = A[left:mid] + [INFTY]
    R = A[mid:right] + [INFTY]
    i = 0
    j = 0

    # L と R の先頭どうしを比べて、小さい方を A に戻していく
    for k in range(left, right):
        count += 1
        if L[i] <= R[j]:  # 同じ値なら L を先に取るので、同じ値どうしの順番は変わらない(安定)
            A[k] = L[i]
            i += 1
        else:
            A[k] = R[j]
            j += 1

# A[left]〜A[right-1] をマージソートで小さい順に並べる
# 半分に分けて、それぞれを(MergeSort 自身を呼び出して)並べてから、Merge で1つに合わせる
def MergeSort(A, left, right):
    if left + 1 < right:  # 要素が2つ以上のときだけ分ける(1つなら、すでに並んでいる)
        mid = (left + right) // 2
        MergeSort(A, left, mid)
        MergeSort(A, mid, right)
        Merge(A, left, mid, right)

def main():
    # 入力: 1行目に要素の数 n、2行目に数列 S の要素(空白区切り)
    n = int(input())
    S = list(map(int, input().split()))

    MergeSort(S, 0, n)

    # 1行目に並べた数列(空白区切り)、2行目に Merge で比べた回数を出力
    print(*S)
    print(count)

# このファイルを直接実行したときだけ main を呼ぶ(ほかのファイルから import したときは呼ばない)
if __name__ == "__main__":
    main()
