// 入力: 1行目に要素数 n、2行目に n 個の整数
const lines = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split('\n');
const n = Number(lines[0]);
const A = lines[1].trim().split(/\s+/).map(Number);

const [sorted, cnt] = BubbleSort(n, A);

// 1行目にソート結果(空白区切り)、2行目に交換した回数を出力
console.log(sorted.join(' '));
console.log(cnt);

// バブルソート(昇順)
// 降順の際は if の条件を A[i] > A[i - 1] に変更
// ソート後の配列と、交換した回数を返す
function BubbleSort(n, A) {
    let cnt = 0;      // 交換した回数
    let flag = true;  // 直前の1周で交換が起きたかどうか

    // 1周しても交換が起きなくなったら、すべて並んでいるので終了
    while (flag) {
        flag = false;
        for (let i = 1; i < n; i++) {
            // 隣どうしを比べて、順番が逆なら交換する
            if (A[i] < A[i - 1]) {
                [A[i], A[i - 1]] = [A[i - 1], A[i]];
                cnt++;
                flag = true;
            }
        }
    }

    return [A, cnt];
}
