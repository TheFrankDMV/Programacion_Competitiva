/*
 - Descripción:
    ~ Árbol de Fenwick para actualizaciones de punto y consultas de suma en
      prefijos/rangos. Es una versión corta y rápida de un segment tree para
      operaciones que se puedan invertir.
    ~ Los índices son 0-indexados y los rangos son semiabiertos [l, r).

 - Inicialización:
    ~ Fenwick(n) inicializa la estructura con n elementos en cero.
    ~ Fenwick(A) inicializa la estructura con los valores del vector A.

 - Funciones:
    ~ add(pos, delta) suma delta al elemento en la posición pos.
    ~ prefix(r) devuelve la suma del prefijo [0, r).
    ~ query(l, r) devuelve la suma del rango [l, r).
    ~ lower_bound(x) devuelve la primera posición pos tal que
      prefix(pos + 1) >= x. Si no existe, devuelve n.

 - Advertencias:
    ~ lower_bound(x) requiere que todos los elementos sean no negativos.
    ~ Si se cambia la operacion de la estructura, esta debe ser invertible.

 - Complejidad:
    ~ O(n) inicializar
    ~ O(log n) add, prefix, query, lower_bound
    ~ Memoria: O(n)
*/

struct Fenwick {
    ll n;
    vll bit;
    Fenwick(ll n): n(n), bit(n + 1) {}
    Fenwick(const vll& A): Fenwick(ll(A.size())) {
        for (int i = 0; i < n; i++) bit[i + 1] = A[i];
        for (int i = 1; i <= n; i++) {
            ll j = i + (i & -i);
            if (j <= n) bit[j] += bit[i];
        }
    }

    void add(ll pos, ll delta) {
        for (pos++; pos <= n; pos += pos & -pos) bit[pos] += delta;
    }

    ll prefix(ll r) const {
        ll ret = 0;
        for (; r > 0; r -= r & -r) ret += bit[r];
        return ret;
    }
    ll query(ll l, ll r) const { return prefix(r) - prefix(l); }

    ll lower_bound(ll x) const {
        ll pos = 0, tot = 0, step = 1;
        while (step * 2 <= n) step *= 2;
        for (; step; step >>= 1) {
            ll next = pos + step;
            if (next <= n && tot + bit[next] < x) {
                pos += step;
                tot += bit[pos];
            }
        }
        return pos;
    }
};