// 入力: 1行目に荷物の数 n とトラックの台数 k
//       続く n 行に、荷物の重さを前から順に1つずつ
const lines = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split('\n');
const [n, k] = lines[0].trim().split(/\s+/).map(Number);
const w = [];
for (let i = 1; i <= n; i++) {
    w.push(Number(lines[i]));
}

console.log(Allocation(n, k, w));

// 最大積載量 P のトラック k 台で、荷物 w をすべて積めるかどうか
// 荷物は前から順に、今のトラックに積めるだけ積み、積めなくなったら次のトラックに移る
function CanLoad(w, k, P) {
    let trucks = 1;  // 使ったトラックの台数
    let cl = 0;      // 今のトラックに積んだ重さの合計
    for (const m of w) {
        if (m > P) {
            // 1つで P を超える荷物は、どのトラックにも積めない
            // (Allocation では P が max(w) 以上なので起きないが、CanLoad だけで使うときのために残す)
            return false;
        }
        if (cl + m <= P) {
            cl += m;  // 今のトラックに積める
        } else {
            // 積めないので、次のトラックに移ってそこに積む
            trucks++;
            cl = m;
            if (trucks > k) {
                return false;  // k 台では足りない
            }
        }
    }

    return true;
}

// k 台のトラックで荷物をすべて積むのに必要な、最大積載量 P の最小値を求める
// P が大きいほど積みやすいので、ある P で積めるなら、それより大きい P でも必ず積める
// そこで「積める」と「積めない」の境目を、P の範囲を半分ずつに絞る二分探索で探す
function Allocation(n, k, w) {
    // Math.max(...w) は要素を引数に広げるので、10^5 個ほどになると
    // 引数が多すぎてエラーになることがある。そこで reduce で1つずつ比べる
    let left = w.reduce((a, b) => Math.max(a, b));  // いちばん重い荷物を積めないといけないので、P はこれ以上
    let right = w.reduce((a, b) => a + b, 0);       // 1台にすべて積めるので、P はこれ以下で十分
    // 答えが left〜right の中にあるように保ちながら、範囲を狭めていく
    while (left < right) {
        const mid = Math.floor((left + right) / 2);  // / は小数になるので切り捨てる
        if (CanLoad(w, k, mid)) {
            right = mid;     // mid で積めるので、答えは mid 以下
        } else {
            left = mid + 1;  // mid では積めないので、答えは mid より大きい
        }
    }

    return left;  // left == right になったところが答え
}
