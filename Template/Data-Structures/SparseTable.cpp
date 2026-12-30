/*
 - Descripción:
    ~ Sparse Table para consultas estáticas de mínimo en rangos.
    ~ Los índices son 0-indexados y los rangos son semiabiertos [l, r).
    ~ Después de construirse, el arreglo no puede modificarse.

 - Inicialización:
    ~ SparseTable(A) inicializa la estructura con los valores del vector A.

 - Funciones:
    ~ query(l, r) devuelve el mínimo del rango [l, r).

 - Advertencias:
    ~ La operación debe ser asociativa, conmutativa e idempotente.
    ~ Para cambiar la operación hay que reemplazar los dos min de la estructura.

 - Complejidad:
    ~ O(n log n) construir
    ~ O(1) query
    ~ Memoria: O(n log n)
*/

struct SparseTable {
    vvll table;
    SparseTable(const vll& A): table(1, A) {
        for (int len = 1, k = 1; 2 * len <= ll(A.size()); len *= 2, k++) {
            table.emplace_back(ll(A.size()) - 2 * len + 1);
            for (int i = 0; i < ll(table[k].size()); i++) {
                table[k][i] = min(table[k - 1][i], table[k - 1][i + len]);
            }
        }
    }

    ll query(ll l, ll r) const {
        ll k = 31 - __builtin_clz(r - l);
        return min(table[k][l], table[k][r - (1ll << k)]);
    }
};