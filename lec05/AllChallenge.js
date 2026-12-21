// 入力: 1行目に数列の長さ n、2行目に数列 A の要素(空白区切り)
//       3行目に質問の数 q、4行目に作れるか調べたい数 m(空白区切り)
const lines = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split('\n');
const A = lines[1].trim().split(/\s+/).map(Number);
const M = lines[3].trim().split(/\s+/).map(Number);

const sums = AllChallenge(A);

// 質問ごとに、作れるなら yes、作れないなら no を1行ずつ出力
// Set はハッシュ表(lec04 の Dictionary)なので、has で調べると中身を1つずつ見ずに平均 O(1) で済む
console.log(M.map((m) => (sums.has(m) ? 'yes' : 'no')).join('\n'));

// 数列 A から要素をいくつか選んで(1つも選ばなくてもよい)足したときに作れる和を、すべて求める
// 各要素について「使う」「使わない」の2通りがあるので、選び方は全部で 2^n 通りある
// ここでは、作れる和の集合 sums を、要素 x を1つずつ足しながら広げていく
//   x を使わない: 今までに作れた和 s のまま
//   x を使う:     s + x
// Set は同じ値を1つにまとめるので、sums の要素は「和の最大値 + 1」個を超えない
function AllChallenge(A) {
    const sums = new Set([0]);  // 何も選ばないときの和 0
    for (const x of A) {
        // Set を for...of で回している途中に add すると、足したばかりの値まで回ってきて、
        // 同じ x を2回以上足してしまう。そこで [...sums] で今の中身を配列にコピーしてから回す
        for (const s of [...sums]) {
            sums.add(s + x);
        }
    }

    return sums;
}
