#include <bits/stdc++.h>
using namespace std;

#define md ((lx + rx) >> 1)

struct Node {
    Node *l, *r;
    int val;

    Node(int x) : l(nullptr), r(nullptr), val(x) {}

    Node(Node *l, Node *r) {
        this->l = l, this->r = r;
        val = getVal(l) + getVal(r);
    }

    static Node *getL(const Node *node) { return node ? node->l : nullptr; }
    static Node *getR(const Node *node) { return node ? node->r : nullptr; }
    static int getVal(const Node *node) { return node ? node->val : 0; }
};

constexpr int N = 1e9 + 1;

Node *build(const vector<int> &a, int lx = 0, int rx = 0) {
    if (lx == rx) return new Node(a[lx]);
    return new Node(build(a, lx, md), build(a, md + 1, rx));
}

Node *update(Node *node, int pos, int lx = -N, int rx = N) {
    if (lx == rx) return new Node(Node::getVal(node) + 1);
    if (pos > md) {
        return new Node(Node::getL(node), update(Node::getR(node), pos, md + 1, rx));
    }
    return new Node(update(Node::getL(node), pos, lx, md), Node::getR(node));
}

int query(Node *R, Node *L, int k, int lx = -N, int rx = N) {
    if (lx == rx)
        return lx;
    int lf = Node::getVal(Node::getL(R)) - Node::getVal(Node::getL(L));
    if (lf >= k)
        return query(Node::getL(R), Node::getL(L), k, lx, md);
    return query(Node::getR(R), Node::getR(L), k - lf, md + 1, rx);
}

#undef md