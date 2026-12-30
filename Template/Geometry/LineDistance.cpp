/*
 - Descripción:
    ~ Distancia con signo de p a la recta ab.
    ~ Es positiva si p está a la izquierda de a -> b y negativa si está a la derecha.

 - Requerimientos:
    ====> Point

 - Funciones:
    ~ line_dist(a, b, p) devuelve la distancia con signo. Requiere a != b.

 - Complejidad:
    ~ O(1)
*/

double line_dist(Point a, Point b, Point p) {
    return double((b - a).cross(p - a) / (b - a).dist());
}