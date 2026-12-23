# A[p]〜A[r] を、末尾の A[r](基準 x)以下のグループと、x より大きいグループに分け、
# その間に x を置く。x を置いた位置を返す
# 並べ替えたあとは A[p]〜A[q-1] ≤ x = A[q] < A[q+1]〜A[r] になる(q は返す位置)
def Partition(A, p, r):
    x = A[r]   # 基準の値
    i = p - 1  # x 以下のグループの最後の位置(A[p]〜A[i] が x 以下)

    # A[j] を前から1つずつ見て、x 以下なら x 以下のグループの後ろ(A[i+1])と交換して、グループを1つ伸ばす
    # x より大きいときは何もしない(A[i+1]〜A[j] が x より大きいグループになる)
    for j in range(p, r):
        if A[j] <= x:
            i += 1
            A[i], A[j] = A[j], A[i]

    # x を、2つのグループの間(x より大きいグループの先頭 A[i+1])と交換する
    A[i + 1], A[r] = A[r], A[i + 1]

    return i + 1

def main():
    # 入力: 1行目に要素の数 n、2行目に数列 A の要素(空白区切り)
    n = int(input())
    A = list(map(int, input().split()))
    q = Partition(A, 0, n - 1)

    # 分けたあとの数列を空白区切りで出力する。基準 x(位置 q)だけは [ ] で囲む
    out = []
    for i, v in enumerate(A):
        if i == q:
            out.append(f"[{v}]")
        else:
            out.append(str(v))

    print(" ".join(out))

# このファイルを直接実行したときだけ main を呼ぶ(ほかのファイルから import したときは呼ばない)
if __name__ == "__main__":
    main()
