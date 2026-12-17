// 入力: 1行目に S の個数 n、2行目に S の要素(空白区切り、小さい順)
//       3行目に T の個数 q、4行目に T の要素(空白区切り、互いに異なる)
const lines = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split('\n');
const n = Number(lines[0]);
const S = lines[1].trim().split(/\s+/).map(Number);
const T = lines[3].trim().split(/\s+/).map(Number);

console.log(BinarySearch(n, S, T));

// 二分探索で、T の要素のうち S に含まれるものの個数を数える
// S は小さい順に並んでいる必要がある
function BinarySearch(n, S, T) {
    let cnt = 0;
    let start = 0;  // 探す範囲の左端

    // T も小さい順に並べておく([...T] でコピーしてから並べ替えるので、元の T は変わらない)
    // sort() は何も渡さないと文字列として比べる(10 が 9 より前になる)ので、
    // 数として比べる関数 (a, b) => a - b を渡す
    // ある t が S[index] で見つかったら、次の t(t より大きい)は index より右にしかないので、
    // 次からは index + 1 より右だけを探せばよい
    const sortedT = [...T].sort((a, b) => a - b);
    for (const t of sortedT) {
        // S[left]〜S[right] の範囲で t を探す
        let left = start;
        let right = n - 1;
        let index = -1;  // t が見つかった位置(見つからなければ -1 のまま)
        while (left <= right) {
            const mid = Math.floor((left + right) / 2);  // 範囲の真ん中(/ は小数になるので切り捨てる)
            if (S[mid] === t) {
                index = mid;
                break;
            } else if (S[mid] < t) {
                // S[mid] とそれより左はすべて t より小さいので、右半分に絞る
                left = mid + 1;
            } else {
                // S[mid] とそれより右はすべて t より大きいので、左半分に絞る
                right = mid - 1;
            }
        }

        if (index !== -1) {
            cnt++;
            start = index + 1;
        }
    }

    return cnt;
}
