// 入力: 1行目にプロセス数 n と、1回に処理できる時間(クオンタム) q
//       続く n 行にプロセス名と処理時間
const lines = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split('\n');
const [n, q] = lines[0].trim().split(/\s+/).map(Number);
const taskList = [];
for (let i = 1; i <= n; i++) {
    const [name, t] = lines[i].trim().split(/\s+/);
    taskList.push([name, Number(t)]);
}

// 終わった順に、プロセス名と終了時刻を1行ずつ出力
const fin = RoundRobin(n, q, taskList);
console.log(fin.map(([name, time]) => `${name} ${time}`).join('\n'));

// ラウンドロビン方式で、プロセスを順番に q ずつ処理する
// キュー(待ち行列)の先頭のプロセスを最大 q だけ処理し、
// 終わらなければ残り時間を減らしてキューの末尾に戻す
// 終わった順に [プロセス名, 終了時刻] を並べた配列を返す
function RoundRobin(n, q, taskList) {
    // 配列の shift()(先頭の取り出し)は、残りの要素を1つずつ前へずらすので O(n) かかる
    // そこで先頭の位置 head を覚えておき、取り出すときは head を1進めるだけにする(O(1))
    // 取り出した要素は配列に残ったままになるが、head より前は使わない
    const que = [...taskList];
    let head = 0;
    const fin = [];
    let time = 0;  // 経過時間

    while (head < que.length) {
        const [name, t] = que[head];  // 先頭のプロセスを取り出す
        head++;

        if (t <= q) {
            // q 以内に終わるので、終了時刻を記録する
            time += t;
            fin.push([name, time]);
        } else {
            // q だけ処理し、残り時間を t - q にして末尾に戻す
            time += q;
            que.push([name, t - q]);
        }
    }

    return fin;
}
