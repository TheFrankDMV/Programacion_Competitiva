/*
 - Descripción:
    ~ Encuentra los puentes de un grafo no dirigido y comprime sus componentes
      2-edge-conexas en un árbol/bosque.
    ~ Los vértices son 1-indexados.

 - Inicialización:
    ~ BridgeTree(g, n, m) construye la compresión del grafo con vértices 1, ..., n.
    ~ g[u] debe guardar pares {v, id}, las aristas deben aparecer en ambas direcciones
      con el mismo id.
    ~ Los ids de las aristas son 0-indexados y deben cubrir el rango [0, m).

 - Variables:
    ~ is_bridge[i] indica si la arista i es un puente.
    ~ comp[v] guarda la componente de v; los IDs van de 1 a comps.
    ~ nodes[c] guarda los vértices originales de la componente c.
    ~ tree[c] guarda pares {vecino, id de arista original} del árbol comprimido.
    ~ comps guarda el número de componentes.

 - Advertencias:
    ~ Las aristas repetidas se manejan correctamente, mientras tengan ids distintos.

 - Complejidad:
    ~ O(n + m)
    ~ Memoria: O(n + m)
*/

struct BridgeTree {
    vector<char> is_bridge;
    vll comp, tin, low;
    vvll nodes;
    vector<vpll> tree;
    ll timer = 0, comps = 0;

    BridgeTree(const vector<vpll>& g, ll n, ll m):
        is_bridge(m), comp(n + 1), tin(n + 1, -1), low(n + 1), nodes(1), tree(1) {
        for (int u = 1; u <= n; u++) if (tin[u] == -1) dfs(u, -1, g);
        for (int u = 1; u <= n; u++) {
            if (comp[u]) continue;
            comps++;
            tree.push_back({}); nodes.push_back({});
            build_comp(u, comps, g);
        }
        for (int u = 1; u <= n; u++) {
            for (auto [v, id] : g[u]) {
                if (is_bridge[id]) tree[comp[u]].push_back({comp[v], id});
            }
        }
    }

    void dfs(ll u, ll anc_e, const vector<vpll>& g) {
        tin[u] = low[u] = timer++;
        for (auto [v, id] : g[u]) {
            if (id == anc_e) continue;
            if (tin[v] != -1) {
                low[u] = min(low[u], tin[v]);
                continue;
            }
            dfs(v, id, g);
            low[u] = min(low[u], low[v]);
            if (low[v] > tin[u]) is_bridge[id] = true;
        }
    }

    void build_comp(ll u, ll c, const vector<vpll>& g) {
        comp[u] = c; nodes[c].push_back(u);
        for (auto [v, id] : g[u]) {
            if (!comp[v] && !is_bridge[id]) build_comp(v, c, g);
        }
    }
};