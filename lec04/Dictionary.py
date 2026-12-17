import sys

M = 1046527  # ハッシュ表の大きさ(素数)

# 文字列を整数(キー)に変換する
# A, C, G, T を 1, 2, 3, 4 に置き換え、i 文字目(0 から数える)を 10^i の位に置く
# 例: "AGT" → 1 × 1 + 3 × 10 + 4 × 100 = 431
# どの位も 1〜4 で 0 を使わないので、違う文字列は必ず違う整数になる
# (A を 0 にすると、"A" も "AA" も 0 になってしまう)
# 組み込み関数 hash と名前が重ならないように、GetKey という名前にしている
def GetKey(word):
    key = 0
    p = 1  # 10^i
    for ch in word:
        if ch == 'A':
            k = 1
        elif ch == 'C':
            k = 2
        elif ch == 'G':
            k = 3
        else:  # 'T'
            k = 4
        key += k * p
        p *= 10
    return key

# オープンアドレス法(ダブルハッシュ)で、i 回目(0 から数える)に調べる位置は (h1 + i × h2) % M
# h1 から始めて、場所が埋まっていたら h2 ずつ飛ばして次を調べる
# M は素数で h2 は 1〜M-1 なので、M 回のうちに表のすべての場所を1回ずつ調べられる

# 辞書 dic に word を追加する(すでに入っていれば何もしない)
def Insert(dic, word):
    key = GetKey(word)
    h1 = key % M
    h2 = 1 + key % (M - 1)  # 0 だと同じ場所ばかり調べてしまうので、1 以上にする
    for i in range(M):
        pos = (h1 + i * h2) % M
        if dic[pos] == word:
            return  # すでに入っている
        if dic[pos] == "":
            dic[pos] = word  # 空いている場所に入れる
            return

# 辞書 dic に word が入っているかどうか
def Find(dic, word):
    key = GetKey(word)
    h1 = key % M
    h2 = 1 + key % (M - 1)
    for i in range(M):
        pos = (h1 + i * h2) % M
        if dic[pos] == word:
            return True
        if dic[pos] == "":
            # word が入っているなら、Insert が同じ順番で調べて、この空き場所より手前に入れたはず
            # (削除はしないので、途中に空きができることもない)。だからここで空なら入っていない
            return False
    return False

# 命令が最大 10^6 行と多いので、処理を main 関数の中に書く
# (Python は関数の中の変数の方が速く読み書きできる)
def main():
    # input より速い sys.stdin.readline で読む
    input = sys.stdin.readline

    # 入力: 1行目に命令の数 n、続く n 行に命令("insert 文字列" か "find 文字列")
    #       文字列は A, C, G, T からなる 12 文字以下
    n = int(input())
    dic = [""] * M  # ハッシュ表(空の場所は "")
    ans = []
    for _ in range(n):
        cmd, word = input().split()
        if cmd == "insert":
            Insert(dic, word)
        else:
            ans.append("yes" if Find(dic, word) else "no")

    # find の結果を1行ずつ出力(1回ずつ print するより、まとめて出力する方が速い)
    if ans:
        print("\n".join(ans))

# このファイルを直接実行したときだけ main を呼ぶ(ほかのファイルから import したときは呼ばない)
if __name__ == "__main__":
    main()
