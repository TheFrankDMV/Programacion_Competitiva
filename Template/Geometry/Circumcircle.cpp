/*
 - Descripción:
    ~ Calcula el radio y centro del circuncírculo de un triángulo.

 - Requerimientos:
    ====> Point (con double)

 - Funciones:
    ~ circumcircle_radius(a, b, c) devuelve el radio del círculo que pasa por a, b y c.
    ~ circumcircle_center(a, b, c) devuelve su centro. Requiere que no sean colineales.

 - Advertencias:
    ~ circumcircle_radius también requiere puntos no colineales para ser finito.

 - Complejidad:
    ~ O(1)
*/

double circumcircle_radius(Point a, Point b, Point c) {
    return (b - a).dist() * (c - b).dist() * (a - c).dist() / abs((b - a).cross(c - a)) / 2;
}
Point circumcircle_center(Point a, Point b, Point c) {
    Point u = c - a, v = b - a;
    return a + (u * v.dist2() - v * u.dist2()).perp() / u.cross(v) / 2;
}