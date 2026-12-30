/*
 - Descripción:
    ~ Dice si p está sobre el segmento cerrado ab.

 - Requerimientos:
    ====> Point

 - Funciones:
    ~ on_segment(a, b, p) devuelve si p está sobre el segmento.

 - Advertencias:
    ~ Es exacta porque trabaja con coordenadas enteras, pero puede hacer overflow.
    ~ Para puntos reales usar SegmentDistance.

 - Complejidad:
    ~ O(1)
*/

bool on_segment(Point a, Point b, Point p) {
    return (p.cross(a, b) == 0 && (a - p).dot(b - p) <= 0);
}