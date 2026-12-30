/*
 - Descripción:
    ~ Calcula la intersección de un círculo con una recta

 - Requerimientos:
    ====> Point (con doubles)

 - Funciones:
    ~ circle_line_inter(c, r, a, b) devuelve un vector con 0, 1 o 2 puntos de
      intersección entre el círculo con centro c y radio r y la recta ab.
      Requiere a != b.

 - Complejidad:
    ~ O(1)
*/

vector<Point> circle_line_inter(Point c, double r, Point a, Point b) {
    Point ab = b - a, p = a + ab * ((c - a).dot(ab) / ab.dist2());
    double s = a.cross(b, c), h2 = r * r - s * s / ab.dist2();
    if (h2 < 0) return {};
    if (h2 == 0) return {p};
    Point h = ab / ab.dist() * sqrt(h2);
    return {p - h, p + h};
}