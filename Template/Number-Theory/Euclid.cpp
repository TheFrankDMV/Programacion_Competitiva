/*
 - Descripción:
    ~ Algoritmo extendido de Euclides. Encuentra enteros x, y tales que
      a*x + b*y = gcd(a, b).
    ~ Si a y b son coprimos, x es el inverso multiplicativo de a módulo b.

 - Funciones:
    ~ gcd_euclid(a, b, x, y) devuelve gcd(a, b) y escribe los coeficientes en x, y.

 - Advertencias:
    ~ Los coeficientes no son únicos.
    ~ Para evitar overflow en los coeficientes se recomienda a*b < 2^62.
      O usar enteros de 128 bits en la multiplicacion.

 - Complejidad:
    ~ O(log min(a, b))
*/

ll gcd_euclid(ll a, ll b, ll& x, ll& y) {
    if (b == 0) {
        x = 1; y = 0;
        return a;
    }
    ll d = gcd_euclid(b, a % b, y, x);
    y = y - (a / b) * x;
    return d;
}