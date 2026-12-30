/*
 - Descripción:
    ~ Test de primalidad determinista de Miller-Rabin.

 - Requerimientos:
    ====> ModMul

 - Funciones:
    ~ is_prime(n) devuelve si n es primo.

 - Advertencias:
    ~ Garantizado para n <= 7.2e18 por las bases usadas y el rango de mod_mul.
    ~ Si se necesita más velocidad para n < 2^32, conviene adaptar la
      exponenciación con FastMod o multiplicación directa, mod_mul es para 64 bits.
    ~ Bases exactas con constantes razonables:
      2 bases, n < 316349281: {11000544, 31481107}
      3 bases, n < 109134866497: {2, 45650740, 3722628058}
      4 bases, n < 47636622961201: {2, 2570940, 211991001, 3749873356}
      5 bases, n < 3770579582154547: {2, 2570940, 880937, 610386380, 4130785767}

 - Complejidad:
    ~ O(log n) se hacen 7 modpow
*/

bool is_prime(ull n) {
    if (n < 2) return false;
    if (n % 2 == 0 || n % 3 == 0) return n == 2 || n == 3;
    ull bases[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    ull s = __builtin_ctzll(n - 1), d = (n - 1) >> s;
    for (ull a : bases) {
        ull p = modpow_ull(a % n, d, n), i = s;
        while (p != 1 && p != n - 1 && a % n && i--) p = mod_mul(p, p, n);
        if (p != n - 1 && i != s) return false;
    }
    return true;
}