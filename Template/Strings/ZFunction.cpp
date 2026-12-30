/*
 - Descripción:
    ~ Z-function de una string.
    ~ z[i] es la longitud del substring más largo que empieza en i y también es prefijo de s.

 - Funciones:
    ~ z_function(s) devuelve el vector z de s. z[0] = 0 por convención.

 - Complejidad:
    ~ O(n) z_function
    ~ Memoria: O(n)
*/

vll z_function(const string& s) {
    ll n = ll(s.size());
    vll z(n);
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i < r) z[i] = min(ll(r - i), z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}