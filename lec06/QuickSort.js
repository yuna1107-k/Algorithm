// 入力: 1行目にカードの枚数 n、続く n 行にカードの絵柄(S, H, C, D)と数字
const lines = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split('\n');
const n = Number(lines[0]);
const cards = [];
for (let i = 1; i <= n; i++) {
    const [suit, rank] = lines[i].trim().split(/\s+/);
    // 安定かを調べるために、入力の順番 order も持っておく
    cards.push({ suit: suit, rank: Number(rank), order: i - 1 });
}

QuickSort(cards, 0, n - 1);

// 1行目に安定かどうか、続く n 行に並べたカード(絵柄と数字)を出力
const out = [IsStable(cards) ? 'Stable' : 'Not stable'];
for (const card of cards) {
    out.push(`${card.suit} ${card.rank}`);
}
console.log(out.join('\n'));

// カード A[p]〜A[r] を、末尾のカード A[r] の数字(基準 x)以下のグループと、x より大きいグループに分け、
// その間に A[r] を置く。A[r] を置いた位置を返す
function Partition(A, p, r) {
    const x = A[r].rank;  // 基準の数字
    let i = p - 1;        // x 以下のグループの最後の位置(A[p]〜A[i] が x 以下)

    // A[j] を前から1つずつ見て、x 以下なら x 以下のグループの後ろ(A[i+1])と交換して、グループを1つ伸ばす
    for (let j = p; j < r; j++) {
        if (A[j].rank <= x) {
            i++;
            [A[i], A[j]] = [A[j], A[i]];  // 分割代入で、2つの値を入れ替える
        }
    }

    // 基準のカードを、2つのグループの間(x より大きいグループの先頭 A[i+1])と交換する
    [A[i + 1], A[r]] = [A[r], A[i + 1]];

    return i + 1;
}

// A[p]〜A[r] をクイックソートで、数字の小さい順に並べる
// Partition で基準より小さい側と大きい側に分け、それぞれを(QuickSort 自身を呼び出して)並べる
// 基準のカードは、分けた時点で最終的な位置に来ているので、もう動かさない
function QuickSort(A, p, r) {
    if (p < r) {  // 要素が2つ以上のときだけ(1つ以下なら、すでに並んでいる)
        const q = Partition(A, p, r);
        QuickSort(A, p, q - 1);
        QuickSort(A, q + 1, r);
    }
}

// 並べたカード A が安定か(同じ数字のカードが、入力と同じ順番のまま並んでいるか)を調べる
// 数字の順には並んでいるので、隣どうしで「数字が同じなのに、入力の順番が逆」の組がなければ安定
function IsStable(A) {
    for (let i = 1; i < A.length; i++) {
        if (A[i - 1].rank === A[i].rank && A[i - 1].order > A[i].order) {
            return false;
        }
    }
    return true;
}
