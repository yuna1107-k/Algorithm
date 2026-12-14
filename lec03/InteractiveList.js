// 双方向連結リスト
// 各ノードが、前のノード(prev)と次のノード(next)へのつながりを持つ
// JavaScript には deque がない(配列の先頭への追加 unshift は O(n))ので、自分で作る
// class は function と違って定義より前では使えないので、入力の処理より先に書く
class InteractiveList {
    constructor() {
        // 番兵(ダミーのノード)。nil.next が先頭、nil.prev が末尾を指す
        // 空のときは nil.next も nil.prev も nil 自身を指す
        // 番兵があると、先頭・末尾・空のときを場合分けせずに追加・削除できる
        this.nil = { key: null, prev: null, next: null };
        this.nil.prev = this.nil;
        this.nil.next = this.nil;
    }

    // 先頭(nil のすぐ後ろ)に x を追加する
    insert(x) {
        const node = { key: x, prev: this.nil, next: this.nil.next };
        this.nil.next.prev = node;  // 元の先頭の「前」を新しいノードにする
        this.nil.next = node;       // nil の「次」を新しいノードにする
    }

    // ノード node をリストから外す(前後のノードどうしを直接つなぐ)
    deleteNode(node) {
        if (node === this.nil) {
            return;  // 番兵は消さない
        }
        node.prev.next = node.next;
        node.next.prev = node.prev;
    }

    // 先頭から探して、最初に見つかった x を削除する(見つからなければ何もしない)
    // 先頭から1つずつ調べるので O(n)
    delete(x) {
        let cur = this.nil.next;
        while (cur !== this.nil && cur.key !== x) {
            cur = cur.next;
        }
        this.deleteNode(cur);  // 見つからなかったときは cur が nil なので、何もしない
    }

    // 先頭を削除する
    deleteFirst() {
        this.deleteNode(this.nil.next);
    }

    // 末尾を削除する
    deleteLast() {
        this.deleteNode(this.nil.prev);
    }

    // 先頭から順に key を並べた配列を返す
    toArray() {
        const keys = [];
        for (let cur = this.nil.next; cur !== this.nil; cur = cur.next) {
            keys.push(cur.key);
        }
        return keys;
    }
}

// 入力: 1行目に命令の数 n、続く n 行に命令("insert x", "delete x", "deleteFirst", "deleteLast" のどれか)
const lines = require('fs').readFileSync('/dev/stdin', 'utf8').trim().split('\n');
const n = Number(lines[0]);
const il = new InteractiveList();

// 命令の名前から、呼び出す処理を引けるようにしておく
const ops = {
    insert: (x) => il.insert(x),
    delete: (x) => il.delete(x),
    deleteFirst: () => il.deleteFirst(),
    deleteLast: () => il.deleteLast(),
};

for (let i = 1; i <= n; i++) {
    const parts = lines[i].trim().split(/\s+/);
    const cmd = parts[0];
    if (parts.length === 2) {
        ops[cmd](Number(parts[1]));  // insert と delete は値 x を1つ受け取る
    } else {
        ops[cmd]();
    }
}

// リストの中身を先頭から順に、空白区切りで出力
console.log(il.toArray().join(' '));
