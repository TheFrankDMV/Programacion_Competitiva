/*
 - Descripción:
    ~ Calcula el área de intersección de un círculo con un polígono (sentido antihorario).

 - Requerimientos:
    ====> Point (con doubles)

 - Funciones:
    ~ circle_poly_inter(c, r, polygon) devuelve el área de intersección del círculo con
      centro c y radio r con el polígono polygon.

 - Advertencias:
    ~ El polígono debe estar orientado en sentido antihorario.
    ~ Devuelve área con signo según la orientación del polígono.

 - Complejidad:
    ~ O(n)
*/

double circle_poly_inter(Point c, double r, const vector<Point>& polygon) {
    auto arg = [](Point p, Point q) { return atan2(p.cross(q), p.dot(q)); };
    double r2 = r * r / 2, ret = 0;
    for (int i = 0; i < ll(polygon.size()); i++) {
        Point p = polygon[i] - c, q = polygon[(i + 1) % ll(polygon.size())] - c;
        auto edge_area = [&]() {
            Point d = q - p;
            double a = d.dot(p) / d.dist2(), b = (p.dist2() - r * r) / d.dist2();
            double det = a * a - b;
            if (det <= 0) return arg(p, q) * r2;
            double s = max(0.0, -a - sqrt(det)), t = min(1.0, -a + sqrt(det));
            if (t < 0 || 1 <= s) return arg(p, q) * r2;
            Point u = p + d * s, v = q + d * (t - 1);
            return arg(p, u) * r2 + u.cross(v) / 2 + arg(v, q) * r2;
        };
        ret += edge_area();
    }
    return ret;
}