/*
 - Descripción:
    ~ Calcula el doble del área con signo de un polígono.

 - Requerimientos:
    ====> Point

 - Funciones:
    ~ polygon_area2(polygon) devuelve 2 veces el área con signo del polígono.
      Si el polígono está en sentido horario, el resultado es negativo.
      Requiere polygon no vacío.

 - Complejidad:
    ~ O(n)
*/

auto polygon_area2(const vector<Point>& polygon) {
    auto area = polygon.back().cross(polygon[0]);
    for (int i = 0; i + 1 < ll(polygon.size()); i++) area += polygon[i].cross(polygon[i + 1]);
    return area;
}