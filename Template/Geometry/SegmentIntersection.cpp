/*
 - Descripción:
    ~ Calcula la intersección de los segmentos cerrados ab y cd.

 - Requerimientos:
    ====> Point
    ====> OnSegment en modo entero, o el on_segment de SegmentDistance en modo double

 - Funciones:
    ~ segment_inter(a, b, c, d) devuelve un vector vacío si no se intersectan,
      un punto si la intersección es única, o dos puntos extremos si se traslapan
      en un segmento.

 - Advertencias:
    ~ En caso de usar enteros, el punto único solo es correcto si tiene
      coordenadas enteras.
    ~ Los productos intermedios pueden hacer overflow en enteros.

 - Complejidad:
    ~ O(1)
*/

vector<Point> segment_inter(Point a, Point b, Point c, Point d) {
    auto oa = c.cross(d, a), ob = c.cross(d, b), oc = a.cross(b, c), od = a.cross(b, d);
    if (sign(oa) * sign(ob) < 0 && sign(oc) * sign(od) < 0) {
        return {(a * ob - b * oa) / (ob - oa)};
    }
    set<Point> st;
    if (on_segment(c, d, a)) st.insert(a);
    if (on_segment(c, d, b)) st.insert(b);
    if (on_segment(a, b, c)) st.insert(c);
    if (on_segment(a, b, d)) st.insert(d);
    return vector<Point>(st.begin(), st.end());
}