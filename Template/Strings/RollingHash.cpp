/*
 - Descripción:
    ~ Rolling Hash polinomial para comparar substrings en O(1).
    ~ Usa aritmética de ull módulo 2^64 - 1 para evitar colisiones adversarias
      conocidas del módulo 2^64.
    ~ Los índices son 0-indexados y los intervalos son semiabiertos [l, r).

 - Inicialización:
    ~ RollingHash(s) construye los hashes prefijos de s con la base aleatoria compartida.
    ~ RollingHash(s, base) usa una base explícita. La base debe ser impar y preferiblemente grande.

 - Funciones:
    ~ get(l, r) devuelve el hash del substring s[l, r).
    ~ default_base() devuelve la base aleatoria compartida por todas las instancias por defecto.

 - Advertencias:
    ~ La comparación por hash es probabilística: colisiones posibles aunque extremadamente raras.
    ~ Para comparar substrings de distintas instancias deben usar la misma base.
    ~ La base aleatoria se fija una sola vez por ejecución.

 - Complejidad:
    ~ O(n) construir
    ~ O(1) get
    ~ Memoria: O(n)
*/

struct RollingHash {
    vector<ull> pot, hash;
    ull base;

    static ull add(ull a, ull b) { return a + b + (a + b < a); }
    static ull sub(ull a, ull b) { return add(a, ~b); }
    static ull mul(ull a, ull b) {
        u128 m = u128(a) * b;
        return add(ull(m), ull(m >> 64));
    }
    static ull get(ull x) { return x + !~x; }
    static ull default_base() {
        static const ull b = [] {
            mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
            return uniform_int_distribution<ull>((1ull << 8) + 1, 1ull << 61)(rng) | 1;
        }();
        return b;
    }

    RollingHash(const string& s, ull base = default_base()):
        pot(ll(s.size()) + 1), hash(ll(s.size()) + 1), base(base) {
        pot[0] = 1;
        for (int i = 0; i < ll(s.size()); i++) {
            pot[i + 1] = mul(pot[i], base);
            hash[i + 1] = add(mul(hash[i], base), ull(s[i]) + 1);
        }
    }
    ull get(ll l, ll r) const {
        return get(sub(hash[r], mul(hash[l], pot[r - l])));
    }
};