/*
 - Descripción:
    ~ Block-Cut Tree (round-square tree) de un grafo no dirigido, encuentra los
      puntos de articulación y comprime las componentes biconexas en un árbol/bosque
      bipartito de vértices originales y bloques.
    ~ Los vértices son 1-indexados.

 - Inicialización:
    ~ BlockCutTree(g, n) construye la compresión del grafo con vértices 1, ..., n.
    ~ g[u] debe guardar pares {v, id}, las aristas deben aparecer en ambas direcciones
      con el mismo id.

 - Variables:
    ~ is_articulation[v] indica si v es un punto de articulación.
    ~ nodes[b] guarda los vértices originales del bloque b, los IDs van de 1 a blocks.
    ~ tree guarda el block-cut tree, el bloque b usa el nodo n + b.
    ~ blocks guarda el número de bloques.

 - Advertencias:
    ~ Las aristas repetidas se manejan correctamente, mientras tengan ids distintos.

 - Complejidad:
    ~ O(n + m)
    ~ Memoria: O(n + m)
*/

struct BlockCutTree {
    struct Edge {
        ll u, v, id;
    };

    vector<char> is_articulation;
    vll tin, low, in_block;
    vvll nodes, tree;
    vector<Edge> edge_stack;
    ll timer = 0, blocks = 0;

    BlockCutTree(const vector<vpll>& g, ll n):
        is_articulation(n + 1, false), tin(n + 1, -1), low(n + 1), in_block(n + 1), nodes(1) {
        for (int u = 1; u <= n; u++) if (tin[u] == -1) dfs(u, -1, g);
        for (int u = 1; u <= n; u++) {
            if (!in_block[u]) nodes.push_back({u}), blocks++;
        }
        tree.assign(n + blocks + 1, {});
        for (int b = 1; b <= blocks; b++) {
            for (auto u : nodes[b]) {
                tree[u].push_back(n + b);
                tree[n + b].push_back(u);
            }
        }
    }

    void dfs(ll u, ll anc_e, const vector<vpll>& g) {
        tin[u] = low[u] = timer++;
        ll children = 0;
        for (auto [v, id] : g[u]) {
            if (id == anc_e || u == v) continue;
            if (tin[v] != -1) {
                if (tin[v] < tin[u]) {
                    edge_stack.push_back({u, v, id});
                    low[u] = min(low[u], tin[v]);
                }
                continue;
            }
            children++; edge_stack.push_back({u, v, id});
            dfs(v, id, g);
            low[u] = min(low[u], low[v]);
            if (low[v] >= tin[u]) {
                if (anc_e != -1) is_articulation[u] = true;
                pop_block(id);
            }
        }
        if (anc_e == -1 && children > 1) is_articulation[u] = true;
    }

    void add_vertex(ll u, vll& block) {
        if (in_block[u] == blocks) return;
        in_block[u] = blocks;
        block.push_back(u);
    }
    void pop_block(ll lst_e) {
        blocks++;
        vll block;
        while (true) {
            auto [u, v, id] = edge_stack.back();
            edge_stack.pop_back();
            add_vertex(u, block); add_vertex(v, block);
            if (id == lst_e) break;
        }
        nodes.push_back(block);
    }
};