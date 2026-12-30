/*
 - Descripción:
    ~ Mantiene una base de los valores generables como xor de subconjuntos.

 - Inicialización:
    ~ XorBasis() crea una base vacía para valores 0 <= x < 2^63.

 - Funciones:
    ~ insert(x, id) agrega x y devuelve si era independiente de los valores actuales.
    ~ minimize(x) devuelve el mínimo x xor y, donde y es generable por la base.
    ~ contains(x) devuelve si x es generable por la base.
    ~ maximize(x) devuelve el máximo x xor y, donde y es generable por la base.
    ~ rank() devuelve la cantidad de vectores independientes en la base.
    ~ recover(x) devuelve {se puede generar, ids}, ids es un subconjunto cuyo xor es x.


 - Advertencias:
    ~ basis[i] y basis_mask[i] son valores distintos: el primero es un xor numérico
      y el segundo marca qué posiciones de ids lo forman.
    ~ Para recuperar el subconjunto de minimize/maximize, si ret = minimize(x) o
      ret = maximize(x), usa recover(x xor ret).
    ~ recover devuelve los id pasados a insert, no necesariamente índices del arreglo.
    ~ Los id pasados a insert deben ser distintos para que recover sea interpretable.
    ~ La cantidad de valores generables es 2^rank().

 - Complejidad:
    ~ O(log MAX) por operación
*/

struct XorBasis {
    vll basis, basis_mask, ids;

    XorBasis(): basis(63), basis_mask(63) {}

    bool insert(ll x, ll id) {
        if (ll(ids.size()) >= 63) return false;
        ll mask = (1ll << ll(ids.size()));
        for (int i = 62; i >= 0; i--) {
            if (!((x >> i) & 1)) continue;
            if (!basis[i]) {
                basis[i] = x; basis_mask[i] = mask;
                ids.push_back(id);
                return true;
            }
            x ^= basis[i]; mask ^= basis_mask[i];
        }
        return false;
    }

    ll minimize(ll x) const {
        for (int i = 62; i >= 0; i--) if (((x >> i) & 1) && basis[i]) x ^= basis[i];
        return x;
    }
    bool contains(ll x) const { return minimize(x) == 0; }

    ll maximize(ll x) const {
        for (int i = 62; i >= 0; i--) if ((x ^ basis[i]) > x) x ^= basis[i];
        return x;
    }

    ll rank() const {
        ll ret = 0;
        for (ll x : basis) ret += (x != 0);
        return ret;
    }

    pair<bool, vll> recover(ll x) const {
        ll mask = 0;
        for (int i = 62; i >= 0; i--) {
            if (!((x >> i) & 1)) continue;
            if (!basis[i]) return {false, {}};
            x ^= basis[i]; mask ^= basis_mask[i];
        }
        if (x) return {false, {}};

        vll ret;
        for (int i = 0; i < ll(ids.size()); i++) {
            if ((mask >> i) & 1) ret.push_back(ids[i]);
        }
        return {true, ret};
    }
};