// 入力: 1行目に要素数 n、続く n 行に1つずつ整数
const [n, ...A] = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split(/\s+/).map(Number);

const [m, G, cnt, sorted] = ShellSort(n, A);

// 間隔の個数 m、間隔の列 G(空白区切り)、移動回数 cnt、ソート結果(1行に1つ)の順に出力
console.log(m);
console.log(G.join(' '));
console.log(cnt);
console.log(sorted.join('\n'));

// 間隔 g の挿入ソート
// A[i], A[i+g], A[i+2g], ... という g おきの列を、それぞれ挿入ソートする
// 要素を後ろへずらすたびに cnt を1増やし、ソート後の配列と cnt を返す
function InsertionSort(n, A, g, cnt) {
    for (let i = g; i < n; i++) {
        const v = A[i];
        let j = i - g;  // 同じ列のソート済み部分(i から g ずつ前)の末尾から比較する

        // v より大きい要素を g 個先へずらす
        while (j >= 0 && A[j] > v) {
            A[j + g] = A[j];
            j -= g;
            cnt++;
        }

        // 空いた位置に v を挿入
        A[j + g] = v;
    }

    return [A, cnt];
}

// シェルソート(昇順)
// 間隔 g を大きい方から順に変えながら InsertionSort をくり返す
// 間隔の個数 m、間隔の列 G、移動回数 cnt、ソート後の配列を返す
function ShellSort(n, A) {
    let cnt = 0;

    // 間隔の列 G を 1, 4, 13, 40, ... (h = 3h + 1) で、n 以下の範囲で作る
    const G = [];
    for (let h = 1; h <= n; h = 3 * h + 1) {
        G.push(h);
    }

    // 大きい間隔から使うので逆順にする(最後は g = 1 のふつうの挿入ソートになる)
    G.reverse();

    const m = G.length;
    for (const g of G) {
        [A, cnt] = InsertionSort(n, A, g, cnt);
    }

    return [m, G, cnt, A];
}
