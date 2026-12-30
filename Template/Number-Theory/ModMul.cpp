/*
 - Descripción:
    ~ Multiplicación modular para módulos grandes usando aproximación con
      long double. Está pensada para casos donde FastMod no aplica por el
      tamaño del módulo.
    ~ En la práctica es unas 2 veces más rápida que multiplicar con enteros
      de 128 bits y aplicar % normal.

 - Funciones:
    ~ mod_mul(a, b, mod) devuelve a*b % mod, donde 0 <= a,b < mod.
    ~ modpow_ull(a, e, mod) devuelve a^e % mod usando multiplicación segura.

 - Advertencias:
    ~ Requiere mod <= 7.2e18. La implementación depende de long double de
      80 bits, disponible normalmente en x86/Linux. Si long double tiene
      precisión de double, el rango garantizado baja a mod < 2^52.
    ~ Para mod < 2^32 conviene usar FastMod, que es más rápido y preciso.

 - Complejidad:
    ~ O(1) mod_mul
    ~ O(log e) modpow_ull
*/

ull mod_mul(ull a, ull b, ull mod) {
    ll ret = a * b - mod * ull(1.L / mod * a * b);
    return ret + mod * (ret < 0) - mod * (ret >= ll(mod));
}

ull modpow_ull(ull a, ull e, ull mod) {
    ull ret = 1;
    while (e > 0) {
        if (e & 1) ret = mod_mul(ret, a, mod);
        a = mod_mul(a, a, mod);
        e >>= 1;
    }
    return ret;
}