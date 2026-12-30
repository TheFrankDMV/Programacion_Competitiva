/*
 - Descripción:
    ~ Dice si un punto está dentro de un polígono simple.

 - Requerimientos:
    ====> Point
    ====> OnSegment

 - Funciones:
    ~ inside_polygon(polygon, p, strict) devuelve si p está dentro del polígono.
      Si strict es true, los puntos en la frontera no cuentan.

 - Advertencias:
    ~ El polígono debe ser simple, pero puede estar en cualquier orientación.
    ~ Para coordenadas reales usa la versión de on_segment de SegmentDistance.

 - Complejidad:
    ~ O(n)
*/

bool inside_polygon(const vector<Point>& polygon, Point p, bool strict = true) {
    ll cnt = 0, n = ll(polygon.size());
    for (int i = 0; i < n; i++) {
        Point q = polygon[(i + 1) % n];
        if (on_segment(polygon[i], q, p)) return !strict;
        cnt ^= ((((p.y < polygon[i].y) - (p.y < q.y)) * p.cross(polygon[i], q)) > 0);
    }
    return cnt;
}