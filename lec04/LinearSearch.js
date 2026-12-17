// 入力: 1行目に S の個数 n、2行目に S の要素(空白区切り)
//       3行目に T の個数 q、4行目に T の要素(空白区切り、互いに異なる)
const lines = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split('\n');
const S = lines[1].trim().split(/\s+/).map(Number);
const T = lines[3].trim().split(/\s+/).map(Number);

console.log(LinearSearch(S, T));

// 線形探索で、T の要素のうち S に含まれるものの個数を数える
// T の各要素 t について、S を先頭から1つずつ調べ、同じ値が見つかったら数える
function LinearSearch(S, T) {
    let cnt = 0;
    for (const t of T) {
        for (const s of S) {
            if (t === s) {
                cnt++;
                break;  // 見つかったら残りは調べない(S に同じ値がいくつあっても1回だけ数える)
            }
        }
    }

    return cnt;
}
