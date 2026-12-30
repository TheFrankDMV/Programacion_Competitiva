/*
 - Descripción:
    ~ Maxflow con el algoritmo de Dinic usando capacity scaling.
    ~ También permite recuperar el corte mínimo después de calcular el flujo.
    ~ Los índices son 1-indexados.

 - Inicialización:
    ~ Dinic(n) crea una red vacía con vértices 1, ..., n.

 - Funciones:
    ~ add_edge(u, v, cap) agrega una arista dirigida u -> v con capacidad cap.
      Regresa el índice de la arista u -> v en g[u]. Si u == v no agrega nada y regresa -1.
    ~ max_flow(s, t) calcula el flujo máximo de s a t.
    ~ left_of_mincut(u) indica si u quedó del lado de s en el corte mínimo.
      Solo es válido después de max_flow(s, t).

 - Variables:
    ~ g[u] guarda las aristas residuales de u.
    ~ Edge::flow() devuelve el flujo que pasa por esa arista.

 - Advertencias:
    ~ max_flow modifica la red. Si se necesita correr varias veces hay que reconstruirla.
    ~ Para recuperar los caminos, hacer dfs desde s por aristas con flow() > 0.

 - Complejidad:
    ~ O(nm log u), donde u es la capacidad máxima
    ~ O(m sqrt(n)) en redes de bipartite matching
    ~ O(m min(sqrt(m), n^(2/3))) en grafos unitarios
    ~ Memoria: O(n + m)
*/

struct Dinic {
    struct Edge {
        ll v, back, cap, full;
        ll flow() const { return max(full - cap, 0ll); }
    };

    vector<vector<Edge>> g;
    vll lvl, ptr, q;
    ll max_cap;
    Dinic(ll n): g(n + 1), lvl(n + 1), ptr(n + 1), q(n + 1), max_cap(0) {}

    ll add_edge(ll u, ll v, ll cap) {
        if (u == v) return -1;
        ll id_to = ll(g[u].size()), id_rev = ll(g[v].size());
        g[u].push_back({v, id_rev, cap, cap});
        g[v].push_back({u, id_to, 0, 0});
        max_cap = max(max_cap, cap);
        return id_to;
    }

    ll dfs(ll u, ll t, ll f) {
        if (u == t || f == 0) return f;
        for (auto& i = ptr[u]; i < ll(g[u].size()); i++) {
            Edge& e = g[u][i];
            if (lvl[e.v] != lvl[u] + 1) continue;
            ll p = dfs(e.v, t, min(f, e.cap));
            if (p == 0) continue;
            e.cap -= p; g[e.v][e.back].cap += p;
            return p;
        }
        return 0;
    }
    bool bfs(ll s, ll t, ll min_cap) {
        fill(lvl.begin(), lvl.end(), -1);
        ll head = 0, tail = 0;
        q[tail++] = s; lvl[s] = 0;
        while (head < tail && lvl[t] == -1) {
            ll u = q[head++];
            for (auto& e : g[u]) {
                if (e.cap >= min_cap && lvl[e.v] == -1) {
                    lvl[e.v] = lvl[u] + 1;
                    q[tail++] = e.v;
                }
            }
        }
        return lvl[t] != -1;
    }

    ll max_flow(ll s, ll t) {
        ll flow = 0;
        ll bits = (max_cap == 0 ? 1 : 64 - __builtin_clzll(max_cap));
        for (int i = 0; i < bits; i++) {
            ll min_cap = 1ll << (bits - 1 - i);
            while (bfs(s, t, min_cap)) {
                fill(ptr.begin(), ptr.end(), 0);
                while (ll p = dfs(s, t, LLONG_MAX)) flow += p;
            }
        }
        return flow;
    }

    bool left_of_mincut(ll u) const { return lvl[u] != -1; }
};