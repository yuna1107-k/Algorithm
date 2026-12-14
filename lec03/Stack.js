// 入力: 逆ポーランド記法の式(数と演算子 +, -, * を空白区切りで1行)
const tokens = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split(/\s+/);

console.log(StackCalc(tokens));

// 逆ポーランド記法の式をスタックで計算する
// 例: "1 2 + 3 4 - *" は (1 + 2) * (3 - 4) = -3
// 数ならスタックに積み、演算子ならスタックから2つ取り出して計算し、結果を積む
function StackCalc(tokens) {
    const stack = [];  // 配列の push(積む)と pop(最後に積んだものを取り出す)でスタックになる

    for (const token of tokens) {
        if (token === '+' || token === '-' || token === '*') {
            // 後から積んだ方が演算子の右側の数なので、b、a の順に取り出す
            const b = stack.pop();
            const a = stack.pop();

            // 計算した結果を積む
            if (token === '+') {
                stack.push(a + b);
            } else if (token === '-') {
                stack.push(a - b);
            } else {
                stack.push(a * b);
            }
        } else {
            // 数はそのまま積む
            stack.push(Number(token));
        }
    }

    // 最後にスタックに1つだけ残った値が答え
    return stack.pop();
}
