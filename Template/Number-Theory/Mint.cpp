/*
 - Descripción:
    ~ Enteros módulo MOD, normalizados automáticamente a [0, MOD). Permiten
      escribir aritmética modular casi con la misma sintaxis de los enteros.

 - Inicialización:
    ~ Como el constructor es implicito se le puede asignar directamente su valor
      como a los enteros.
    ~ Adicionalmente se puede operar (+, -, *, /) con otros enteros aunque no
      sean del tipo Mint.

 - Funciones:
    ~ Operadores (+, -, *, /, ==, !=) se utilizan igual que con los enteros.
    ~ modpow(e) calcula a^e módulo MOD, donde e debe ser no negativo.
    ~ inv() calcula el inverso multiplicativo, requiere MOD primo y valor
      distinto de 0.
    ~ Entrada/Salida funcionan igual que con enteros (cin/cout).

 - Advertencias:
    ~ Requiere que MOD <= 3037000500. La implementacion hace la multiplicación
    directamente con ll.
    ~ Para módulos mayores hay que cambiar la multiplicación a enteros de
      128 bits.

 - Complejidad:
    ~ O(1) para (+, -, *)
    ~ O(log e) para modpow(e)
    ~ O(log MOD) para inv() y (/)
*/

const ll MOD = 998244353;

struct Mint {
    ll x;
    Mint(): x(0) {}
    Mint(ll val) {
        x = val % MOD;
        if (x < 0) x += MOD;
    }

    Mint& operator+=(const Mint& other) {
        x += other.x;
        if (x >= MOD) x -= MOD;
        return *this;
    }
    Mint& operator-=(const Mint& other) {
        x -= other.x;
        if (x < 0) x += MOD;
        return *this;
    }
    Mint& operator*=(const Mint& other) {
        x = x * other.x % MOD;
        return *this;
    }
    Mint& operator/=(const Mint& other) {
        return *this *= other.inv();
    }

    friend Mint operator+(Mint a, const Mint& b) { return a += b; }
    friend Mint operator-(Mint a, const Mint& b) { return a -= b; }
    friend Mint operator*(Mint a, const Mint& b) { return a *= b; }
    friend Mint operator/(Mint a, const Mint& b) { return a /= b; }

    Mint operator-() const { return Mint(0) - *this; }
    bool operator==(const Mint& other) const { return x == other.x; }
    bool operator!=(const Mint& other) const { return x != other.x; }

    Mint modpow(ll e) const {
        Mint ret(1), pot = *this;
        while (e > 0) {
            if (e & 1) ret *= pot;
            pot *= pot;
            e >>= 1;
        }
        return ret;
    }
    Mint inv() const { return modpow(MOD - 2); }

    friend ostream& operator<<(ostream& out, const Mint& a) {
        return out << a.x;
    }
    friend istream& operator>>(istream& in, Mint& a) {
        ll val = 0;
        in >> val;
        a = Mint(val);
        return in;
    }
};