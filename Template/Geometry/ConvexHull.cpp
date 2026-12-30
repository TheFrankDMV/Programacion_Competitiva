/*
 - Descripción:
    ~ Devuelve los puntos del convex hull en orden antihorario, sin repetir el primero.
    ~ Puntos colineales en medio de una arista no se consideran parte del hull.

 - Requerimientos:
    ====> Point

 - Funciones:
    ~ convex_hull(points) devuelve el convex hull de points.

 - Advertencias:
    ~ Si todos los puntos son colineales, devuelve solo los extremos.

 - Complejidad:
    ~ O(n log n)
*/

vector<Point> convex_hull(vector<Point> points) {
    if (ll(points.size()) <= 1) return points;
    sort(points.begin(), points.end());
    vector<Point> hull(ll(points.size()) + 1);
    ll s = 0, t = 0;
    for (int i = 2; i--; s = --t, reverse(points.begin(), points.end())) {
        for (Point p : points) {
            while (t >= s + 2 && hull[t - 2].cross(hull[t - 1], p) <= 0) t--;
            hull[t++] = p;
        }
    }
    ll len = t - (t == 2 && hull[0] == hull[1]);
    return vector<Point>(hull.begin(), hull.begin() + len);
}