/*
 - Descripción:
    ~ Calcula el círculo mínimo que encierra un conjunto de puntos.

 - Requerimientos:
    ====> Point (con double)
    ====> Circumcircle

 - Funciones:
    ~ minimum_enclosing_circle(points) devuelve {centro, radio} del minimum enclosing
      circle de points. Requiere points no vacío.

 - Advertencias:
    ~ Mezcla el vector recibido usando random.

 - Complejidad:
    ~ O(n) esperado
*/

pair<Point, double> minimum_enclosing_circle(vector<Point> points) {
    shuffle(points.begin(), points.end(), mt19937(time(0)));
    Point c = points[0];
    double r = 0, eps = 1 + 1e-8;
    for (int i = 0; i < ll(points.size()); i++) if ((c - points[i]).dist() > r * eps) {
        c = points[i], r = 0;
        for (int j = 0; j < i; j++) if ((c - points[j]).dist() > r * eps) {
            c = (points[i] + points[j]) / 2;
            r = (c - points[i]).dist();
            for (int k = 0; k < j; k++) if ((c - points[k]).dist() > r * eps) {
                c = circumcircle_center(points[i], points[j], points[k]);
                r = (c - points[i]).dist();
            }
        }
    }
    return {c, r};
}