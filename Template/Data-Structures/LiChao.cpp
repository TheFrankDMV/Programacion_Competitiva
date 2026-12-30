/*
 - Descripción:
    ~ Li-Chao tree dinámico para líneas y = ax + b válidas en un rango.
    ~ Responde el máximo valor en x.

 - Inicialización:
    ~ LiChao(lo, hi) permite insertar líneas y hacer queries con x en [lo, hi].

 - Funciones:
    ~ insert(a, b, l, r) agrega la línea y = ax + b solo en [l, r].
      [l, r] debe estar contenido en [lo, hi].
    ~ query(pos) devuelve el máximo ax + b entre las líneas válidas en pos,
      pos debe estar en [lo, hi]. Si no hay lineas validas, regresa LLONG_MIN.

 - Advertencias:
    ~ Para minimizar, inserta -a y -b, y niega el resultado.
    ~ Si todas las líneas son válidas en todo el dominio, usa LineContainer.

 - Complejidad:
    ~ Sea len = hi - lo + 1
    ~ insert: O(log² len)
    ~ query: O(log len)
    ~ Memoria: O(k log² len) con k líneas
*/

struct LiChao {
    struct Line {
        ll a, b;
        ll eval(ll x) const { return a * x + b; }
    };

    struct Node {
        Line line{0, LLONG_MIN};
        ll l = -1, r = -1;
    };

    vector<Node> tree;
    ll lo, hi;
    LiChao(ll lo, ll hi): tree(1), lo(lo), hi(hi) {}

    void insert(ll a, ll b, ll l, ll r) { insert_range({a, b}, l, r, 0, lo, hi); }
    void insert_range(Line line, ll l, ll r, ll x, ll lx, ll rx) {
        if (r < lx || rx < l) return;
        if (l <= lx && rx <= r) {
            insert(line, x, lx, rx);
            return;
        }
        ll m = lx + (rx - lx) / 2;
        if (l <= m) {
            if (tree[x].l == -1) {
                tree[x].l = ll(tree.size());
                tree.push_back({});
            }
            insert_range(line, l, r, tree[x].l, lx, m);
        }
        if (r > m) {
            if (tree[x].r == -1) {
                tree[x].r = ll(tree.size());
                tree.push_back({});
            }
            insert_range(line, l, r, tree[x].r, m + 1, rx);
        }
    }
    void insert(Line line, ll x, ll lx, ll rx) {
        ll m = lx + (rx - lx) / 2;
        bool left = (line.eval(lx) > tree[x].line.eval(lx));
        bool center = (line.eval(m) > tree[x].line.eval(m));
        if (center) swap(line, tree[x].line);
        if (lx == rx) return;
        bool go_left = (left != center);
        auto& child = (go_left ? tree[x].l : tree[x].r);
        if (child == -1) {
            child = ll(tree.size());
            tree.push_back({line, -1, -1});
        } else {
            insert(line, child, (go_left ? lx : m + 1), (go_left ? m : rx));
        }
    }

    ll query(ll pos) const {
        ll ret = LLONG_MIN, x = 0;
        ll lx = lo, rx = hi;
        while (x != -1) {
            ret = max(ret, tree[x].line.eval(pos));
            if (lx == rx) break;
            ll m = lx + (rx - lx) / 2;
            if (pos <= m) x = tree[x].l, rx = m;
            else x = tree[x].r, lx = m + 1;
        }
        return ret;
    }
};