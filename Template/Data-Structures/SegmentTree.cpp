/*
 - Descripción:
    ~ Segment tree recursivo para consultas en rangos y actualizaciones de punto.
    ~ La versión incluida implementa suma en rango con actualizacion de punto.
    ~ Los índices son 0-indexados y los rangos son semiabiertos [l, r).
    ~ La información de cada segmento se resume en Node, y la operación puede ser
      cualquier monoide asociativo con elemento neutro (no necesita ser conmutativa).

 - Inicialización:
    ~ SegTree(n) inicializa la estructura con n elementos neutros.
    ~ SegTree(A) inicializa la estructura con los valores del vector A. Cada valor
      debe poder convertirse a Node. Si es necesario, se debe cambiar el tipo de A
      en el constructor y en build.

 - Funciones:
    ~ set(pos, val) asigna Node val en la posición pos.
    ~ query(l, r) devuelve el resultado de combinar el rango [l, r) en orden.
    ~ get(pos) devuelve el valor en la posición pos.
    ~ all() devuelve el resultado de combinar todos los elementos.

 - Advertencias:
    ~ Node debe definir merge(a, b) y el valor neutro Node().
    ~ Si se necesitan varios tipos de segment trees simultáneamente, conviene sacar
      Node de la estructura y convertirla en template<class Node>.

 - Complejidad:
    ~ O(n) construir
    ~ O(log n) set, get y query
    ~ O(1) all
    ~ Memoria: O(n)
*/

struct SegTree {
    struct Node {
        ll sum;
        Node(): sum(0) {}
        Node(ll x): sum(x) {}

        static Node merge(const Node& a, const Node& b) {
            return Node(a.sum + b.sum);
        }
    };

    ll sz;
    vector<Node> tree;
    SegTree(ll n) {
        sz = 1;
        while (sz < n) sz *= 2;
        tree.assign(2 * sz, Node());
    }

    SegTree(const vll& A): SegTree(ll(A.size())) {
        build(A, 0, 0, sz);
    }
    void build(const vll& A, ll x, ll lx, ll rx) {
        if (rx - lx == 1) {
            tree[x] = (lx < ll(A.size()) ? Node(A[lx]) : Node());
            return;
        }
        ll mx = (lx + rx) / 2;
        build(A, 2 * x + 1, lx, mx);
        build(A, 2 * x + 2, mx, rx);
        tree[x] = Node::merge(tree[2 * x + 1], tree[2 * x + 2]);
    }

    void set(ll pos, Node val) { set(pos, val, 0, 0, sz); }
    void set(ll pos, Node val, ll x, ll lx, ll rx) {
        if (rx - lx == 1) {
            tree[x] = val;
            return;
        }
        ll mx = (lx + rx) / 2;
        if (pos < mx) set(pos, val, 2 * x + 1, lx, mx);
        else set(pos, val, 2 * x + 2, mx, rx);
        tree[x] = Node::merge(tree[2 * x + 1], tree[2 * x + 2]);
    }

    Node query(ll l, ll r) const { return query(l, r, 0, 0, sz); }
    Node query(ll l, ll r, ll x, ll lx, ll rx) const {
        if (r <= lx || rx <= l) return Node();
        if (l <= lx && rx <= r) return tree[x];
        ll mx = (lx + rx) / 2;
        return Node::merge(query(l, r, 2 * x + 1, lx, mx), query(l, r, 2 * x + 2, mx, rx));
    }

    Node get(ll pos) const { return query(pos, pos + 1); }
    Node all() const { return tree[0]; }
};