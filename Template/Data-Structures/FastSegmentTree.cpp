/*
 - Descripción:
    ~ Segment tree iterativo para consultas en rangos y actualizaciones puntuales.
    ~ La versión incluida implementa suma en rango con actualizacion de punto.
    ~ Los índices son 0-indexados y los rangos son semiabiertos [l, r).
    ~ La información de cada segmento se resume en Node, y la operación puede ser
      cualquier monoide asociativo con elemento neutro (no necesita ser conmutativa).
    ~ Está pensado como la versión rápida y compacta del segment tree normal.

 - Inicialización:
    ~ SegTree(n) inicializa la estructura con n elementos neutros.
    ~ SegTree(A) inicializa la estructura con los valores del vector A. Cada valor
      debe poder convertirse a Node. Si es necesario, se debe cambiar el tipo de A
      en el constructor.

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
    ~ O(log n) set, query
    ~ O(1) get, all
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

    ll n, size;
    vector<Node> tree;
    SegTree(ll n): n(n) {
        size = 1;
        while (size < n) size *= 2;
        tree.assign(2 * size, Node());
    }
    SegTree(const vll& A): SegTree(ll(A.size())) {
        for (int i = 0; i < n; i++) tree[size + i] = Node(A[i]);
        for (int i = size - 1; i >= 1; i--) tree[i] = Node::merge(tree[2 * i], tree[2 * i + 1]);
    }

    void set(ll pos, Node val) {
        pos += size;
        tree[pos] = val;
        for (pos >>= 1; pos; pos >>= 1) tree[pos] = Node::merge(tree[2 * pos], tree[2 * pos + 1]);
    }
    Node query(ll l, ll r) const {
        Node left, right;
        for (l += size, r += size; l < r; l >>= 1, r >>= 1) {
            if (l & 1) left = Node::merge(left, tree[l++]);
            if (r & 1) right = Node::merge(tree[--r], right);
        }
        return Node::merge(left, right);
    }

    Node get(ll pos) const { return tree[pos + size]; }
    Node all() const { return tree[1]; }
};