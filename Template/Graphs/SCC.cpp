/*
 - Descripción:
    ~ Strongly Connected Components (SCC) usando el algoritmo de Tarjan.
    ~ Los índices son 1-indexados.
    ~ Los IDs de las componentes quedan en orden topológico del grafo condensado.

 - Inicialización:
    ~ SCC(g, n) calcula las componentes del grafo dirigido g con vértices 1, ..., n.
    ~ g debe ser una lista de adyacencia con espacio para los vértices [1,n].
    ~ El grafo se recibe por referencia y no se copia.

 - Funciones:
    ~ condensation() construye el dag del grafo comprimido sin repetir aristas y
      también crea la lista de nodos por componente.

 - Variables:
    ~ comp[v] guarda el ID de la componente de v.
    ~ comps guarda el número de componentes.
    ~ nodes[c] guarda los vértices originales de la componente c.
    ~ dag guarda la lista de adyacencia del grafo condensado.

 - Advertencias:
    ~ El grafo debe vivir mientras se use la struct, ya que no se copia.

 - Complejidad:
    ~ O(n + m) constructor y condensation()
    ~ Memoria extra: O(n), sin contar nodes y dag
*/

struct SCC {
    const vvll& g;
    vll comp, tin, low, stk;
    vector<char> vis;
    ll timer, comps;

    SCC(const vvll& g, ll n):
        g(g), comp(n + 1, -1), tin(n + 1, -1), low(n + 1),
        vis(n + 1, false), timer(0), comps(0) {
        for (int u = 1; u <= n; u++) if (tin[u] == -1) dfs(u);
        for (int u = 1; u <= n; u++) comp[u] = comps - comp[u];
    }
    void dfs(ll u) {
        tin[u] = low[u] = timer++;
        stk.push_back(u);
        vis[u] = true;
        for (auto v : g[u]) {
            if (tin[v] == -1) {
                dfs(v);
                low[u] = min(low[u], low[v]);
            } else if (vis[v]) {
                low[u] = min(low[u], tin[v]);
            }
        }
        if (low[u] == tin[u]) {
            while (true) {
                auto v = stk.back(); stk.pop_back();
                vis[v] = false;
                comp[v] = comps;
                if (v == u) break;
            }
            comps++;
        }
    }

    vvll nodes, dag;
    void condensation() {
        nodes.assign(comps + 1, {});
        dag.assign(comps + 1, {});
        for (int u = 1; u < int(comp.size()); u++) nodes[comp[u]].push_back(u);
        vll seen(comps + 1, -1);
        for (int cu = 1; cu <= comps; cu++) {
            for (int u : nodes[cu]) {
                for (int v : g[u]) {
                    ll cv = comp[v];
                    if (cu == cv || seen[cv] == cu) continue;
                    seen[cv] = cu;
                    dag[cu].push_back(cv);
                }
            }
        }
    }
};