# 間隔 g の挿入ソート
# A[i], A[i+g], A[i+2g], ... という g おきの列を、それぞれ挿入ソートする
# 要素を後ろへずらすたびに cnt を1増やし、ソート後の配列と cnt を返す
def InsertionSort(n, A, g, cnt):
    for i in range(g, n):
        v = A[i]
        j = i - g  # 同じ列のソート済み部分(i から g ずつ前)の末尾から比較する

        # v より大きい要素を g 個先へずらす
        while j >= 0 and A[j] > v:
            A[j+g] = A[j]
            j -= g
            cnt += 1

        # 空いた位置に v を挿入
        A[j+g] = v

    return A, cnt

# シェルソート(昇順)
# 間隔 g を大きい方から順に変えながら InsertionSort をくり返す
# 間隔の個数 m、間隔の列 G、移動回数 cnt、ソート後の配列を返す
def ShellSort(n, A):
    cnt = 0

    # 間隔の列 G を 1, 4, 13, 40, ... (h = 3h + 1) で、n 以下の範囲で作る
    G = []
    h = 1
    while h <= n:
        G.append(h)
        h = 3 * h + 1

    # 大きい間隔から使うので逆順にする(最後は g = 1 のふつうの挿入ソートになる)
    G.reverse()

    m = len(G)
    for g in G:
        A, cnt = InsertionSort(n, A, g, cnt)

    return m, G, cnt, A

# 入力: 1行目に要素数 n、続く n 行に1つずつ整数
n = int(input())
A = [int(input()) for _ in range(n)]

m, G, cnt, A = ShellSort(n, A)

# 間隔の個数 m、間隔の列 G(空白区切り)、移動回数 cnt、ソート結果(1行に1つ)の順に出力
print(m)
print(*G, sep=" ")
print(cnt)
print(*A, sep="\n")
