// 入力: 1行目に荷物の数 n、2行目に荷物の重さ w(空白区切り、互いに異なる)
const lines = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split('\n');
const w = lines[1].trim().split(/\s+/).map(Number);

console.log(MinimumCostSort(w));

// 2つの荷物を交換するたびに、その2つの重さの合計がコストとしてかかるとき、
// 荷物 w(重さは互いに異なる)を軽い順に並べるのにかかるコストの最小値を求める
//
// 各荷物について「今の位置 → 並べたあとに行くべき位置」をたどると、いくつかの輪(サイクル)に分かれる
// 輪ごとに、次の2つのやり方のうち安い方を選んで、その合計が答え
//   1. 輪の中でいちばん軽い荷物を使って、ほかの荷物を1つずつ正しい位置へ動かす
//   2. 全体でいちばん軽い荷物を輪の中に借りてきて、それを使って動かし、最後に元へ戻す
function MinimumCostSort(w) {
    const n = w.length;
    // 並べたあとの順番([...w] でコピーしてから並べ替える。数として比べる関数を渡す)
    const sw = [...w].sort((a, b) => a - b);
    const pos = new Map();  // pos.get(v): 重さ v の荷物が、並べたあとに行くべき位置
    sw.forEach((v, i) => pos.set(v, i));
    const vi = new Array(n).fill(false);  // vi[i]: 位置 i をもう輪に入れたか
    const gm = sw[0];                     // 全体でいちばん軽い荷物の重さ
    let tc = 0;                           // コストの合計

    for (let i = 0; i < n; i++) {
        if (vi[i] || pos.get(w[i]) === i) {
            continue;  // もう調べた輪にある、または最初から正しい位置にある(動かさなくてよい)
        }

        let cl = 0;         // 輪の長さ(荷物の数)
        let cs = 0;         // 輪の中の荷物の重さの合計
        let cm = Infinity;  // 輪の中でいちばん軽い荷物の重さ(最初は「無限大」にしておく)
        let cr = i;         // 今見ている位置

        // 位置 i から、行くべき位置をたどって輪を1周する
        while (!vi[cr]) {
            vi[cr] = true;
            const vl = w[cr];  // 今の位置にある荷物の重さ
            cl++;
            cs += vl;

            if (vl < cm) {
                cm = vl;
            }

            cr = pos.get(vl);  // この荷物が行くべき位置へ進む
        }

        // 1. 輪の中でいちばん軽い荷物 cm を、ほかの cl - 1 個とそれぞれ1回ずつ交換する
        //    コスト: (cs - cm) + cm × (cl - 1) = cs + (cl - 2) × cm
        const c1 = cs + (cl - 2) * cm;
        // 2. 全体でいちばん軽い gm を cm と交換して輪に入れ、ほかの cl - 1 個と交換し、最後に cm と交換して戻す
        //    コスト: (cs - cm) + gm × (cl - 1) + 2 × (cm + gm) = cs + cm + (cl + 1) × gm
        const c2 = cs + cm + (cl + 1) * gm;
        tc += Math.min(c1, c2);
    }

    return tc;
}
