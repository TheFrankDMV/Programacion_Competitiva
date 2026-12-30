/*
 - Descripción:
    ~ Mantiene líneas y = ax + b y responde el máximo valor en x.
    ~ Es la versión dinámica del convex hull trick.

 - Inicialización:
    ~ LineContainer() crea una estructura vacía.

 - Funciones:
    ~ insert(a, b) agrega la línea y = ax + b.
    ~ query(x) devuelve el máximo ax + b entre las líneas insertadas.
      Requiere que exista al menos una línea.

 - Advertencias:
    ~ Para minimizar, inserta -a y -b, y niega el resultado.

 - Complejidad:
    ~ O(log n) (amortizado) insert
    ~ O(log n) query
*/

struct LineContainer {
    struct Line {
        mutable ll a, b, p;
        bool operator<(const Line& l) const { return a < l.a; }
        bool operator<(ll x) const { return p < x; }
    };

    multiset<Line, less<>> lines;
    static constexpr ll inf = LLONG_MAX;

    ll floor_div(ll x, ll y) const { return (x / y - ((x ^ y) < 0 && x % y)); }
    bool inter(multiset<Line, less<>>::iterator x, multiset<Line, less<>>::iterator y) {
        if (y == lines.end()) {
            x->p = inf;
            return false;
        }
        if (x->a == y->a) x->p = (x->b > y->b ? inf : -inf);
        else x->p = floor_div(y->b - x->b, x->a - y->a);
        return (x->p >= y->p);
    }

    void insert(ll a, ll b) {
        auto z = lines.insert({a, b, 0}), y = z++, x = y;
        while (inter(y, z)) z = lines.erase(z);
        if (x != lines.begin() && inter(--x, y)) inter(x, y = lines.erase(y));
        while ((y = x) != lines.begin() && (--x)->p >= y->p) inter(x, lines.erase(y));
    }

    ll query(ll x) const {
        auto l = *lines.lower_bound(x);
        return l.a * x + l.b;
    }
};