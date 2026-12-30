/*
 - Descripción:
    ~ Exponenciación binaria modular para calcular a^e % mod.

 - Funciones:
    ~ modpow(a, e, mod) devuelve a^e módulo mod. Requiere e >= 0 y mod > 0.
    ~ inv(a) devuelve el inverso multiplicativo de a módulo MOD usando el
      pequeño teorema de Fermat. Requiere MOD primo y a distinto de 0 módulo MOD.

 - Advertencias:
    ~ Para sacar el inverso se asume que MOD es primo.
    ~ La base NO se normaliza: se requiere que a esté en [0, mod).
    ~ Requiere que MOD <= 3037000500. La implementación hace la multiplicación
      directamente con ll.

 - Complejidad:
    ~ O(log e) modpow
    ~ O(log MOD) inv
*/

const ll MOD = 998244353;

ll modpow(ll a, ll e, ll mod = MOD) {
    ll ret = 1;
    while (e > 0) {
        if (e & 1) ret = (ret * a) % mod;
        a = (a * a) % mod;
        e >>= 1;
    }
    return ret;
}
ll inv(ll a) { return modpow(a, MOD - 2); }