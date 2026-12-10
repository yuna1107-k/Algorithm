// カードは "H4" のような文字列で、1文字目が絵柄、2文字目が数字
// どちらのソートも、カードの数字だけを見て昇順に並べる

// 入力: 1行目にカードの枚数 n、2行目に n 枚のカード(空白区切り)
const lines = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split('\n');
const n = Number(lines[0]);
const A = lines[1].trim().split(/\s+/);

// 元の A は IsStable で使うので、コピー [...A] を渡してソートする
// それぞれ、1行目にソート結果、2行目に安定かどうかを出力
const bubble = BubbleSort(n, [...A]);
console.log(bubble.join(' '));
console.log(IsStable(n, A, bubble) ? 'Stable' : 'Not stable');

const selection = SelectionSort(n, [...A]);
console.log(selection.join(' '));
console.log(IsStable(n, A, selection) ? 'Stable' : 'Not stable');

// バブルソート(カードの数字で昇順)
function BubbleSort(n, A) {
    let flag = true;  // 直前の1周で交換が起きたかどうか

    // 1周しても交換が起きなくなったら、すべて並んでいるので終了
    while (flag) {
        flag = false;
        for (let i = 1; i < n; i++) {
            // 隣どうしの数字を比べて、順番が逆なら交換する
            if (Number(A[i][1]) < Number(A[i - 1][1])) {
                [A[i], A[i - 1]] = [A[i - 1], A[i]];
                flag = true;
            }
        }
    }

    return A;
}

// 選択ソート(カードの数字で昇順)
function SelectionSort(n, A) {
    for (let i = 0; i < n - 1; i++) {
        // 未ソート部分(A[i]〜A[n-1])から、数字が最小のカードの位置 minj を探す
        let minj = i;
        for (let j = i; j < n; j++) {
            if (Number(A[j][1]) < Number(A[minj][1])) {
                minj = j;
            }
        }

        // そのカードを未ソート部分の先頭 A[i] と交換する
        if (i !== minj) {
            [A[i], A[minj]] = [A[minj], A[i]];
        }
    }

    return A;
}

// ソート結果が安定かどうかを判定する
// 安定 = 同じ数字のカードどうしが、入力と同じ順番で並んでいること
// 同じカード(絵柄も数字も同じもの)は2枚ないものとする
function IsStable(n, inList, outList) {
    for (let i = 0; i < n; i++) {
        for (let j = i + 1; j < n; j++) {
            // 入力で inList[i] が inList[j] より前にある、同じ数字のカードの組だけを調べる
            if (inList[i][1] !== inList[j][1]) {
                continue;
            }

            // 出力でその2枚の順番が逆になっていれば (a < b で outList[a] が inList[j]、outList[b] が inList[i]) 安定ではない
            for (let a = 0; a < n; a++) {
                for (let b = a + 1; b < n; b++) {
                    if (inList[i] === outList[b] && inList[j] === outList[a]) {
                        return false;
                    }
                }
            }
        }
    }

    return true;
}
