/*
 - Descripción:
    ~ Set ordenado con acceso por orden estadístico usando policy-based data
      structures.

 - Inicialización:
    ~ OrderedTree inicializa un set ordenado vacío.

 - Funciones:
    ~ insert(x), erase(x), find(x), lower_bound(x), upper_bound(x), size() funcionan
      como en el set.
    ~ order_of_key(x) devuelve cuántos elementos son estrictamente menores que x.
    ~ find_by_order(k) devuelve un iterador al k-ésimo elemento, 0-indexado.
    ~ join(other) fusiona other en el árbol si todos sus elementos son menores
      o todos son mayores.

 - Advertencias:
    ~ No permite elementos repetidos.
    ~ Es un set, no un multiset. Para multiset cambia ll por pair<ll, ll>.

 - Complejidad:
    ~ O(1) size()
    ~ O(log n) el resto de operaciones

*/

#include <bits/extc++.h>
using namespace __gnu_pbds;

using OrderedTree = tree<ll, null_type, less<ll>, rb_tree_tag, tree_order_statistics_node_update>;