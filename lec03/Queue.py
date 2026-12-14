from collections import deque

# ラウンドロビン方式で、プロセスを順番に q ずつ処理する
# キュー(待ち行列)の先頭のプロセスを最大 q だけ処理し、
# 終わらなければ残り時間を減らしてキューの末尾に戻す
# 終わった順に [プロセス名, 終了時刻] を並べたリストを返す
def RoundRobin(n, q, taskList):
    # list の pop(0) は、残りの要素を1つずつ前へずらすので O(n) かかる
    # deque は先頭からの取り出し(popleft)も末尾への追加(append)も O(1) なので、キューにはこちらを使う
    que = deque(taskList)
    fin = []
    time = 0  # 経過時間

    while que:
        name, t = que.popleft()  # 先頭のプロセスを取り出す

        if t <= q:
            # q 以内に終わるので、終了時刻を記録する
            time += t
            fin.append([name, time])
        else:
            # q だけ処理し、残り時間を t - q にして末尾に戻す
            time += q
            que.append([name, t - q])

    return fin

# 入力: 1行目にプロセス数 n と、1回に処理できる時間(クオンタム) q
#       続く n 行にプロセス名と処理時間
n, q = map(int, input().split())
taskList = []
for _ in range(n):
    name, t = input().split()
    taskList.append([name, int(t)])

# 終わった順に、プロセス名と終了時刻を1行ずつ出力
for name, time in RoundRobin(n, q, taskList):
    print(name, time)
