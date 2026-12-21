# 数列 A の反転数(i < j なのに A[i] > A[j] になっている組の数)を、マージソートをしながら数える
# 小さい順に並べた A と、反転数を返す
def MergeCount(A):
    n = len(A)
    if n <= 1:
        return A, 0  # 1つ以下なら、並んでいて反転もない

    # 前半と後半に分け、それぞれを並べながら、それぞれの中にある反転数を数える
    mid = n // 2
    left, inv_l = MergeCount(A[:mid])
    right, inv_r = MergeCount(A[mid:])

    # あとは「前半から1つ、後半から1つ」選んだ組の反転数を、合わせながら数える
    merged = []
    i = j = 0
    inv = inv_l + inv_r
    len_l = len(left)
    len_r = len(right)

    while i < len_l and j < len_r:
        if left[i] <= right[j]:
            merged.append(left[i])
            i += 1
        else:
            # right[j] の方が小さいので先に取る
            # このとき left に残っている left[i]〜left[len_l-1] は、どれも right[j] より大きく、
            # 元の数列では right[j] より前にあったので、len_l - i 個の反転がある
            merged.append(right[j])
            inv += len_l - i
            j += 1

    # どちらかが残っていたら、そのまま後ろにつなげる(残りはもう並んでいる)
    if i < len_l:
        merged.extend(left[i:])
    if j < len_r:
        merged.extend(right[j:])

    return merged, inv

def main():
    # 入力: 1行目に要素の数 n、2行目に数列 A の要素(空白区切り、互いに異なる)
    n = int(input())
    A = list(map(int, input().split()))

    # 並べた数列は使わないので、_ で受け取って捨てる
    _, ans = MergeCount(A)
    print(ans)

# このファイルを直接実行したときだけ main を呼ぶ(ほかのファイルから import したときは呼ばない)
if __name__ == "__main__":
    main()
