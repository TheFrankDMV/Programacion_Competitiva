/*
 - Descripción:
    ~ Factorización de enteros grandes usando Pollard Rho estilo KACTL.
    ~ factorize(n) devuelve los factores primos de n NO necesariamente
      ordenados, con multiplicidad.

 - Requerimientos:
    ====> MillerRabin
    ====> ModMul

 - Funciones:
    ~ pollard_rho(n) devuelve un factor no trivial de n compuesto.
    ~ factorize(n) devuelve la factorización completa de n.

 - Advertencias:
    ~ Garantizado para n <= 7.2e18 por el rango de mod_mul e is_prime.
    ~ pollard_rho es heurístico; no llamarlo directamente con primos.
    ~ factorize(0) y factorize(1) devuelven un vector vacío.

 - Complejidad:
    ~ O(n^(1/4)) esperado por factor compuesto, menos si tiene factores pequeños
*/

ull pollard_rho(ull n) {
    ull x = 0, y = 0, t = 30, tot = 2, i = 1, q;
    auto f = [&](ull v) { return mod_mul(v, v, n) + i; };
    while (t++ % 40 || gcd(tot, n) == 1) {
        if (x == y) x = ++i, y = f(x);
        if ((q = mod_mul(tot, max(x, y) - min(x, y), n))) tot = q;
        x = f(x); y = f(f(y));
    }
    return gcd(tot, n);
}

vector<ull> factorize(ull n) {
    if (n < 2) return {};
    if (is_prime(n)) return {n};
    ull x = pollard_rho(n);
    auto l = factorize(x), r = factorize(n / x);
    l.insert(l.begin(), r.begin(), r.end());
    return l;
}