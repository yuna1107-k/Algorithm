// 入力: 分ける回数 n
const n = Number(require('fs').readFileSync('/dev/stdin', 'utf8').trim());
const p1 = [0, 0];
const p2 = [100, 0];

// 点の座標を、始点 (0, 0) から終点 (100, 0) まで順に1行ずつ出力(小数点以下 8 桁)
// 1行ずつ console.log するより、配列 out にためてまとめて出力する方が速い
const out = [];
out.push(Format(p1));
KochCurve(n, p1, p2, out);
out.push(Format(p2));
console.log(out.join('\n'));

// 点 [x, y] を、小数点以下 8 桁の "x y" という文字列にする
function Format([x, y]) {
    return `${x.toFixed(8)} ${y.toFixed(8)}`;
}

// コッホ曲線: 線分を3等分し、真ん中の部分を正三角形の2辺に置き換える操作を、できた線分それぞれに繰り返す
// 線分 p1-p2 を n 回分けたときにできる点のうち、p1 と p2 の間にある点を、p1 に近い順に out に入れる
// (p1 と p2 自身は、呼び出した側が入れる)
function KochCurve(n, p1, p2, out) {
    if (n === 0) {
        return;  // これ以上分けないので、間に点はない
    }

    const [x1, y1] = p1;
    const [x2, y2] = p2;

    // s, t: 線分 p1-p2 を3等分する2つの点(s は p1 側、t は p2 側)
    const s = [(2 * x1 + x2) / 3, (2 * y1 + y2) / 3];
    const t = [(x1 + 2 * x2) / 3, (y1 + 2 * y2) / 3];

    // u: s-t を1辺とする正三角形の、残りの頂点
    // s から t へ向かう矢印 (dx, dy) を、s を中心に 60°(π/3 ラジアン)反時計回りに回すと u に届く
    // (x, y) を角度 θ だけ回すと (x cos θ − y sin θ, x sin θ + y cos θ) になる
    const rad = Math.PI / 3;
    const dx = t[0] - s[0];
    const dy = t[1] - s[1];
    const u = [
        dx * Math.cos(rad) - dy * Math.sin(rad) + s[0],
        dx * Math.sin(rad) + dy * Math.cos(rad) + s[1],
    ];

    // p1 → s → u → t → p2 の4本の線分を、それぞれあと n - 1 回分ける
    // 線分の間の点を入れてから、つなぎ目の点を入れるので、全体として p1 に近い順に並ぶ
    KochCurve(n - 1, p1, s, out);
    out.push(Format(s));
    KochCurve(n - 1, s, u, out);
    out.push(Format(u));
    KochCurve(n - 1, u, t, out);
    out.push(Format(t));
    KochCurve(n - 1, t, p2, out);
}
