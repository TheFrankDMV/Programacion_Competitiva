/*
 - Descripción:
    ~ Calcula el centroide/center of mass de un polígono.

 - Requerimientos:
    ====> Point (con doubles)

 - Funciones:
    ~ polygon_center(polygon) devuelve el centroide del polígono.
      Requiere que el polígono tenga área distinta de 0.

 - Advertencias:
    ~ Funciona con cualquier orientación porque usa área con signo.

 - Complejidad:
    ~ O(n)
*/

Point polygon_center(const vector<Point>& polygon) {
    Point center;
    double area = 0;
    for (int i = 0, j = ll(polygon.size()) - 1; i < ll(polygon.size()); j = i++) {
        center = center + (polygon[i] + polygon[j]) * polygon[j].cross(polygon[i]);
        area += polygon[j].cross(polygon[i]);
    }
    return (center / area / 3);
}