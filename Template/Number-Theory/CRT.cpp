/*
 - Descripción:
    ~ Chinese Remainder Theorem (CRT) para combinar dos congruencias
      x = a (mod n) y x = b (mod m), incluso si n y m no son coprimos.

 - Requerimientos:
    ====> Euclid

 - Funciones:
    ~ crt(a, n, b, m) devuelve {x, lcm(n, m)}, donde x es la solución mínima
      no negativa. Si no existe solución devuelve {-1, -1}.
    ~ Para varias congruencias se pueden combinar iterativamente de dos en dos.

 - Advertencias:
    ~ Los residuos deben estar normalizados: 0 <= a < n y 0 <= b < m.
    ~ Los módulos deben ser positivos.
    ~ Para evitar overflow en la aritmética intermedia se requiere m*n < 2^62.

 - Complejidad:
    ~ O(log min(m, n))
*/

pll crt(ll a, ll n, ll b, ll m) {
    if (n > m) swap(a, b), swap(n, m);
    ll x, y, g = gcd_euclid(n, m, x, y);
    if ((a - b) % g != 0) return {-1, -1};
    ll lcm = n * m / g;
    ll k = (((b - a) % m * x) % m / g) * n + a;
    return {k % lcm + (k < 0 ? lcm : 0), lcm};
}