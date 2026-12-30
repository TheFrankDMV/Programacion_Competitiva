/*
 - Descripción:
    ~ Punto/vector 2D entero con operaciones básicas de geometría.

 - Inicialización:
    ~ Point(x, y) crea el punto (x, y).

 - Funciones:
    ~ dot(p) devuelve el producto punto con p.
    ~ cross(p) devuelve la componente z del producto cruz con p.
    ~ cross(a, b) devuelve el producto cruz de a - *this con b - *this.
    ~ dist2/dist devuelven la distancia cuadrada/euclidiana al origen.
    ~ angle() devuelve el ángulo con el eje x en [-pi, pi].
    ~ perp() rota 90° antihorario.
    ~ Al imprimir un punto p, se muestra (x, y).

 - Advertencias:
    ~ Los productos pueden hacer overflow.
    ~ operator/ usa división entera y trunca si la división no es exacta.
    ~ unit(), normal() y rotate() están comentadas porque requieren coordenadas
      reales.
    ~ Para geometría con coordenadas reales, cambia todos los ll de este archivo
      por double y descomenta esas funciones si las necesitas.

 - Complejidad:
    ~ O(1) por operación
*/

ll sign(ll x) { return (x > 0) - (x < 0); }

struct Point {
    ll x, y;
    explicit Point(ll x = 0, ll y = 0): x(x), y(y) {}

    bool operator<(Point p) const { return tie(x, y) < tie(p.x, p.y); }
    bool operator==(Point p) const { return tie(x, y) == tie(p.x, p.y); }
    bool operator!=(Point p) const { return tie(x, y) != tie(p.x, p.y); }

    Point operator+(Point p) const { return Point(x + p.x, y + p.y); }
    Point operator-(Point p) const { return Point(x - p.x, y - p.y); }
    Point operator*(ll d) const { return Point(x * d, y * d); }
    Point operator/(ll d) const { return Point(x / d, y / d); }

    ll dot(Point p) const { return x * p.x + y * p.y; }
    ll cross(Point p) const { return x * p.y - y * p.x; }
    ll cross(Point a, Point b) const { return (a - *this).cross(b - *this); }
    ll dist2() const { return x * x + y * y; }
    double dist() const { return sqrt(double(dist2())); }
    double angle() const { return atan2(y, x); }

    Point perp() const { return Point(-y, x); }

    // Point unit() const { return *this / dist(); }
    // Point normal() const { return perp().unit(); }
    // Point rotate(double a) const {
    //     return Point(x * cos(a) - y * sin(a), x * sin(a) + y * cos(a));
    // }

    friend ostream& operator<<(ostream& out, const Point& p) {
        return out << "(" << p.x << ", " << p.y << ")";
    }
};