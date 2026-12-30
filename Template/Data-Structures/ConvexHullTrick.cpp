/*
 - Descripción:
    ~ Mantiene líneas y = ax + b y responde el máximo valor en x.
    ~ Es la versión monótona del convex hull trick.

 - Inicialización:
    ~ ConvexHullTrick() crea una estructura vacía.

 - Funciones:
    ~ insert(a, b) agrega la línea y = ax + b, las pendientes deben llegar en orden no-decreciente.
    ~ query(x) devuelve el máximo ax + b, los x deben llegar en orden no-decreciente.
      Requiere que exista al menos una línea.

 - Advertencias:
    ~ Si las pendientes no tienen orden monótono, usar LineContainer.
    ~ Transformaciones (ans es el valor devuelto por query):
      max, pendientes no-decrecientes: insert(a, b),   query(x),  ans
      max, pendientes no-crecientes:   insert(-a, b),  query(-x), ans
      min, pendientes no-decrecientes: insert(a, -b),  query(-x), -ans
      min, pendientes no-crecientes:   insert(-a, -b), query(x),  -ans
    ~ Las transformaciones dejan las pendientes no-decrecientes. Si los x
      transformados llegan no-decrecientes, usa query normal; si no, comenta el
      query normal y descomenta el query con binaria.
    ~ a * x + b puede hacer overflow; en dicho caso adapta eval/query para usar i128.

 - Complejidad:
    ~ insert/query: O(1) amortizado
    ~ query binario: O(log n)
*/

struct ConvexHullTrick {
    struct Line {
        ll a, b;
        ll eval(ll x) const { return a * x + b; }
    };

    vector<Line> lines;
    ll ptr = 0;

    static bool bad(Line x, Line y, Line z) {
        return (i128(z.b) - x.b) * (i128(y.a) - x.a) >= (i128(y.b) - x.b) * (i128(z.a) - x.a);
    }

    void insert(ll a, ll b) {
        if (!lines.empty() && a == lines.back().a) {
            if (b <= lines.back().b) return;
            lines.pop_back();
        }
        Line l{a, b};
        while (ll(lines.size()) >= 2 && bad(lines[ll(lines.size()) - 2], lines.back(), l)) lines.pop_back();
        lines.push_back(l);
        ptr = min(ptr, ll(lines.size()) - 1);
    }

    ll query(ll x) {
        while (ptr + 1 < ll(lines.size()) && lines[ptr + 1].eval(x) >= lines[ptr].eval(x)) ptr++;
        return lines[ptr].eval(x);
    }

    // ll query(ll x) const {
    //     auto it = lower_bound(lines.begin(), lines.end() - 1, x, [&](const Line& l, ll v) {
    //             return l.eval(v) < (&l)[1].eval(v);
    //     });
    //     return it->eval(x);
    // }
};