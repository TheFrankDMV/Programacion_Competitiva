/*
 - Descripción:
    ~ Calcula la intersección de las líneas infinitas ab y cd.

 - Requerimientos:
    ====> Point

 - Funciones:
    ~ line_inter(a, b, c, d) devuelve {1, punto} si hay intersección única,
      {0, (0, 0)} si son paralelas distintas y {-1, (0, 0)} si son la misma línea.

 - Advertencias:
    ~ En modo entero, el punto solo es correcto si la intersección tiene coordenadas enteras.
    ~ Con enteros los productos intermedios pueden hacer overflow en enteros.

 - Complejidad:
    ~ O(1)
*/

pair<ll, Point> line_inter(Point a, Point b, Point c, Point d) {
    auto den = (b - a).cross(d - c);
    if (den == 0) return {-(a.cross(b, c) == 0), Point(0, 0)};
    auto p = c.cross(b, d), q = c.cross(d, a);
    return {1, (a * p + b * q) / den};
}