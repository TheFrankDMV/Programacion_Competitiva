/*
 - Descripción:
    ~ Heavy-Light Decomposition de un árbol. Convierte caminos y subárboles en intervalos
      sobre un arreglo base.
    ~ Incluye un LazySegTree interno para operar sobre valores de vértices.
    ~ Los vértices son 1-indexados y las posiciones tin del arreglo base son 0-indexadas.

 - Requerimientos:
    ====> LazySegTree

 - Inicialización:
    ~ HLD(g, n, root = 1) construye la descomposición del árbol g con n vértices.
    ~ El árbol debe ser conexo y no dirigido.
    ~ El LazySegTree interno inicia con valores neutros.

 - Funciones:
    ~ process_path(u, v, op, edges_values = false) llama op(l, r) con intervalos
      semiabiertos del arreglo base que cubren el camino. Si edges_values es true,
      se interpretan valores de aristas y se excluye el lca.
    ~ set(u, val) asigna el valor del vértice u en el LazySegTree interno.
    ~ apply(u, v, tag) aplica tag a todos los vértices del camino de u a v.
    ~ query(u, v) devuelve el Node resultante de combinar los vértices del camino.
    ~ apply_subtree(u, tag) aplica tag a todo el subárbol de u.

 - Variables:
    ~ tin[u] guarda la posición de u en el arreglo base.
    ~ anc[u], head[u] y sz[u] describen la descomposición.
    ~ Para aristas, el valor de la arista anc[u] -> u debe guardarse en tin[u].
    ~ st es el LazySegTree interno.

 - Advertencias:
    ~ Los intervalos de process_path no necesariamente vienen en orden del camino.
      Usarlo directamente para operaciones conmutativas como suma, min, max o gcd.
    ~ apply y query trabajan sobre valores de vértices. Para aristas hay que usar
      process_path manualmente con edges_values = true.

 - Complejidad:
    ~ O(n) construir
    ~ O(log n) set y apply_subtree
    ~ O(log^2 n) en apply y query
    ~ Memoria: O(n)
*/

struct HLD {
    const vvll& g;
    vll anc, heavy, head, tin, sz;
    LazySegTree st;
    ll timer;
    HLD(const vvll& g, ll n, ll root = 1):
        g(g), anc(n + 1), heavy(n + 1, -1), head(n + 1), tin(n + 1), sz(n + 1), st(n) {
        anc[root] = timer = 0;
        dfs_sz(root, 0); dfs_hld(root, root);
    }

    void dfs_sz(ll u, ll p) {
        sz[u] = 1;
        ll best = 0;
        for (auto v : g[u]) {
            if (v == p) continue;
            anc[v] = u;
            dfs_sz(v, u); sz[u] += sz[v];
            if (sz[v] > best) {
                best = sz[v]; heavy[u] = v;
            }
        }
    }
    void dfs_hld(ll u, ll chain) {
        head[u] = chain; tin[u] = timer++;
        if (heavy[u] != -1) dfs_hld(heavy[u], chain);
        for (auto v : g[u]) {
            if (anc[v] == u && v != heavy[u]) dfs_hld(v, v);
        }
    }

    template<class B>
    void process_path(ll u, ll v, B op, bool edges_values = false) const {
        for (;; v = anc[head[v]]) {
            if (tin[u] > tin[v]) swap(u, v);
            if (head[u] == head[v]) break;
            op(tin[head[v]], tin[v] + 1);
        }
        ll l = tin[u] + edges_values, r = tin[v] + 1;
        if (l < r) op(l, r);
    }

    // ll lca(ll u, ll v) const {
    //     while (head[u] != head[v]) {
    //         if (h[head[u]] < h[head[v]]) swap(u, v);
    //         u = anc[head[u]];
    //     }
    //     return h[u] < h[v] ? u : v;
    // }
    // ll dist(ll u, ll v) const {
    //     ll w = lca(u, v);
    //     return h[u] + h[v] - 2 * h[w];
    // }

    void set(ll u, LazySegTree::Node val) { st.set(tin[u], val); }
    void apply(ll u, ll v, LazySegTree::Tag tag) {
        process_path(u, v, [&](ll l, ll r) { st.apply(l, r, tag); });
    }
    LazySegTree::Node query(ll u, ll v) {
        LazySegTree::Node ret;
        process_path(u, v, [&](ll l, ll r) {
            ret = LazySegTree::Node::merge(ret, st.query(l, r));
        });
        return ret;
    }

    void apply_subtree(ll u, LazySegTree::Tag tag) {
        return st.apply(tin[u], tin[u] + sz[u], tag);
    }
};