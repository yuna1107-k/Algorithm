# 断面図に雨が降ったときにできる、水たまりの面積を求める
# 断面図は "\"(下り)、"/"(上り)、"_"(平ら)の並びで表す
# 各水たまりの面積を、左から順に並べたリストを返す
def AreaOnTheCrossSectionDiagram(s):
    downStack = []  # まだ組になる "/" が見つかっていない "\" の位置を積むスタック
    pools = []      # 見つかった水たまり [左端の "\" の位置, 面積] を積むスタック

    for i, ch in enumerate(s):
        if ch == "\\":  # Python の文字列では \ を "\\" と書く
            downStack.append(i)
        elif ch == "/" and downStack:
            # いちばん近い "\"(位置 j)と組になり、その間に高さ1段分の水 i - j がたまる
            j = downStack.pop()
            area = i - j

            # j より右から始まる水たまりは、今回の水たまりの中に含まれるので合体する
            while pools and pools[-1][0] > j:
                _, prevArea = pools.pop()
                area += prevArea

            pools.append([j, area])

    return [area for _, area in pools]

# 入力: 断面図を表す1行の文字列("\", "/", "_" からなる)
s = input().strip()

areas = AreaOnTheCrossSectionDiagram(s)

# 1行目に面積の合計、2行目に水たまりの数と、各水たまりの面積(左から順、空白区切り)を出力
# 水たまりがないときは、2行目は 0 だけになる
print(sum(areas))
print(len(areas), *areas, sep=" ")
