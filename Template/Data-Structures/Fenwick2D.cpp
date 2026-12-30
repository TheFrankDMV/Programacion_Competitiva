/*
 - Descripción:
    ~ Árbol de Fenwick 2D offline para actualizaciones de punto y consultas de
      suma en rectángulos. Las x deben venir comprimidas, las y se comprimen
      internamente en cada nodo del Fenwick externo.
    ~ Las coordenadas x son 0-indexadas y los rangos son semiabiertos.

 - Inicialización:
    ~ Fenwick2D(n) inicializa la estructura con n coordenadas x comprimidas.
    ~ Antes de init(), se debe llamar fake_update(x, y) una vez por cada punto
      que pueda ser actualizado después.
    ~ init() construye la compresión interna de las coordenadas y.

 - Funciones:
    ~ fake_update(x, y) registra que el punto (x, y) podrá actualizarse.
    ~ add(x, y, delta) suma delta en el punto (x, y).
    ~ prefix(x, y) devuelve la suma del rectángulo [0, x) x [0, y).
    ~ query(ax, ay, bx, by) devuelve la suma del rectángulo
      [ax, bx) x [ay, by).

 - Advertencias:
    ~ Requiere la estructura Fenwick.
    ~ Las x deben estar comprimidas al rango [0, n), las y se pasan en su
      coordenada original.
    ~ Solo se pueden actualizar puntos registrados con fake_update antes de init.
    ~ Si se cambia la operación de la estructura, esta debe ser invertible.

 - Complejidad:
    ~ O(log n) fake_update
    ~ O(q log n log q) init, donde q es el número de puntos registrados
    ~ O(log² n) add, prefix, query
    ~ Memoria: O(q log n)
*/

struct Fenwick2D {
    ll n;
    vvll Y;
    vector<Fenwick> bits;
    Fenwick2D(ll n): n(n), Y(n) {}

    void fake_update(ll x, ll y) {
        for (; x < n; x |= x + 1) Y[x].push_back(y);
    }
    void init() {
        bits.clear(); bits.reserve(n);
        for (int i = 0; i < n; i++) {
            sort(Y[i].begin(), Y[i].end());
            Y[i].erase(unique(Y[i].begin(), Y[i].end()), Y[i].end());
            bits.emplace_back(ll(Y[i].size()));
        }
    }
    ll get_id(ll x, ll y) const {
        return lower_bound(Y[x].begin(), Y[x].end(), y) - Y[x].begin();
    }

    void add(ll x, ll y, ll delta) {
        for (; x < n; x |= x + 1) bits[x].add(get_id(x, y), delta);
    }

    ll prefix(ll x, ll y) const {
        ll ret = 0;
        for (; x > 0; x &= x - 1) ret += bits[x - 1].prefix(get_id(x - 1, y));
        return ret;
    }
    ll query(ll ax, ll ay, ll bx, ll by) const {
        return prefix(bx, by) - prefix(ax, by) - prefix(bx, ay) + prefix(ax, ay);
    }
};