// 入力: 1行目に個数 n (n ≥ 2)、続く n 行に1つずつ整数
const [n, ...R] = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split(/\s+/).map(Number);
console.log(MaxProfit(n, R));

// 最大利益を求める
// R[i] で買って R[j] で売る (i < j) ときの R[j] - R[i] の最大値
function MaxProfit(n, R) {
    let minR = R[0];              // これまでに見た値の最小値(買い値の候補)
    let maxProfit = R[1] - R[0];  // 利益は負になることもあるので、0 ではなく実際の差で初期化する

    for (let j = 1; j < n; j++) {
        // R[j] で売るなら、それより前の最小値で買うのが最善
        maxProfit = Math.max(maxProfit, R[j] - minR);
        // R[j] を、次以降の買い値の候補に加える
        minR = Math.min(minR, R[j]);
    }

    return maxProfit;
}
