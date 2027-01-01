/*
 - Descripción:
    ~ Set ordenado basado en un árbol balanceado con soporte para
      consultas de orden estadístico (PBDS).

 - Inicialización:
    ~ OrderedSet<T> crea un set vacío de elementos tipo T.

 - Funciones:
    ~ insert(x), erase(x), find(x), lower_bound(x), upper_bound(x) y
      size() funcionan igual que en std::set.
    ~ order_of_key(x) devuelve la cantidad de elementos menores que x.
    ~ find_by_order(k) devuelve un iterador al k-ésimo elemento (0-indexado),
      o end() si k está fuera de rango.
    ~ join(other) une ambos árboles si todos los elementos de uno son
      menores que los del otro.

 - Advertencias:
    ~ No permite elementos repetidos.
    ~ Para simular un multiset, utiliza pair<T, ll> con un identificador
      único para cada elemento.

 - Complejidad:
    ~ O(1) para size().
    ~ O(log n) para el resto de operaciones.
*/

#include <bits/extc++.h>
using namespace __gnu_pbds;

template<class T>
using OrderedSet = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
