/*
 - Descripción:
    ~ Booth's algorithm para encontrar la rotación lexicográficamente mínima de una string.
    ~ Devuelve el índice inicial de la rotación mínima. Si hay empates devuelve el menor índice.
    ~ La rotación se puede obtener con rotate(s.begin(), s.begin() + k, s.end()).

 - Funciones:
    ~ min_rotation(s) devuelve el índice inicial de la rotación mínima. Requiere s no vacía.

 - Complejidad:
    ~ O(n) min_rotation
*/

ll min_rotation(string s) {
    ll n = ll(s.size()), a = 0;
    s += s;
    for (int b = 0; b < n; b++) {
        for (int k = 0; k < n; k++) {
            if (a + k == b || s[a + k] < s[b + k]) {
                b += max(0, k - 1); break;
            }
            if (s[a + k] > s[b + k]) {
                a = b; break;
            }
        }
    }
    return a;
}