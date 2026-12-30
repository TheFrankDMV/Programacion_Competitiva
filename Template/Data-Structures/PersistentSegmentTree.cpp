/*
 - Descripción:
    ~ Segment tree persistente recursivo para consultas en rangos y
      actualizaciones de punto.
    ~ La versión incluida implementa suma en rango con asignación de punto.
    ~ Los índices son 0-indexados y los rangos son semiabiertos [l, r).
    ~ La información de cada segmento se resume en Data, y la operación puede ser
      cualquier monoide asociativo con elemento neutro (no necesita ser conmutativa).

 - Inicialización:
    ~ PersistentSegTree(n) crea una versión sparse inicialmente vacía. Las
      posiciones no actualizadas se consideran Data().
    ~ PersistentSegTree(A) inicializa la estructura con los valores del vector A.
      Cada valor debe poder convertirse a Data. Si es necesario, se debe cambiar
      el tipo de A en el constructor y en build.
    ~ La versión 0 representa la versión inicial.

 - Funciones:
    ~ set(id, pos, val) asigna Data val en la posición pos de la versión id.
    ~ query(id, l, r) devuelve el resultado de combinar el rango [l, r) en orden.
    ~ clone(id) crea una versión independiente con el mismo contenido que la version id
      al final de las versiones.

 - Advertencias:
    ~ Data debe definir merge(a, b) y el valor neutro Data().
    ~ En caso de TLE/MLE considerar inicializar con vector A, reservar tree/root
      manualmente o cambiar los valores de Data a int.

 - Complejidad:
    ~ O(1) construir sparse
    ~ O(n) construir con A
    ~ O(log n) set y query
    ~ O(1) clone
    ~ Memoria: O(n + q log n) después de q sets
*/

struct PersistentSegTree {
    struct Data {
        ll sum;
        Data(): sum(0) {}
        Data(ll x): sum(x) {}

        static Data merge(const Data& a, const Data& b) {
            return Data(a.sum + b.sum);
        }
    };

    struct Node {
        ll l_child = 0, r_child = 0;
        Data val;
    };

    ll sz;
    vector<Node> tree;
    vll root;
    PersistentSegTree(ll n) {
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

    PersistentSegTree(const vll& A): PersistentSegTree(ll(A.size())) {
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

    void set(ll id, ll pos, Data val) { root[id] = set(pos, val, root[id], 0, sz); }
    ll set(ll pos, Data val, ll x, ll lx, ll rx) {
        ll nx = new_node(x);
        if (rx - lx == 1) {
            tree[nx].val = val;
            return nx;
        }
        ll m = (lx + rx) / 2;
        if (pos < m) tree[nx].l_child = set(pos, val, tree[x].l_child, lx, m);
        else tree[nx].r_child = set(pos, val, tree[x].r_child, m, rx);
        tree[nx].val = Data::merge(tree[tree[nx].l_child].val, tree[tree[nx].r_child].val);
        return nx;
    }

    Data query(ll id, ll l, ll r) const { return query(l, r, root[id], 0, sz); }
    Data query(ll l, ll r, ll x, ll lx, ll rx) const {
        if (r <= lx || rx <= l) return Data();
        if (l <= lx && rx <= r) return tree[x].val;
        ll m = (lx + rx) / 2;
        return Data::merge(query(l, r, tree[x].l_child, lx, m), query(l, r, tree[x].r_child, m, rx));
    }

    void clone(ll id) { root.push_back(root[id]); }
};