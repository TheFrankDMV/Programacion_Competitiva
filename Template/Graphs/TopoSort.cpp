/*
 - Descripción:
    ~ Orden topológico de un DAG usando el algoritmo de Kahn.
    ~ Los índices son 1-indexados.

 - Funciones:
    ~ topo_sort(g, n) devuelve un orden topológico del grafo dirigido g con n
      vértices. Si el grafo tiene un ciclo, devuelve un vector vacío.

 - Complejidad:
    ~ O(n + m)
    ~ Memoria extra: O(n)
*/

vll topo_sort(const vvll& g, ll n) {
    vll inDeg(n + 1), order;
    for (int u = 1; u <= n; u++) {
        for (auto v : g[u]) inDeg[v]++;
    }
    for (int u = 1; u <= n; u++) {
        if (inDeg[u] == 0) order.push_back(u);
    }
    for (int i = 0; i < ll(order.size()); i++) {
        ll u = order[i];
        for (auto v : g[u]) {
            inDeg[v]--;
            if (inDeg[v] == 0) order.push_back(v);
        }
    }
    return (ll(order.size()) == n ? order : vll());
}