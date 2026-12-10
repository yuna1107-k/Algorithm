// 入力: 1行目に要素数 n、2行目に n 個の整数
const lines = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split('\n');
const n = Number(lines[0]);
const A = lines[1].trim().split(/\s+/).map(Number);

const [sorted, cnt] = SelectionSort(n, A);

// 1行目にソート結果(空白区切り)、2行目に交換した回数を出力
console.log(sorted.join(' '));
console.log(cnt);

// 選択ソート(昇順)
// 降順の際は if の条件を A[j] > A[minj] に変更
// ソート後の配列と、交換した回数を返す
function SelectionSort(n, A) {
    let cnt = 0;  // 交換した回数

    // 最後の1つは、残りがすべて並んだ時点で正しい位置にあるので n - 1 回でよい
    for (let i = 0; i < n - 1; i++) {
        // 未ソート部分(A[i]〜A[n-1])から最小値の位置 minj を探す
        let minj = i;
        for (let j = i; j < n; j++) {
            if (A[j] < A[minj]) {
                minj = j;
            }
        }

        // 最小値を未ソート部分の先頭 A[i] と交換する
        // すでに先頭が最小値なら交換しない(回数にも数えない)
        if (i !== minj) {
            [A[i], A[minj]] = [A[minj], A[i]];
            cnt++;
        }
    }

    return [A, cnt];
}
