// 入力: 断面図を表す1行の文字列("\", "/", "_" からなる)
const s = require('fs').readFileSync('/dev/stdin', 'utf8').trim();

const areas = AreaOnTheCrossSectionDiagram(s);

// 1行目に面積の合計、2行目に水たまりの数と、各水たまりの面積(左から順、空白区切り)を出力
// 水たまりがないときは、2行目は 0 だけになる
console.log(areas.reduce((sum, a) => sum + a, 0));
console.log([areas.length, ...areas].join(' '));

// 断面図に雨が降ったときにできる、水たまりの面積を求める
// 断面図は "\"(下り)、"/"(上り)、"_"(平ら)の並びで表す
// 各水たまりの面積を、左から順に並べた配列を返す
function AreaOnTheCrossSectionDiagram(s) {
    const downStack = [];  // まだ組になる "/" が見つかっていない "\" の位置を積むスタック
    const pools = [];      // 見つかった水たまり [左端の "\" の位置, 面積] を積むスタック

    for (let i = 0; i < s.length; i++) {
        if (s[i] === '\\') {  // JavaScript の文字列では \ を '\\' と書く
            downStack.push(i);
        } else if (s[i] === '/' && downStack.length > 0) {
            // いちばん近い "\"(位置 j)と組になり、その間に高さ1段分の水 i - j がたまる
            const j = downStack.pop();
            let area = i - j;

            // j より右から始まる水たまりは、今回の水たまりの中に含まれるので合体する
            while (pools.length > 0 && pools[pools.length - 1][0] > j) {
                const [, prevArea] = pools.pop();
                area += prevArea;
            }

            pools.push([j, area]);
        }
    }

    return pools.map(([, area]) => area);
}
