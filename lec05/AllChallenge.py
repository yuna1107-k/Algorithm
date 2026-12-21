# 数列 A から要素をいくつか選んで(1つも選ばなくてもよい)足したときに作れる和を、すべて求める
# 各要素について「使う」「使わない」の2通りがあるので、選び方は全部で 2^n 通りある
# ここでは、作れる和の集合 sums を、要素 x を1つずつ足しながら広げていく
#   x を使わない: 今までに作れた和 s のまま
#   x を使う:     s + x
# 集合(set)は同じ値を1つにまとめるので、sums の要素は「和の最大値 + 1」個を超えない
def AllChallenge(A):
    sums = {0}  # 何も選ばないときの和 0
    for x in A:
        # 右側の集合を先に作り終えてから sums に合わせるので、同じ x を2回足すことはない
        sums |= {s + x for s in sums}

    return sums

# 入力: 1行目に数列の長さ n、2行目に数列 A の要素(空白区切り)
#       3行目に質問の数 q、4行目に作れるか調べたい数 m(空白区切り)
n = int(input())
A = list(map(int, input().split()))
q = int(input())
M = list(map(int, input().split()))

sums = AllChallenge(A)

# 質問ごとに、作れるなら yes、作れないなら no を1行ずつ出力
# set はハッシュ表(lec04 の Dictionary)なので、in で調べると中身を1つずつ見ずに平均 O(1) で済む
for m in M:
    print("yes" if m in sums else "no")
