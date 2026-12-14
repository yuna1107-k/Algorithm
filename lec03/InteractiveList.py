from collections import deque
import sys

# 双方向連結リスト
# Python の deque は中身が双方向連結リストに近い作りで、両端への追加・削除が O(1) でできるので、これを使う
class InteractiveList:
    def __init__(self):
        self.dq = deque()

    # 先頭に x を追加する
    def insert(self, x):
        self.dq.appendleft(x)

    # 先頭から探して、最初に見つかった x を削除する(見つからなければ何もしない)
    # 先頭から1つずつ調べるので O(n)
    def delete(self, x):
        if x in self.dq:
            self.dq.remove(x)

    # 先頭を削除する
    def deleteFirst(self):
        self.dq.popleft()

    # 末尾を削除する
    def deleteLast(self):
        self.dq.pop()

# 命令が最大 2 × 10^6 行と多いので、処理を main 関数の中に書く
# (Python は関数の中の変数の方が速く読み書きできるので、ファイルの一番外に書くより 2〜3 割速くなる)
def main():
    # input より速い sys.stdin.readline で読む
    input = sys.stdin.readline

    # 入力: 1行目に命令の数 n、続く n 行に命令("insert x", "delete x", "deleteFirst", "deleteLast" のどれか)
    n = int(input())
    il = InteractiveList()

    # 命令の名前から、呼び出すメソッドを引けるようにしておく
    ops = {
        "insert": il.insert,
        "delete": il.delete,
        "deleteFirst": il.deleteFirst,
        "deleteLast": il.deleteLast,
    }

    for _ in range(n):
        parts = input().split()
        cmd = parts[0]
        if len(parts) == 2:
            ops[cmd](int(parts[1]))  # insert と delete は値 x を1つ受け取る
        else:
            ops[cmd]()

    # リストの中身を先頭から順に、空白区切りで出力
    print(*il.dq, sep=" ")

# このファイルを直接実行したときだけ main を呼ぶ(ほかのファイルから import したときは呼ばない)
if __name__ == "__main__":
    main()
