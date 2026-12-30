/*
 - Descripción:
    ~ Devuelve de qué lado está p respecto a la línea dirigida de ab.
    ~ 1 es izquierda, 0 es sobre la línea y -1 es derecha.

 - Requerimientos:
    ====> Point

 - Funciones:
    ~ side_of(a, b, p) devuelve el lado exacto con enteros.
    ~ La versión para doubles está comentada y devuelve 0 si p está a
      distancia menor que EPS de la línea.

 - Complejidad:
    ~ O(1)
*/

const double EPS = 1e-10;

ll side_of(Point a, Point b, Point p) { return sign(a.cross(b, p)); }

// int side_of(Point a, Point b, Point p) {
//     auto cr = (b - a).cross(p - a);
//     double l = (b - a).dist() * EPS;
//     return (cr > l) - (cr < -l);
// }