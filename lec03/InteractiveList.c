#include <stdio.h>
#include <stdlib.h>  // malloc, free を使うため
#include <string.h>  // strcmp(文字列の比較)を使うため

// 双方向連結リストのノード
// 各ノードが、前のノード(prev)と次のノード(next)へのポインタを持つ
typedef struct Node {
    int key;
    struct Node *prev;
    struct Node *next;
} Node;

// 番兵(ダミーのノード)。nil->next が先頭、nil->prev が末尾を指す
// 空のときは nil->next も nil->prev も nil 自身を指す
// 番兵があると、先頭・末尾・空のときを場合分けせずに追加・削除できる
Node *nil;

// 関数の宣言(中身は main の後ろで定義)
void Init(void);
void Insert(int x);
void DeleteNode(Node *node);
void Delete(int x);
void DeleteFirst(void);
void DeleteLast(void);
void PrintList(void);

int main(void) {
    // 入力: 1行目に命令の数 n、続く n 行に命令("insert x", "delete x", "deleteFirst", "deleteLast" のどれか)
    int n;
    scanf("%d", &n);

    Init();

    for (int i = 0; i < n; i++) {
        char cmd[20];
        scanf("%19s", cmd);

        // C の文字列は == で比べられないので、strcmp で比べる(等しいと 0 を返す)
        if (strcmp(cmd, "insert") == 0) {
            int x;
            scanf("%d", &x);
            Insert(x);
        } else if (strcmp(cmd, "delete") == 0) {
            int x;
            scanf("%d", &x);
            Delete(x);
        } else if (strcmp(cmd, "deleteFirst") == 0) {
            DeleteFirst();
        } else if (strcmp(cmd, "deleteLast") == 0) {
            DeleteLast();
        }
    }

    // リストの中身を先頭から順に、空白区切りで出力
    PrintList();
    return 0;
}

// 空のリストを作る(番兵だけがあり、番兵の前後が番兵自身を指す)
void Init(void) {
    nil = malloc(sizeof(Node));
    nil->prev = nil;
    nil->next = nil;
}

// 先頭(nil のすぐ後ろ)に x を追加する
void Insert(int x) {
    Node *node = malloc(sizeof(Node));  // 新しいノードの場所を確保する
    node->key = x;
    node->prev = nil;
    node->next = nil->next;
    nil->next->prev = node;  // 元の先頭の「前」を新しいノードにする
    nil->next = node;        // nil の「次」を新しいノードにする
}

// ノード node をリストから外す(前後のノードどうしを直接つなぐ)
void DeleteNode(Node *node) {
    if (node == nil) {
        return;  // 番兵は消さない
    }
    node->prev->next = node->next;
    node->next->prev = node->prev;
    free(node);  // 外したノードの場所を解放する
}

// 先頭から探して、最初に見つかった x を削除する(見つからなければ何もしない)
// 先頭から1つずつ調べるので O(n)
void Delete(int x) {
    Node *cur = nil->next;
    while (cur != nil && cur->key != x) {
        cur = cur->next;
    }
    DeleteNode(cur);  // 見つからなかったときは cur が nil なので、何もしない
}

// 先頭を削除する
void DeleteFirst(void) {
    DeleteNode(nil->next);
}

// 末尾を削除する
void DeleteLast(void) {
    DeleteNode(nil->prev);
}

// 先頭から順に key を空白区切りで出力(末尾に空白を付けない)
void PrintList(void) {
    for (Node *cur = nil->next; cur != nil; cur = cur->next) {
        if (cur != nil->next) {
            printf(" ");
        }
        printf("%d", cur->key);
    }
    printf("\n");
}
