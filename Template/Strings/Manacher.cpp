/*
 - Descripción:
    ~ Manacher para calcular todos los palíndromos de una string en forma compacta.
    ~ odd[i] es el radio máximo de un palíndromo impar centrado en i.
      El palíndromo tiene longitud 2 * odd[i] - 1 y ocupa [i - odd[i] + 1, i + odd[i]).
    ~ even[i] es el radio máximo de un palíndromo par centrado entre i - 1 e i.
      El palíndromo tiene longitud 2 * even[i] y ocupa [i - even[i], i + even[i]).
    ~ Los índices son 0-indexados y los intervalos son semiabiertos [l, r).

 - Inicialización:
    ~ Manacher(s) calcula los radios odd/even de s.

 - Funciones:
    ~ is_pal(l, r) decide si s[l, r) es palíndromo.

 - Complejidad:
    ~ O(n) construir
    ~ O(1) is_palindrome
    ~ Memoria: O(n)
*/

struct Manacher {
    vll odd, even;
    Manacher(const string& s) {
        ll n = ll(s.size());
        odd = even = vll(n);
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            ll k = (i > r ? 1 : min(odd[l + r - i], ll(r - i + 1)));
            while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) k++;
            odd[i] = k--;
            if (i + k > r) l = i - k, r = i + k;
        }
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            ll k = (i > r ? 0 : min(even[l + r - i + 1], ll(r - i + 1)));
            while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) k++;
            even[i] = k--;
            if (i + k - 1 > r) l = i - k, r = i + k - 1;
        }
    }

    bool is_palindrome(ll l, ll r) const {
        ll len = r - l;
        if (len & 1) return (odd[(l + r - 1) / 2] >= len / 2 + 1);
        return (even[(l + r) / 2] >= len / 2);
    }
};