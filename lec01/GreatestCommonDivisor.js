// 入力: x y の2つの整数(空白区切り)
const [x, y] = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split(/\s+/).map(Number);
console.log(GreatestCommonDivisor(x, y));

// 最大公約数を求める(ユークリッドの互除法)
function GreatestCommonDivisor(x, y) {
    // x を大きい方、y を小さい方にそろえる
    [x, y] = [Math.max(x, y), Math.min(x, y)];

    // y が 0 になるまで (x, y) を (y, x % y) に置き換える
    while (y !== 0) {
        [x, y] = [y, x % y];
    }

    // y が 0 になったときの x が最大公約数
    return x;
}

// 2変数の最大値を求める
function max(x, y) {
    [x, y] = x > y ? [x, y] : [y, x];
    return x, y;
}

// 2変数の最小値を求める
function min(x, y) {
    [x, y] = x < y ? [x, y] : [y, x];
    return x, y;
}
