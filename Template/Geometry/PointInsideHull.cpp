/*
 - Descripción:
    ~ Dice si un punto está dentro de un convex hull en tiempo logarítmico.

 - Requerimientos:
    ====> Point
    ====> OnSegment
    ====> SideOf

 - Funciones:
    ~ point_inside_hull(hull, p, strict) devuelve si p está dentro del hull.
      Si strict es true, los puntos en la frontera no cuentan.
      Requiere hull no vacío.

 - Advertencias:
    ~ hull debe estar en orden antihorario y sin puntos colineales en aristas.
    ~ Con menos de 3 puntos, hull degenera a punto/segmento.

 - Complejidad:
    ~ O(log n)
*/

bool point_inside_hull(const vector<Point>& hull, Point p, bool strict = true) {
    ll a = 1, b = ll(hull.size()) - 1, r = !strict;
    if (ll(hull.size()) < 3) return (r && on_segment(hull[0], hull.back(), p));
    if (side_of(hull[0], hull[a], hull[b]) > 0) swap(a, b);
    if (side_of(hull[0], hull[a], p) >= r || side_of(hull[0], hull[b], p) <= -r) return false;
    while (abs(a - b) > 1) {
        int c = (a + b) / 2;
        if (side_of(hull[0], hull[c], p) > 0) b = c;
        else a = c;
    }
    return (sign(hull[a].cross(hull[b], p)) < r);
}