const INFTY = 10 ** 9 + 1;  // 番兵(入力の値の上限 10^9 より大きい数)
let count = 0;              // Merge で比べた回数の合計

// 入力: 1行目に要素の数 n、2行目に数列 S の要素(空白区切り)
const lines = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split('\n');
const n = Number(lines[0]);
const S = lines[1].trim().split(/\s+/).map(Number);

MergeSort(S, 0, n);

// 1行目に並べた数列(空白区切り)、2行目に Merge で比べた回数を出力
console.log(S.join(' '));
console.log(count);

// 並んでいる A[left]〜A[mid-1] と A[mid]〜A[right-1] を合わせて、A[left]〜A[right-1] を小さい順に並べる
function Merge(A, left, mid, right) {
    // 左半分を L、右半分を R にコピーし、それぞれの末尾に番兵 INFTY を置く
    // 番兵はどの値よりも大きいので、片方を使い切ると、残りはもう片方から選ばれる
    // (「使い切ったか」を毎回調べなくてよい)
    // slice(a, b) は A[a]〜A[b-1] をコピーした新しい配列を返す
    const L = A.slice(left, mid);
    const R = A.slice(mid, right);
    L.push(INFTY);
    R.push(INFTY);
    let i = 0;
    let j = 0;

    // L と R の先頭どうしを比べて、小さい方を A に戻していく
    for (let k = left; k < right; k++) {
        count++;
        if (L[i] <= R[j]) {  // 同じ値なら L を先に取るので、同じ値どうしの順番は変わらない(安定)
            A[k] = L[i];
            i++;
        } else {
            A[k] = R[j];
            j++;
        }
    }
}

// A[left]〜A[right-1] をマージソートで小さい順に並べる
// 半分に分けて、それぞれを(MergeSort 自身を呼び出して)並べてから、Merge で1つに合わせる
function MergeSort(A, left, right) {
    if (left + 1 < right) {  // 要素が2つ以上のときだけ分ける(1つなら、すでに並んでいる)
        const mid = Math.floor((left + right) / 2);  // / は小数になるので切り捨てる
        MergeSort(A, left, mid);
        MergeSort(A, mid, right);
        Merge(A, left, mid, right);
    }
}
