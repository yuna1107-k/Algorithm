// 入力: 1行目に要素の数 n、2行目に数列 A の要素(空白区切り、0〜10000 の整数)
const lines = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split('\n');
const n = Number(lines[0]);
const A = lines[1].trim().split(/\s+/).map(Number);
const k = 10000;  // 値の最大値

const B = CountingSort(A, n, k);

// 並べた数列を空白区切りで出力
console.log(B.join(' '));

// 計数ソートで、0〜k の整数からなる数列 A(n 個)を小さい順に並べた新しい配列 B を返す
// 値どうしを比べずに、「各値がいくつあるか」を数えて、それぞれの値を置く位置を決める
function CountingSort(A, n, k) {
    const C = new Array(k + 1).fill(0);  // C[x]: はじめは値 x の個数、あとで「x 以下の値の個数」
    const B = new Array(n).fill(0);      // 並べた結果

    // 各値の個数を数える
    for (const x of A) {
        C[x]++;
    }

    // 前から足していき、C[x] を「x 以下の値の個数」にする
    // すると、値 x は B[C[x] - 1] から前に向かって置いていけばよいことになる
    for (let i = 1; i <= k; i++) {
        C[i] += C[i - 1];
    }

    // A を後ろから見て、値 x を B[C[x] - 1] に置き、C[x] を1減らす
    // 後ろから置くので、同じ値どうしは元の順番のまま並ぶ(安定)
    for (let j = n - 1; j >= 0; j--) {
        const x = A[j];
        C[x]--;
        B[C[x]] = x;
    }

    return B;
}
