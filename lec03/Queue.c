#include <stdio.h>
#include <stdlib.h>   // malloc, free を使うため
#include <stdbool.h>  // bool, true, false を使うため

#define LEN 100001  // キューの配列の長さ(プロセス数の上限 100000 + 1)

// プロセス1つを表す構造体
typedef struct {
    char name[11];  // プロセス名(10 文字まで + 文字列の終わりを表す '\0')
    int time;       // 残りの処理時間(fin に入れるときは終了時刻)
} Task;

// キュー(待ち行列)を、配列を輪のように使う「リングバッファ」で表す
// 配列の末尾まで使ったら先頭に戻るので、取り出して空いた場所を使い回せる
// head == tail を「空」とするので、満杯のときに head == tail にならないよう1つ余分に確保している
Task que[LEN];
int head = 0;  // 先頭の位置(次に取り出す位置)
int tail = 0;  // 末尾の次の位置(次に入れる位置)

// 関数の宣言(中身は main の後ろで定義)
void Enqueue(Task x);
Task Dequeue(void);
bool IsEmpty(void);
void RoundRobin(int n, int q, Task taskList[], Task fin[]);

int main(void) {
    // 入力: 1行目にプロセス数 n と、1回に処理できる時間(クオンタム) q
    //       続く n 行にプロセス名と処理時間
    int n, q;
    scanf("%d %d", &n, &q);

    // n は 10^5 程度まで大きくなることがあるので、可変長配列(スタック)ではなく malloc で確保する
    Task *taskList = malloc(sizeof(Task) * n);
    Task *fin = malloc(sizeof(Task) * n);
    if (taskList == NULL || fin == NULL) {
        return 1;  // メモリを確保できなかった
    }
    for (int i = 0; i < n; i++) {
        scanf("%10s %d", taskList[i].name, &taskList[i].time);  // %10s で 10 文字までに制限する
    }

    RoundRobin(n, q, taskList, fin);

    // 終わった順に、プロセス名と終了時刻を1行ずつ出力
    for (int i = 0; i < n; i++) {
        printf("%s %d\n", fin[i].name, fin[i].time);
    }

    free(taskList);
    free(fin);
    return 0;
}

// キューの末尾に x を入れる
void Enqueue(Task x) {
    que[tail] = x;
    tail = (tail + 1) % LEN;  // 配列の末尾を越えたら 0 に戻る
}

// キューの先頭を取り出す
Task Dequeue(void) {
    Task x = que[head];
    head = (head + 1) % LEN;  // 配列の末尾を越えたら 0 に戻る
    return x;
}

// キューが空かどうか
bool IsEmpty(void) {
    return head == tail;
}

// ラウンドロビン方式で、プロセスを順番に q ずつ処理する
// キュー(待ち行列)の先頭のプロセスを最大 q だけ処理し、
// 終わらなければ残り時間を減らしてキューの末尾に戻す
// 終わった順に、プロセス名と終了時刻を fin に入れる
void RoundRobin(int n, int q, Task taskList[], Task fin[]) {
    for (int i = 0; i < n; i++) {
        Enqueue(taskList[i]);
    }

    int time = 0;  // 経過時間
    int k = 0;     // 終わったプロセスの数(fin に次に入れる位置)

    while (!IsEmpty()) {
        Task task = Dequeue();  // 先頭のプロセスを取り出す

        if (task.time <= q) {
            // q 以内に終わるので、終了時刻を記録する
            time += task.time;
            task.time = time;
            fin[k] = task;
            k++;
        } else {
            // q だけ処理し、残り時間を減らして末尾に戻す
            time += q;
            task.time -= q;
            Enqueue(task);
        }
    }
}
