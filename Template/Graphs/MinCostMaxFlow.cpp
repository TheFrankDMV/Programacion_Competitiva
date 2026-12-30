/*
 - Descripción:
    ~ Min-cost max-flow con successive shortest paths, Dijkstra y potenciales.
    ~ Calcula un flujo de costo mínimo hasta llegar a flow_limit o al flujo máximo.
    ~ Los índices son 1-indexados.

 - Inicialización:
    ~ MinCostMaxFlow(n) crea una red vacía con vértices 1, ..., n.
    ~ Las capacidades deben ser enteras no negativas.
    ~ Los costos pueden ser negativos, pero no debe haber ciclos negativos alcanzables
      en la red inicial.

 - Funciones:
    ~ add_edge(u, v, cap, cost) agrega una arista dirigida u -> v con capacidad cap
      y costo por unidad cost. Regresa el índice de la arista en g[u].
      Si u == v no agrega nada y regresa -1.
    ~ min_cost_flow(s, t, flow_limit = LLONG_MAX) regresa {flow, cost}: la cantidad enviada
      y su costo mínimo. Sin flow_limit calcula min-cost max-flow.
    ~ Edge::flow() devuelve el flujo que pasa por esa arista.

 - Advertencias:
    ~ min_cost_flow modifica la red. Si se necesita correr varias veces hay que reconstruirla.
    ~ Se requiere s != t y flow_limit no negativo.
    ~ Para recuperar los caminos, hacer dfs desde s por aristas con flow() > 0.

 - Complejidad:
    ~ O(fm log n) donde f es la cantidad de flujo enviado
    ~ O(nm log n) en matching con capacidades unitarias
    ~ Si hay costos negativos se agrega una inicialización O(nm) con Bellman-Ford
    ~ Memoria: O(n + m)
*/

#include <bits/extc++.h>

const ll INF = 2e18;

struct MinCostMaxFlow {
    struct Edge {
        ll v, back, cap, full, cost;
        ll flow() const { return full - cap; }
    };

    vector<vector<Edge>> g;
    bool negative_costs;
    MinCostMaxFlow(ll n): g(n + 1), negative_costs(false) {}

    ll add_edge(ll u, ll v, ll cap, ll cost) {
        if (u == v) return -1;
        ll id_to = ll(g[u].size()), id_rev = ll(g[v].size());
        g[u].push_back({v, id_rev, cap, cap, cost});
        g[v].push_back({u, id_to, 0, 0, -cost});
        negative_costs |= (cost < 0);
        return id_to;
    }

    pll min_cost_flow(ll s, ll t, ll flow_limit = LLONG_MAX) {
        ll n = ll(g.size());
        vll pi(n, 0), dist(n), anc_v(n), anc_e(n), vis(n);
        if (negative_costs) {
            fill(pi.begin(), pi.end(), INF);
            pi[s] = 0;
            for (int i = 0; i < n; i++) {
                bool changed = false;
                for (int u = 0; u < n; u++) {
                    if (pi[u] == INF) continue;
                    for (auto& e : g[u]) {
                        if (e.cap && pi[e.v] > pi[u] + e.cost) {
                            pi[e.v] = pi[u] + e.cost;
                            changed = true;
                        }
                    }
                }
                if (!changed) break;
            }
        }

        ll total_flow = 0, total_cost = 0;
        while (total_flow < flow_limit) {
            fill(dist.begin(), dist.end(), INF); fill(vis.begin(), vis.end(), false);
            __gnu_pbds::priority_queue<pll> pq;
            vector<decltype(pq)::point_iterator> its(n);
            dist[s] = 0; its[s] = pq.push({0, s});
            while (!pq.empty()) {
                ll u = pq.top().second; pq.pop();
                if (vis[u]) continue;
                vis[u] = true;
                ll base = dist[u] + pi[u];
                for (int i = 0; i < ll(g[u].size()); i++) {
                    Edge& e = g[u][i];
                    if (!e.cap || vis[e.v]) continue;
                    ll next = base - pi[e.v] + e.cost;
                    if (dist[e.v] > next) {
                        dist[e.v] = next; anc_v[e.v] = u; anc_e[e.v] = i;
                        if (its[e.v] == pq.end()) its[e.v] = pq.push({-next, e.v});
                        else pq.modify(its[e.v], {-next, e.v});
                    }
                }
            }
            if (!vis[t]) break;
            for (int u = 0; u < n; u++) {
                if (dist[u] != INF) pi[u] += dist[u];
            }
            ll cur_flow = flow_limit - total_flow;
            for (int u = t; u != s; u = anc_v[u]) {
                Edge& e = g[anc_v[u]][anc_e[u]];
                cur_flow = min(cur_flow, e.cap);
            }
            ll path_cost = 0;
            for (int u = t; u != s; u = anc_v[u]) {
                Edge& e = g[anc_v[u]][anc_e[u]];
                path_cost += e.cost; e.cap -= cur_flow;
                g[e.v][e.back].cap += cur_flow;
            }
            total_flow += cur_flow;
            total_cost += cur_flow * path_cost;
        }
        return {total_flow, total_cost};
    }
};