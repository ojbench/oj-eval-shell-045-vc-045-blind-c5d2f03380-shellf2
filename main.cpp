#include <cstdio>
#include <iostream>
using namespace std;

struct Node {
    int key;
    unsigned int pr;
    Node *l, *r;
    Node(int k, unsigned int p) : key(k), pr(p), l(nullptr), r(nullptr) {}
};

struct XorShift32 {
    unsigned int x;
    XorShift32(unsigned int seed = 123456789u) : x(seed ? seed : 123456789u) {}
    unsigned int next() {
        unsigned int y = x;
        y ^= y << 13;
        y ^= y >> 17;
        y ^= y << 5;
        x = y;
        return x;
    }
};

struct Treap {
    Node *root;
    XorShift32 rng;
    Treap() : root(nullptr), rng() {}

    static Node* rotR(Node *y) {
        Node *x = y->l;
        y->l = x->r;
        x->r = y;
        return x;
    }
    static Node* rotL(Node *x) {
        Node *y = x->r;
        x->r = y->l;
        y->l = x;
        return y;
    }

    Node* ins(Node *node, int key, unsigned int pr) {
        if (!node) return new Node(key, pr);
        if (key < node->key) {
            node->l = ins(node->l, key, pr);
            if (node->l->pr > node->pr) node = rotR(node);
        } else if (key > node->key) {
            node->r = ins(node->r, key, pr);
            if (node->r->pr > node->pr) node = rotL(node);
        }
        return node;
    }

    void insert(int key) {
        root = ins(root, key, rng.next());
    }

    Node* del(Node *node, int key) {
        if (!node) return nullptr;
        if (key < node->key) {
            node->l = del(node->l, key);
        } else if (key > node->key) {
            node->r = del(node->r, key);
        } else {
            if (!node->l) {
                Node *t = node->r;
                delete node;
                return t;
            }
            if (!node->r) {
                Node *t = node->l;
                delete node;
                return t;
            }
            if (node->l->pr > node->r->pr) {
                node = rotR(node);
                node->r = del(node->r, key);
            } else {
                node = rotL(node);
                node->l = del(node->l, key);
            }
        }
        return node;
    }

    void erase(int key) {
        root = del(root, key);
    }

    bool succ(int key, int &res) {
        Node *cur = root;
        bool found = false;
        int ans = 0;
        while (cur) {
            if (cur->key > key) {
                ans = cur->key;
                found = true;
                cur = cur->l;
            } else {
                cur = cur->r;
            }
        }
        if (found) res = ans;
        return found;
    }

    bool pred(int key, int &res) {
        Node *cur = root;
        bool found = false;
        int ans = 0;
        while (cur) {
            if (cur->key < key) {
                ans = cur->key;
                found = true;
                cur = cur->r;
            } else {
                cur = cur->l;
            }
        }
        if (found) res = ans;
        return found;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    Treap t;
    int cur = 0;
    int dir = 1;
    char op[16];
    for (int i = 0; i < n; ++i) {
        cin >> op;
        if (op[0] == 'a' && op[1] == 'd') {
            int x;
            cin >> x;
            t.insert(x);
        } else if (op[0] == 'c') {
            int x;
            cin >> x;
            t.erase(x);
        } else if (op[0] == 'a' && op[1] == 'c') {
            if (dir == 1) {
                int nxt;
                if (t.succ(cur, nxt)) {
                    cur = nxt;
                    t.erase(nxt);
                } else {
                    dir = -1;
                    if (t.pred(cur, nxt)) {
                        cur = nxt;
                        t.erase(nxt);
                    }
                }
            } else {
                int nxt;
                if (t.pred(cur, nxt)) {
                    cur = nxt;
                    t.erase(nxt);
                } else {
                    dir = 1;
                    if (t.succ(cur, nxt)) {
                        cur = nxt;
                        t.erase(nxt);
                    }
                }
            }
        } else {
            cout << cur << '\n';
        }
    }
    return 0;
}
