/*
 - Descripción:
    ~ Segment tree lazy persistente recursivo para consultas y actualizaciones en
      rangos.
    ~ La versión incluida implementa suma en rango con actualización de adición
      en rango.
    ~ Los índices son 0-indexados y los rangos son semiabiertos [l, r).
    ~ La información de cada segmento se resume en Data, mientras que Tag
      representa una actualización pendiente.

 - Inicialización:
    ~ LazyPersistentSegTree(n) crea una versión sparse inicialmente vacía. Las
      posiciones no actualizadas se consideran Data().
    ~ LazyPersistentSegTree(A) inicializa la estructura con los valores del
      vector A. Cada valor debe poder convertirse a Data. Si es necesario, se
      debe cambiar el tipo de A en el constructor y en build.
    ~ La versión 0 representa la versión inicial.

 - Funciones:
    ~ set(id, pos, val) asigna Data val en la posición pos de la versión id.
    ~ apply(id, l, r, tag) aplica Tag tag al rango [l, r) de la versión id.
    ~ query(id, l, r) devuelve el resultado de combinar el rango [l, r) en orden.
    ~ clone(id) crea una versión independiente con el mismo contenido al final de
      las versiones.

 - Advertencias:
    ~ Data debe definir merge(a, b), el valor neutro Data() y apply(data, tag,
      len).
    ~ Tag debe definir el update vacío Tag() y compose(prev, next). La
      composición debe representar aplicar primero prev y después next.
    ~ En caso de TLE/MLE considerar inicializar con vector A, reservar tree/root
      manualmente o cambiar los valores de Data a int.
      
 - Complejidad:
    ~ O(1) construir sparse
    ~ O(n) construir con A
    ~ O(log n) set, apply y query
    ~ O(1) clone
    ~ Memoria: O(n + q log n) después de q updates
*/

struct LazyPersistentSegTree {
    struct Tag {
        ll add;
        Tag(): add(0) {}
        Tag(ll x): add(x) {}

        static Tag compose(const Tag& prev, const Tag& next) {
            return Tag(prev.add + next.add);
        }
    };

    struct Data {
        ll sum;
        Data(): sum(0) {}
        Data(ll x): sum(x) {}

        static Data merge(const Data& a, const Data& b) {
            return Data(a.sum + b.sum);
        }
        static Data apply(const Data& data, const Tag& tag, ll len) {
            return Data(data.sum + tag.add * len);
        }
    };

    struct Node {
        ll l_child = 0, r_child = 0;
        Data val;
        Tag tag;
        bool active = false;
    };

    ll sz;
    vector<Node> tree;
    vll root;
    LazyPersistentSegTree(ll n) {
        sz = 1;
        while (sz < n) sz *= 2;
        tree.emplace_back();
        root.push_back(0);
    }

    ll new_node(ll u = -1) {
        if (u == -1) tree.emplace_back();
        else tree.push_back(tree[u]);
        return ll(tree.size()) - 1;
    }

    LazyPersistentSegTree(const vll& A): LazyPersistentSegTree(ll(A.size())) {
        build(A, 0, 0, sz);
    }
    void build(const vll& A, ll x, ll lx, ll rx) {
        if (rx - lx == 1) {
            tree[x].val = (lx < ll(A.size()) ? Data(A[lx]) : Data());
            return;
        }
        ll m = (lx + rx) / 2;
        tree[x].l_child = new_node();
        tree[x].r_child = new_node();
        build(A, tree[x].l_child, lx, m);
        build(A, tree[x].r_child, m, rx);
        tree[x].val = Data::merge(tree[tree[x].l_child].val, tree[tree[x].r_child].val);
    }

    void apply_tag(ll x, ll lx, ll rx, const Tag& tag) {
        tree[x].val = Data::apply(tree[x].val, tag, rx - lx);
        if (tree[x].active) tree[x].tag = Tag::compose(tree[x].tag, tag);
        else tree[x].tag = tag;
        tree[x].active = true;
    }
    ll apply_copy(ll x, ll lx, ll rx, const Tag& tag) {
        ll nx = new_node(x);
        apply_tag(nx, lx, rx, tag);
        return nx;
    }
    void push(ll x, ll lx, ll rx) {
        if (!tree[x].active || rx - lx == 1) return;
        ll m = (lx + rx) / 2;
        ll lc = tree[x].l_child, rc = tree[x].r_child;
        Tag tag = tree[x].tag;
        tree[x].l_child = apply_copy(lc, lx, m, tag);
        tree[x].r_child = apply_copy(rc, m, rx, tag);
        tree[x].tag = Tag();
        tree[x].active = false;
    }

    void set(ll id, ll pos, Data val) { root[id] = set(pos, val, root[id], 0, sz); }
    ll set(ll pos, Data val, ll x, ll lx, ll rx) {
        ll nx = new_node(x);
        if (rx - lx == 1) {
            tree[nx].val = val;
            tree[nx].tag = Tag();
            tree[nx].active = false;
            return nx;
        }
        push(nx, lx, rx);
        ll m = (lx + rx) / 2;
        if (pos < m) tree[nx].l_child = set(pos, val, tree[nx].l_child, lx, m);
        else tree[nx].r_child = set(pos, val, tree[nx].r_child, m, rx);
        tree[nx].val = Data::merge(tree[tree[nx].l_child].val, tree[tree[nx].r_child].val);
        return nx;
    }

    void apply(ll id, ll l, ll r, Tag tag) { root[id] = apply(l, r, tag, root[id], 0, sz); }
    ll apply(ll l, ll r, Tag tag, ll x, ll lx, ll rx) {
        if (r <= lx || rx <= l) return x;
        ll nx = new_node(x);
        if (l <= lx && rx <= r) {
            apply_tag(nx, lx, rx, tag);
            return nx;
        }
        push(nx, lx, rx);
        ll m = (lx + rx) / 2;
        tree[nx].l_child = apply(l, r, tag, tree[nx].l_child, lx, m);
        tree[nx].r_child = apply(l, r, tag, tree[nx].r_child, m, rx);
        tree[nx].val = Data::merge(tree[tree[nx].l_child].val, tree[tree[nx].r_child].val);
        return nx;
    }

    Data query(ll id, ll l, ll r) const { return query(l, r, root[id], 0, sz, Tag()); }
    Data query(ll l, ll r, ll x, ll lx, ll rx, const Tag& carry) const {
        if (r <= lx || rx <= l) return Data();
        if (l <= lx && rx <= r) return Data::apply(tree[x].val, carry, rx - lx);
        Tag new_carry = carry;
        if (tree[x].active) new_carry = Tag::compose(tree[x].tag, carry);
        ll m = (lx + rx) / 2;
        return Data::merge(query(l, r, tree[x].l_child, lx, m, new_carry),
                           query(l, r, tree[x].r_child, m, rx, new_carry));
    }

    void clone(ll id) { root.push_back(root[id]); }
};