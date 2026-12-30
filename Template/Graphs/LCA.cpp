/*
 - Descripción:
    ~ Lowest Common Ancestor (LCA) usando Euler tour y Sparse Table.
    ~ Los índices son 1-indexados.

 - Requerimientos:
    ====> SparseTable

 - Inicialización:
    ~ LCA(g, n, root) construye la estructura para el árbol g con n vértices
       usando root como raíz.

 - Funciones:
    ~ lca(u, v) devuelve el ancestro común más profundo de u y v.

 - Complejidad:
    ~ O(n log n) construir
    ~ O(1) lca
    ~ Memoria: O(n log n)
*/

struct LCA {
    vll tin, path, ret;
    ll timer;
    SparseTable rmq;

    LCA(const vvll& g, ll n, ll root):
        tin(n + 1), timer(0),
        rmq((dfs(g, root, 0), ret)) {}
    void dfs(const vvll& g, ll u, ll p) {
        tin[u] = timer++;
        for (auto v : g[u]) {
            if (v == p) continue;
            path.push_back(u);
            ret.push_back(tin[u]);
            dfs(g, v, u);
        }
    }

    ll lca(ll u, ll v) const {
        if (u == v) return u;
        auto [l, r] = minmax(tin[u], tin[v]);
        return path[rmq.query(l, r)];
    }
    // ll dist(ll u, ll v) const {
    //     ll w = lca(u, v);
    //     return h[u] + h[v] - 2 * h[w];
    // }
};