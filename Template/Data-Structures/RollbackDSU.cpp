/*
 - Descripción:
    ~ Disjoint Set Union (DSU) con rollback para mantener componentes conexas y
      deshacer unions en orden inverso al que se hicieron.
    ~ Los índices son 1-indexados.

 - Inicialización:
    ~ RollbackDSU(n) inicializa los elementos 1, ..., n, cada uno en su propia componente.

 - Funciones:
    ~ find(u) devuelve el representante de la componente de u.
    ~ unite(u, v) une las componentes de u y v. Devuelve true si no estaban en la misma
      componente, y false en caso contrario.
    ~ same(u, v) devuelve true si u y v están en la misma componente.
    ~ size(u) devuelve el tamaño de la componente de u.
    ~ snapshot() devuelve un entero que representa el momento actual.
    ~ rollback(snap) regresa la estructura al momento snap, deshaciendo las unions posteriores.

 - Variables:
    ~ comps guarda el número actual de componentes.

 - Advertencias:
    ~ Una vez usado rollback(snap), los tiempos guardados después de snap dejan de ser válidos.
    ~ Al no usar path compression, find es más lento que en el DSU normal.

 - Complejidad:
    ~ O(log n) unite, find, same y size
    ~ O(1) snapshot
    ~ O(k) rollback, donde k es el número de unions deshechas
    ~ Memoria: O(n + u), donde u es el número de unions guardadas
*/

struct RollbackDSU {
    vll uf;
    vpll stk;
    ll comps;
    RollbackDSU(ll n): uf(n + 1, -1), comps(n) {}

    ll find(ll u) const {
        if (uf[u] < 0) return u;
        return find(uf[u]);
    }
    bool unite(ll u, ll v) {
        u = find(u); v = find(v);
        if (u == v) return false;
        if (uf[u] > uf[v]) swap(u, v);
        stk.push_back({u, uf[u]});
        stk.push_back({v, uf[v]});
        uf[u] += uf[v];
        uf[v] = u;
        comps--;
        return true;
    }

    bool same(ll u, ll v) const { return find(u) == find(v); }
    ll size(ll u) const { return -uf[find(u)]; }

    ll snapshot() const { return ll(stk.size()); }
    void rollback(ll snap) {
        while (ll(stk.size()) > snap) {
            auto [u, val_u] = stk.back(); stk.pop_back();
            uf[u] = val_u;
            auto [v, val_v] = stk.back(); stk.pop_back();
            uf[v] = val_v;
            comps++;
        }
    }
};