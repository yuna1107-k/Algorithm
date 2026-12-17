const M = 1046527;  // ハッシュ表の大きさ(素数)

// 入力: 1行目に命令の数 n、続く n 行に命令("insert 文字列" か "find 文字列")
//       文字列は A, C, G, T からなる 12 文字以下
const lines = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split('\n');
const n = Number(lines[0]);
const dic = new Array(M).fill('');  // ハッシュ表(空の場所は '')
const ans = [];
for (let i = 1; i <= n; i++) {
    const [cmd, word] = lines[i].trim().split(/\s+/);
    if (cmd === 'insert') {
        Insert(dic, word);
    } else {
        ans.push(Find(dic, word) ? 'yes' : 'no');
    }
}

// find の結果を1行ずつ出力(1回ずつ console.log するより、まとめて出力する方が速い)
if (ans.length > 0) {
    console.log(ans.join('\n'));
}

// 文字列を整数(キー)に変換する
// A, C, G, T を 1, 2, 3, 4 に置き換え、i 文字目(0 から数える)を 10^i の位に置く
// 例: "AGT" → 1 × 1 + 3 × 10 + 4 × 100 = 431
// どの位も 1〜4 で 0 を使わないので、違う文字列は必ず違う整数になる
// (A を 0 にすると、"A" も "AA" も 0 になってしまう)
// 12 文字でも 4444...4(12 桁)で、Number が正確に表せる範囲(約 9 × 10^15)に収まる
function GetKey(word) {
    let key = 0;
    let p = 1;  // 10^i
    for (const ch of word) {
        let k;
        if (ch === 'A') {
            k = 1;
        } else if (ch === 'C') {
            k = 2;
        } else if (ch === 'G') {
            k = 3;
        } else {  // 'T'
            k = 4;
        }
        key += k * p;
        p *= 10;
    }
    return key;
}

// オープンアドレス法(ダブルハッシュ)で、i 回目(0 から数える)に調べる位置は (h1 + i × h2) % M
// h1 から始めて、場所が埋まっていたら h2 ずつ飛ばして次を調べる
// M は素数で h2 は 1〜M-1 なので、M 回のうちに表のすべての場所を1回ずつ調べられる

// 辞書 dic に word を追加する(すでに入っていれば何もしない)
function Insert(dic, word) {
    const key = GetKey(word);
    const h1 = key % M;
    const h2 = 1 + key % (M - 1);  // 0 だと同じ場所ばかり調べてしまうので、1 以上にする
    for (let i = 0; i < M; i++) {
        const pos = (h1 + i * h2) % M;
        if (dic[pos] === word) {
            return;  // すでに入っている
        }
        if (dic[pos] === '') {
            dic[pos] = word;  // 空いている場所に入れる
            return;
        }
    }
}

// 辞書 dic に word が入っているかどうか
function Find(dic, word) {
    const key = GetKey(word);
    const h1 = key % M;
    const h2 = 1 + key % (M - 1);
    for (let i = 0; i < M; i++) {
        const pos = (h1 + i * h2) % M;
        if (dic[pos] === word) {
            return true;
        }
        if (dic[pos] === '') {
            // word が入っているなら、Insert が同じ順番で調べて、この空き場所より手前に入れたはず
            // (削除はしないので、途中に空きができることもない)。だからここで空なら入っていない
            return false;
        }
    }
    return false;
}
