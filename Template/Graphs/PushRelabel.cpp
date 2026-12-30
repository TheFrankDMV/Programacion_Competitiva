/*
 - Descripción:
    ~ Maxflow con Highest-Label Push-Relabel y gap heuristic.
    ~ Los índices son 1-indexados.

 - Inicialización:
    ~ PushRelabel(n) crea una red vacía con vértices 1, ..., n.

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

 - Complejidad:
    ~ O(n^2 sqrt(m))
    ~ Memoria: O(n + m)
*/

struct PushRelabel {
    struct Edge {
        ll v, back, cap, full;
        ll flow() const { return max(full - cap, 0ll); }
    };

    vector<vector<Edge>> g;
    vector<Edge*> cur;
    vvll hs;
    vll excess, height;
    PushRelabel(ll n): g(n + 1), cur(n + 1), hs(2 * n + 2), excess(n + 1), height(n + 1) {}

    ll add_edge(ll u, ll v, ll cap) {
        if (u == v) return -1;
        ll id_to = ll(g[u].size()), id_rev = ll(g[v].size());
        g[u].push_back({v, id_rev, cap, cap});
        g[v].push_back({u, id_to, 0, 0});
        return id_to;
    }

    void add_flow(Edge& e, ll flow) {
        Edge& rev = g[e.v][e.back];
        if (excess[e.v] == 0 && flow) hs[height[e.v]].push_back(e.v);
        e.cap -= flow; excess[e.v] += flow;
        rev.cap += flow; excess[rev.v] -= flow;
    }

    ll max_flow(ll s, ll t) {
        ll n = ll(g.size());
        height.assign(n, 0); excess.assign(n, 0);
        height[s] = n; excess[t] = 1;
        vll cnt(2 * n, 0);
        cnt[0] = n - 1;
        for (int i = 0; i < n; i++) cur[i] = g[i].data();
        for (Edge& e : g[s]) add_flow(e, e.cap);
        for (ll hi = 0;;) {
            while (hs[hi].empty()) if (!hi--) return -excess[s];
            ll u = hs[hi].back(); hs[hi].pop_back();
            while (excess[u] > 0) {
                if (cur[u] == g[u].data() + ll(g[u].size())) {
                    height[u] = 1e9;
                    for (Edge& e : g[u]) {
                        if (e.cap && height[u] > height[e.v] + 1) {
                            height[u] = height[e.v] + 1;
                            cur[u] = &e;
                        }
                    }
                    cnt[height[u]]++; cnt[hi]--;
                    if (cnt[hi] == 0 && hi < n) {
                        for (int i = 0; i < n; i++) {
                            if (hi < height[i] && height[i] < n) {
                                cnt[height[i]]--;
                                height[i] = n + 1;
                            }
                        }
                    }
                    hi = height[u];
                } else if (cur[u]->cap && height[u] == height[cur[u]->v] + 1) {
                    add_flow(*cur[u], min(excess[u], cur[u]->cap));
                } else cur[u]++;
            }
        }
    }

    bool left_of_mincut(ll u) const { return height[u] >= ll(g.size()); }
};