/*
 - Descripción:
    ~ Distancia mínima de p al segmento cerrado ab.

 - Requerimientos:
    ====> Point después de cambiar todos sus ll por double

 - Funciones:
    ~ segment_dist(a, b, p) devuelve la distancia mínima.
    ~ on_segment(a, b, p) devuelve si p está en el segmento ab.

 - Advertencias:
    ~ Usa double, entonces no es exacta.
    ~ Para puntos enteros usar OnSegment.

 - Complejidad:
    ~ O(1)
*/

const double EPS = 1e-10;

double segment_dist(Point a, Point b, Point p) {
    if (a == b) return (p - a).dist();
    auto d = (b - a).dist2(), t = min(d, max(0.0, (p - a).dot(b - a)));
    return (((p - a) * d - (b - a) * t).dist() / d);
}

bool on_segment(Point a, Point b, Point p) {
    return segment_dist(a, b, p) < EPS;
}