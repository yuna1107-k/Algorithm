import math

# コッホ曲線: 線分を3等分し、真ん中の部分を正三角形の2辺に置き換える操作を、できた線分それぞれに繰り返す
# 線分 p1-p2 を n 回分けたときにできる点のうち、p1 と p2 の間にある点を、p1 に近い順に出力する
# (p1 と p2 自身は、呼び出した側が出力する)
def KochCurve(n, p1, p2):
    if n == 0:
        return  # これ以上分けないので、間に点はない

    x1, y1 = p1
    x2, y2 = p2

    # s, t: 線分 p1-p2 を3等分する2つの点(s は p1 側、t は p2 側)
    sx = (2 * x1 + x2) / 3
    sy = (2 * y1 + y2) / 3
    tx = (x1 + 2 * x2) / 3
    ty = (y1 + 2 * y2) / 3

    # u: s-t を1辺とする正三角形の、残りの頂点
    # s から t へ向かう矢印 (dx, dy) を、s を中心に 60°(π/3 ラジアン)反時計回りに回すと u に届く
    # (x, y) を角度 θ だけ回すと (x cos θ − y sin θ, x sin θ + y cos θ) になる
    rad = math.pi / 3
    dx = tx - sx
    dy = ty - sy
    ux = dx * math.cos(rad) - dy * math.sin(rad) + sx
    uy = dx * math.sin(rad) + dy * math.cos(rad) + sy

    s = (sx, sy)
    u = (ux, uy)
    t = (tx, ty)

    # p1 → s → u → t → p2 の4本の線分を、それぞれあと n - 1 回分ける
    # 線分の間の点を出してから、つなぎ目の点を出すので、全体として p1 に近い順に並ぶ
    KochCurve(n - 1, p1, s)
    print(f"{sx:.8f} {sy:.8f}")
    KochCurve(n - 1, s, u)
    print(f"{ux:.8f} {uy:.8f}")
    KochCurve(n - 1, u, t)
    print(f"{tx:.8f} {ty:.8f}")
    KochCurve(n - 1, t, p2)

def main():
    # 入力: 分ける回数 n
    n = int(input().strip())
    p1 = (0.0, 0.0)
    p2 = (100.0, 0.0)

    # 点の座標を、始点 (0, 0) から終点 (100, 0) まで順に1行ずつ出力(小数点以下 8 桁)
    print(f"{p1[0]:.8f} {p1[1]:.8f}")
    KochCurve(n, p1, p2)
    print(f"{p2[0]:.8f} {p2[1]:.8f}")

# このファイルを直接実行したときだけ main を呼ぶ(ほかのファイルから import したときは呼ばない)
if __name__ == "__main__":
    main()
