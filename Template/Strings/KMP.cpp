/*
 - Descripción:
    ~ Prefix function y Knuth-Morris-Pratt para pattern matching exacto.
    ~ En el prefijo s[0, i], pi[i] es la longitud más grande tal que
      el prefijo y sufijo son iguales.

 - Funciones:
    ~ prefix_function(s) devuelve el vector pi de s.
    ~ kmp(s, p) devuelve todas las posiciones iniciales donde p aparece en s.
    ~ p debe ser no vacío.

 - Advertencias:
    ~ kmp usa '#' como separador; si '#' aparece en s o p las ocurrencias pueden ser incorrectas.

 - Complejidad:
    ~ O(n) prefix_function
    ~ O(n + m) kmp
    ~ Memoria: O(n + m)
*/

vll prefix_function(const string& s) {
    ll n = ll(s.size());
    vll pi(n);
    for (int i = 1; i < n; i++) {
        ll j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        pi[i] = j + (s[i] == s[j]);
    }
    return pi;
}

vll kmp(const string& s, const string& p) {
    ll n = ll(s.size()), m = ll(p.size());
    vll pi = prefix_function(p + "#" + s), ret;
    for (int i = 0; i < n; i++) {
        if (m == pi[i + m + 1]) ret.push_back(i - m + 1);
    }
    return ret;
}