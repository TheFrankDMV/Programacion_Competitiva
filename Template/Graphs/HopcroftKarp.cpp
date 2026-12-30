/*
 - Descripción:
    ~ Máximo bipartite matching con el algoritmo de Hopcroft-Karp.
    ~ Los vértices de ambos lados son 1-indexados.

 - Inicialización:
    ~ HopcroftKarp(g, n, m) recibe la lista de adyacencia g del lado izquierdo,
      con vértices izquierdos 1, ..., n y vértices derechos 1, ..., m.
    ~ El grafo se recibe por referencia y no se copia.

 - Variables:
    ~ matching guarda el tamaño del matching máximo.
    ~ match_L[u] guarda el vértice derecho emparejado con u, o -1.
    ~ match_R[v] guarda el vértice izquierdo emparejado con v, o -1.

 - Advertencias:
    ~ El grafo debe vivir mientras se use la struct, ya que no se copia.

 - Complejidad:
    ~ O(k sqrt(n + m)) donde k es la cantidad de aristas
    ~ Memoria: O(n + m)
*/

struct HopcroftKarp {
    const vvll& g;
    ll n, m, matching;
    vll match_L, match_R, dist, q;
    HopcroftKarp(const vvll& g, ll n, ll m):
        g(g), n(n), m(m), matching(0), match_L(n + 1, -1),
        match_R(m + 1, -1), dist(n + 1), q(n + 1) {
        while (bfs()) {
            for (int u = 1; u <= n; u++) {
                if (match_L[u] == -1) matching += dfs(u);
            }
        }
    }

    bool bfs() {
        fill(dist.begin(), dist.end(), -1);
        ll head = 0, tail = 0;
        for (int u = 1; u <= n; u++) {
            if (match_L[u] == -1) {
                dist[u] = 0; q[tail++] = u;
            }
        }
        bool found = false;
        while (head < tail) {
            ll u = q[head++];
            for (auto v : g[u]) {
                ll w = match_R[v];
                if (w == -1) found = true;
                else if (dist[w] == -1) {
                    dist[w] = dist[u] + 1;
                    q[tail++] = w;
                }
            }
        }
        return found;
    }
    bool dfs(ll u) {
        for (auto v : g[u]) {
            ll w = match_R[v];
            if (w == -1 || (dist[w] == dist[u] + 1 && dfs(w))) {
                match_L[u] = v; match_R[v] = u;
                return true;
            }
        }
        dist[u] = -1;
        return false;
    }
};