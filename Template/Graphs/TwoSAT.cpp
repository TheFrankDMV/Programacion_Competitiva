/*
 - Descripción:
    ~ 2-SAT usando componentes fuertemente conexas.
    ~ Las variables son 1-indexadas. Un literal positivo i representa x_i y un
      literal negativo -i representa ¬x_i.

 - Requerimientos:
    ====> SCC

 - Inicialización:
    ~ TwoSAT(n) crea una instancia vacía con variables x_1, ..., x_n.

 - Funciones:
    ~ add_or(x, y) agrega la cláusula (x OR y), donde x e y son literales
      con signo.
    ~ add_force(x) fuerza el literal x a ser verdadero.
    ~ add_implication(x, y) agrega la implicación x -> y.
    ~ satisfiable() indica si la fórmula es satisfacible y llena assignment.

 - Variables:
    ~ assignment[i] guarda el valor de x_i. Solo es válido si satisfiable()
      regresa true.

 - Complejidad:
    ~ O(n + m) satisfiable(), donde m es el número de cláusulas
    ~ Memoria: O(n + m)
*/

struct TwoSAT {
    vvll g;
    vector<char> assignment;
    ll n;
    TwoSAT(ll n): g(2 * n + 1), assignment(n + 1), n(n) {}

    ll lit(ll x) const { return (x > 0 ? 2 * x - 1 : -2 * x); }

    void add_or(ll x, ll y) {
        g[lit(-x)].push_back(lit(y));
        g[lit(-y)].push_back(lit(x));
    }
    void add_implication(ll x, ll y) {
        g[lit(x)].push_back(lit(y));
        g[lit(-y)].push_back(lit(-x));
    }
    void add_force(ll x) { add_or(x, x); }

    bool satisfiable() {
        SCC scc(g, 2 * n);
        for (int i = 1; i <= n; i++) {
            if (scc.comp[lit(i)] == scc.comp[lit(-i)]) return false;
            assignment[i] = (scc.comp[lit(i)] > scc.comp[lit(-i)]);
        }
        return true;
    }
};