/*
 - Descripción:
    ~ Aplica al punto p la transformación lineal (traslación, rotación y escala) que lleva
      el segmento ab a el segmento cd.
    ~ La transformación preserva orientación; no incluye reflexión.

 - Requerimientos:
    ====> Point

 - Funciones:
    ~ linear_transformation(a, b, c, d, p) devuelve la imagen de p.
      Requiere a != b.

 - Advertencias:
    ~ En modo entero, el resultado solo es correcto si la imagen tiene
      coordenadas enteras, en otro caso la división trunca.

 - Complejidad:
    ~ O(1)
*/

Point linear_transformation(Point a, Point b, Point c, Point d, Point p) {
    Point ab = b - a, cd = d - c, num = Point(ab.cross(cd), ab.dot(cd));
    return c + Point((p - a).cross(num), (p - a).dot(num)) / ab.dist2();
}