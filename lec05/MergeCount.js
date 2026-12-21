// 入力: 1行目に要素の数 n、2行目に数列 A の要素(空白区切り、互いに異なる)
const lines = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split('\n');
const A = lines[1].trim().split(/\s+/).map(Number);

// 並べた数列は使わないので、反転数だけを受け取る
// 反転数は最大で約 2 × 10^10 になるが、Number は 9 × 10^15 くらいまで正確に表せるので大丈夫
const [, ans] = MergeCount(A);
console.log(ans);

// 数列 A の反転数(i < j なのに A[i] > A[j] になっている組の数)を、マージソートをしながら数える
// [小さい順に並べた A, 反転数] を返す
function MergeCount(A) {
    const n = A.length;
    if (n <= 1) {
        return [A, 0];  // 1つ以下なら、並んでいて反転もない
    }

    // 前半と後半に分け、それぞれを並べながら、それぞれの中にある反転数を数える
    // slice(a, b) は A[a]〜A[b-1] をコピーした新しい配列を返す(b を省くと最後まで)
    const mid = Math.floor(n / 2);
    const [left, invL] = MergeCount(A.slice(0, mid));
    const [right, invR] = MergeCount(A.slice(mid));

    // あとは「前半から1つ、後半から1つ」選んだ組の反転数を、合わせながら数える
    const merged = [];
    let i = 0;
    let j = 0;
    let inv = invL + invR;
    const lenL = left.length;
    const lenR = right.length;

    while (i < lenL && j < lenR) {
        if (left[i] <= right[j]) {
            merged.push(left[i]);
            i++;
        } else {
            // right[j] の方が小さいので先に取る
            // このとき left に残っている left[i]〜left[lenL-1] は、どれも right[j] より大きく、
            // 元の数列では right[j] より前にあったので、lenL - i 個の反転がある
            merged.push(right[j]);
            inv += lenL - i;
            j++;
        }
    }

    // どちらかが残っていたら、そのまま後ろにつなげる(残りはもう並んでいる)
    while (i < lenL) {
        merged.push(left[i]);
        i++;
    }
    while (j < lenR) {
        merged.push(right[j]);
        j++;
    }

    return [merged, inv];
}
