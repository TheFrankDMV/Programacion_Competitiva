/*
 - Descripción:
    ~ Camino/circuito euleriano usando el algoritmo de Hierholzer.
    ~ Sirve para grafos dirigidos y no dirigidos. Los vértices son 1-indexados
      y los ids de las aristas son 0-indexados.

 - Funciones:
    ~ euler_walk(g, n, m, s) regresa los vértices de una caminata euleriana que
      empiece en s, o un vector vacío si no existe.
    ~ g[u] debe guardar pares {v, id}. En grafos dirigidos solo van las aristas
      salientes, en no dirigidos cada arista va en ambas direcciones con el mismo id.
    ~ Los ids de las aristas deben cubrir el rango [0, m).

 - Advertencias:
    ~ En un circuito euleriano, s puede ser cualquier vértice con aristas.
    ~ En un camino euleriano de un grafo dirigido, s debe ser el vértice
      con (outDeg - inDeg) = 1.
    ~ En un camino euleriano de un grafo no dirigido, s debe ser
      uno de los vértices de grado impar.
    ~ Si s no cumple la condición, puede regresar vacío aunque exista un
      camino euleriano empezando en otro vértice.
    ~ Para recuperar los ids de las aristas, guarda también .second en stk y ret.

 - Complejidad:
    ~ O(n + m)
    ~ Memoria: O(n + m)
*/

vll euler_walk(const vector<vpll>& g, ll n, ll m, ll s) {
    vll D(n + 1), ptrs(n + 1), used(m), ret, stk{s};
    D[s]++;
    while (!stk.empty()) {
        ll u = stk.back(), &ptr = ptrs[u];
        if (ptr == ll(g[u].size())) {
            ret.push_back(u); stk.pop_back();
            continue;
        }
        auto [v, id_e] = g[u][ptr++];
        if (!used[id_e]) {
            D[u]--; D[v]++;
            used[id_e] = true;
            stk.push_back(v);
        }
    }
    for (auto u : D) if (u < 0 || ll(ret.size()) != m + 1) return {};
    return {ret.rbegin(), ret.rend()};
}