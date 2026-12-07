// 入力: 1行目に要素数 n、2行目に n 個の整数
const lines = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split('\n');
const n = Number(lines[0]);
const L = lines[1].trim().split(/\s+/).map(Number);

console.log(InsertionSort(n, L).join(' '));

// 挿入ソート(昇順)
// 降順の際は while の条件を L[k] < s に変更
function InsertionSort(n, L) {
    for (let i = 0; i < n; i++) {
        const s = L[i];
        let k = i - 1;   // ソート済み部分(L[0]〜L[i-1])の末尾から比較する

        // s より大きい要素を1つずつ右へずらす
        while (k >= 0 && L[k] > s) {
            L[k + 1] = L[k];
            k--;
        }

        // 空いた位置に s を挿入
        L[k + 1] = s;
    }
    return L;
}
