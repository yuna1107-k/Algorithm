// 入力: 1行目に個数 n、続く n 行に1つずつ整数
const [n, ...L] = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split(/\s+/).map(Number);

// 素数の個数を数える
let cnt = 0;
for (let i = 0; i < n; i++) {
    if (IsPrime(L[i])) {
        cnt++;
    }
}
console.log(cnt);

// 素数かどうかを判定する(試し割り法)
function IsPrime(x) {
    // 2 未満は素数ではない
    if (x < 2) {
        return false;
    }
    // 2 は唯一の偶数の素数
    if (x === 2) {
        return true;
    }
    // 2 以外の偶数は素数ではない
    if (x % 2 === 0) {
        return false;
    }

    // 3 以上の奇数で割り切れるかを √x まで調べる
    // x = a × b (a ≤ b) と分解できるなら a ≤ √x なので、√x より先は調べなくてよい
    for (let i = 3; i * i <= x; i += 2) {
        if (x % i === 0) {
            return false;
        }
    }

    // どの数でも割り切れなければ素数
    return true;
}
