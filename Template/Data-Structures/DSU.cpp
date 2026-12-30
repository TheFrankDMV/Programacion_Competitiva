/*
 - Descripción:
    ~ Disjoint Set Union (DSU) / Union-Find para mantener componentes conexas.
    ~ Los índices son 1-indexados.

 - Inicialización:
    ~ DSU(n) inicializa los elementos 1, ..., n, cada uno en su propia componente.

 - Funciones:
    ~ find(u) devuelve el representante de la componente de u.
    ~ unite(u, v) une las componentes de u y v. Devuelve true si no estaban en la misma
      componente, y false en caso contrario.
    ~ same(u, v) devuelve true si u y v están en la misma componente.
    ~ size(u) devuelve el tamaño de la componente de u.

 - Variables:
    ~ comps guarda el número actual de componentes.

 - Advertencias:
    ~ Si se elimina "path compression" o "union by size", el costo amortizado de las
      operaciones aumenta a O(log n).

 - Complejidad:
    ~ O(alpha(n)) amortizado por operación
    ~ Memoria: O(n)
*/

struct DSU {
    vll uf;
    ll comps;
    DSU(ll n): uf(n + 1, -1), comps(n) {}

    ll find(ll u) {
        if (uf[u] < 0) return u;
        return uf[u] = find(uf[u]);
    }
    bool unite(ll u, ll v) {
        u = find(u); v = find(v);
        if (u == v) return false;
        if (uf[u] > uf[v]) swap(u, v);
        uf[u] += uf[v];
        uf[v] = u;
        comps--;
        return true;
    }

    bool same(ll u, ll v) { return find(u) == find(v); }
    ll size(ll u) { return -uf[find(u)]; }
};