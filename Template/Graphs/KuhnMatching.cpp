/*
 - Descripción:
    ~ Máximo bipartite matching con augmenting paths DFS (Kuhn).
    ~ Los vértices de ambos lados son 1-indexados.

 - Inicialización:
    ~ KuhnMatching(g, n, m) recibe la lista de adyacencia g del lado izquierdo,
      con vértices izquierdos 1, ..., n y vértices derechos 1, ..., m.
    ~ El grafo se recibe por referencia y no se copia.

 - Variables:
    ~ matching guarda el tamaño del matching máximo.
    ~ match_L[u] guarda el vértice derecho emparejado con u, o -1.
    ~ match_R[v] guarda el vértice izquierdo emparejado con v, o -1.

 - Advertencias:
    ~ El grafo debe vivir mientras se use la struct, ya que no se copia.
    ~ Para grafos grandes o densos usar Hopcroft-Karp.

 - Complejidad:
    ~ O(nk) donde k es la cantidad de aristas
    ~ Memoria: O(n + m)
*/

struct KuhnMatching {
    const vvll& g;
    ll n, m, matching, timer;
    vll match_L, match_R, vis;
    KuhnMatching(const vvll& g, ll n, ll m):
        g(g), n(n), m(m), matching(0), timer(0),
        match_L(n + 1, -1), match_R(m + 1, -1), vis(m + 1, 0) {
        for (int u = 1; u <= n; u++) {
            timer++;
            matching += dfs(u);
        }
    }

    bool dfs(ll u) {
        for (auto v : g[u]) {
            if (vis[v] == timer) continue;
            vis[v] = timer;
            if (match_R[v] == -1 || dfs(match_R[v])) {
                match_L[u] = v; match_R[v] = u;
                return true;
            }
        }
        return false;
    }
};