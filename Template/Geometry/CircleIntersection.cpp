/*
 - Descripción:
    ~ Calcula los puntos de intersección de dos círculos.

 - Requerimientos:
    ====> Point (con doubles)

 - Funciones:
    ~ circle_inter(a, b, r1, r2) devuelve un vector con 0, 1 o 2 puntos de
      intersección. Círculos tangentes devuelven un solo punto.

 - Advertencias:
    ~ Si los centros son iguales devuelve vacío, incluso si los círculos son el
      mismo y comparten infinitos puntos.

 - Complejidad:
    ~ O(1)
*/

vector<Point> circle_inter(Point a, Point b, double r1, double r2) {
    if (a == b) return {};
    Point vec = b - a;
    double d2 = vec.dist2(), sum = r1 + r2, diff = r1 - r2;
    if (sum * sum < d2 || diff * diff > d2) return {};
    double p = (d2 + r1 * r1 - r2 * r2) / (d2 * 2), h2 = r1 * r1 - p * p * d2;
    Point mid = a + vec * p, per = vec.perp() * sqrt(max(0.0, h2) / d2);
    if (per == Point()) return {mid};
    return {mid + per, mid - per};
}