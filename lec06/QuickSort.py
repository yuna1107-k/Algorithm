import sys

# クイックソートは、すでに並んでいる入力だと、Partition で毎回1つしか減らず、再帰が n 段まで深くなる
# Python は最初は 1000 段までしか呼び出せない(超えると RecursionError)ので、上限を上げておく
sys.setrecursionlimit(10**6)

# カード A[p]〜A[r] を、末尾のカード A[r] の数字(基準 x)以下のグループと、x より大きいグループに分け、
# その間に A[r] を置く。A[r] を置いた位置を返す
# カードは (絵柄, 数字, 入力の順番) の組で、数字 A[j][1] だけを比べる
def Partition(A, p, r):
    x = A[r][1]  # 基準の数字
    i = p - 1    # x 以下のグループの最後の位置(A[p]〜A[i] が x 以下)

    # A[j] を前から1つずつ見て、x 以下なら x 以下のグループの後ろ(A[i+1])と交換して、グループを1つ伸ばす
    for j in range(p, r):
        if A[j][1] <= x:
            i += 1
            A[i], A[j] = A[j], A[i]

    # 基準のカードを、2つのグループの間(x より大きいグループの先頭 A[i+1])と交換する
    A[i + 1], A[r] = A[r], A[i + 1]

    return i + 1

# A[p]〜A[r] をクイックソートで、数字の小さい順に並べる
# Partition で基準より小さい側と大きい側に分け、それぞれを(QuickSort 自身を呼び出して)並べる
# 基準のカードは、分けた時点で最終的な位置に来ているので、もう動かさない
def QuickSort(A, p, r):
    if p < r:  # 要素が2つ以上のときだけ(1つ以下なら、すでに並んでいる)
        q = Partition(A, p, r)
        QuickSort(A, p, q - 1)
        QuickSort(A, q + 1, r)

# 並べたカード A が安定か(同じ数字のカードが、入力と同じ順番のまま並んでいるか)を調べる
# 数字の順には並んでいるので、隣どうしで「数字が同じなのに、入力の順番が逆」の組がなければ安定
def IsStable(A):
    for i in range(1, len(A)):
        if A[i - 1][1] == A[i][1] and A[i - 1][2] > A[i][2]:
            return False
    return True

def main():
    # 入力: 1行目にカードの枚数 n、続く n 行にカードの絵柄(S, H, C, D)と数字
    n = int(input())
    cards = []
    for i in range(n):
        suit, rank = input().split()
        cards.append((suit, int(rank), i))  # 安定かを調べるために、入力の順番 i も持っておく

    QuickSort(cards, 0, n - 1)

    # 1行目に安定かどうか、続く n 行に並べたカード(絵柄と数字)を出力
    print("Stable" if IsStable(cards) else "Not stable")
    for suit, rank, _ in cards:
        print(suit, rank)

# このファイルを直接実行したときだけ main を呼ぶ(ほかのファイルから import したときは呼ばない)
if __name__ == "__main__":
    main()
