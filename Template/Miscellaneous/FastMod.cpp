/*
 - Descripción:
    ~ Reducción de Barrett para calcular residuos cuando el modulo no se conoce en
      compilación. Evita la división lenta del operador % en operaciones repetidas.
    ~ En la práctica es unas 5 veces más rápida que calcular residuos con el
      operador % normal.

 - Inicialización:
    ~ FastMod(m) inicializa la estructura con el módulo dado.

 - Funciones:
    ~ set_mod(m) cambia el módulo y precalcula su constante de reducción.
    ~ reduce(x) devuelve x % mod, donde x debe ser NO negativo.

 - Advertencias:
    ~ Se requiere que 2 <= mod < 2^32.
    ~ FastMod no normaliza entradas ni maneja negativos automáticamente. Es una
      herramienta de bajo nivel para loops pesados.

 - Complejidad:
    ~ O(1) para todo
*/

struct FastMod {
    ull mod, magic;
    FastMod(ll m) { set_mod(m); }

    void set_mod(ll m) {
        mod = ull(m);
        magic = ull(-1) / mod + 1;
    }

    ull reduce(ull x) const {
        ull q = ull((u128(x) * magic) >> 64);
        ull y = q * mod;
        return x - y + (x < y ? mod : 0);
    }
};