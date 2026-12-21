#include <stdio.h>
#include <math.h>  // sin, cos を使うため

// 円周率。M_PI は C の標準には含まれていない(使えない環境がある)ので、自分で決めておく
#define PI 3.14159265358979323846

// 点1つを表す構造体
typedef struct {
    double x;
    double y;
} Point;

// 関数の宣言(中身は main の後ろで定義)
void PrintPoint(Point p);
void KochCurve(int n, Point p1, Point p2);

int main(void) {
    // 入力: 分ける回数 n
    int n;
    scanf("%d", &n);
    Point p1 = {0.0, 0.0};
    Point p2 = {100.0, 0.0};

    // 点の座標を、始点 (0, 0) から終点 (100, 0) まで順に1行ずつ出力(小数点以下 8 桁)
    PrintPoint(p1);
    KochCurve(n, p1, p2);
    PrintPoint(p2);
    return 0;
}

// 点 p の座標を、小数点以下 8 桁で1行に出力する
void PrintPoint(Point p) {
    printf("%.8f %.8f\n", p.x, p.y);
}

// コッホ曲線: 線分を3等分し、真ん中の部分を正三角形の2辺に置き換える操作を、できた線分それぞれに繰り返す
// 線分 p1-p2 を n 回分けたときにできる点のうち、p1 と p2 の間にある点を、p1 に近い順に出力する
// (p1 と p2 自身は、呼び出した側が出力する)
void KochCurve(int n, Point p1, Point p2) {
    if (n == 0) {
        return;  // これ以上分けないので、間に点はない
    }

    // s, t: 線分 p1-p2 を3等分する2つの点(s は p1 側、t は p2 側)
    Point s, t, u;
    s.x = (2 * p1.x + p2.x) / 3;
    s.y = (2 * p1.y + p2.y) / 3;
    t.x = (p1.x + 2 * p2.x) / 3;
    t.y = (p1.y + 2 * p2.y) / 3;

    // u: s-t を1辺とする正三角形の、残りの頂点
    // s から t へ向かう矢印 (dx, dy) を、s を中心に 60°(π/3 ラジアン)反時計回りに回すと u に届く
    // (x, y) を角度 θ だけ回すと (x cos θ − y sin θ, x sin θ + y cos θ) になる
    double rad = PI / 3;
    double dx = t.x - s.x;
    double dy = t.y - s.y;
    u.x = dx * cos(rad) - dy * sin(rad) + s.x;
    u.y = dx * sin(rad) + dy * cos(rad) + s.y;

    // p1 → s → u → t → p2 の4本の線分を、それぞれあと n - 1 回分ける
    // 線分の間の点を出してから、つなぎ目の点を出すので、全体として p1 に近い順に並ぶ
    KochCurve(n - 1, p1, s);
    PrintPoint(s);
    KochCurve(n - 1, s, u);
    PrintPoint(u);
    KochCurve(n - 1, u, t);
    PrintPoint(t);
    KochCurve(n - 1, t, p2);
}
