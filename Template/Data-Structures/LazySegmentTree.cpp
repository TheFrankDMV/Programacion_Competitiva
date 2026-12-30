/*
 - Descripción:
    ~ Lazy Segment Tree recursivo para consultas y actualizaciones en rangos.
    ~ La versión incluida implementa suma en rango con actualizacion de adición en rango.
    ~ Los índices son 0-indexados y los rangos son semiabiertos [l, r).
    ~ La información de cada segmento se resume en Node, mientras que Tag representa
      una actualización pendiente.

 - Inicialización:
    ~ LazySegTree(n) inicializa la estructura con n elementos neutros.
    ~ LazySegTree(A) inicializa la estructura con los valores del vector A. Cada
      valor debe poder convertirse a Node. Si es necesario, se debe cambiar el
      tipo de A en el constructor y en build.

 - Funciones:
    ~ set(pos, val) asigna Node val en la posición pos.
    ~ apply(l, r, tag) aplica Tag tag a todos los elementos del rango [l, r).
    ~ query(l, r) devuelve el resultado de combinar el rango [l, r) en orden.
    ~ get(pos) devuelve el valor en la posición pos.
    ~ all() devuelve el resultado de combinar todos los elementos.

 - Advertencias:
    ~ Node debe definir merge(a, b), el valor neutro Node() y apply(node, tag, len).
    ~ Tag debe definir el update vacío Tag() y compose(prev, next). La composición
      debe representar aplicar primero prev y después next.
    ~ Si se necesitan varios tipos de lazy segment trees simultáneamente, conviene
      sacar Node y Tag de la estructura y convertirla en template<class Node, class Tag>

 - Complejidad:
    ~ O(n) construir
    ~ O(log n) set, apply, query, get
    ~ O(1) all
    ~ Memoria: O(n)
*/

struct LazySegTree {
    struct Tag {
        ll add;
        Tag(): add(0) {}
        Tag(ll x): add(x) {}

        static Tag compose(const Tag& prev, const Tag& next) {
            return Tag(prev.add + next.add);
        }
    };

    struct Node {
        ll sum;
        Node(): sum(0) {}
        Node(ll x): sum(x) {}

        static Node merge(const Node& a, const Node& b) {
            return Node(a.sum + b.sum);
        }
        static Node apply(const Node& node, const Tag& tag, ll len) {
            return Node(node.sum + tag.add * len);
        }
    };

    ll sz;
    vector<Node> tree;
    vector<Tag> lazy;
    vector<char> active;
    LazySegTree(ll n) {
        sz = 1;
        while (sz < n) sz *= 2;
        tree.assign(2 * sz, Node());
        lazy.assign(2 * sz, Tag());
        active.assign(2 * sz, false);
    }

    void apply_tag(ll x, ll lx, ll rx, const Tag& tag) {
        tree[x] = Node::apply(tree[x], tag, rx - lx);
        if (active[x]) lazy[x] = Tag::compose(lazy[x], tag);
        else lazy[x] = tag;
        active[x] = true;
    }
    void push(ll x, ll lx, ll rx) {
        if (!active[x] || rx - lx == 1) return;
        ll mx = (lx + rx) / 2;
        apply_tag(2 * x + 1, lx, mx, lazy[x]);
        apply_tag(2 * x + 2, mx, rx, lazy[x]);
        lazy[x] = Tag();
        active[x] = false;
    }

    LazySegTree(const vll& A): LazySegTree(ll(A.size())) {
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
            lazy[x] = Tag();
            active[x] = false;
            return;
        }
        push(x, lx, rx);
        ll mx = (lx + rx) / 2;
        if (pos < mx) set(pos, val, 2 * x + 1, lx, mx);
        else set(pos, val, 2 * x + 2, mx, rx);
        tree[x] = Node::merge(tree[2 * x + 1], tree[2 * x + 2]);
    }

    void apply(ll l, ll r, Tag tag) { apply(l, r, tag, 0, 0, sz); }
    void apply(ll l, ll r, Tag tag, ll x, ll lx, ll rx) {
        if (r <= lx || rx <= l) return;
        if (l <= lx && rx <= r) {
            apply_tag(x, lx, rx, tag);
            return;
        }
        push(x, lx, rx);
        ll mx = (lx + rx) / 2;
        apply(l, r, tag, 2 * x + 1, lx, mx);
        apply(l, r, tag, 2 * x + 2, mx, rx);
        tree[x] = Node::merge(tree[2 * x + 1], tree[2 * x + 2]);
    }

    Node query(ll l, ll r) { return query(l, r, 0, 0, sz); }
    Node query(ll l, ll r, ll x, ll lx, ll rx) {
        if (r <= lx || rx <= l) return Node();
        if (l <= lx && rx <= r) return tree[x];
        push(x, lx, rx);
        ll mx = (lx + rx) / 2;
        return Node::merge(query(l, r, 2 * x + 1, lx, mx), query(l, r, 2 * x + 2, mx, rx));
    }

    Node get(ll pos) { return query(pos, pos + 1); }
    Node all() const { return tree[0]; }
};