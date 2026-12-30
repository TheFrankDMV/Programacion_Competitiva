/*
 - Descripción:
    ~ Number Theoretic Transform (NTT) para convoluciones de polinomios.
    ~ Los coeficientes usan índices 0-indexados.
    ~ Permite calcular devuelve C, donde C[x] = sum_i (A[i] * B[x - i]).

 - Requerimientos:
    ====> Modpow

 - Funciones:
    ~ ntt(A) aplica la transformada al vector A. Su tamaño debe ser potencia de 2.
    ~ conv_ntt(A, B) devuelve la convolución de A y B módulo MOD.

 - Advertencias:
    ~ Los coeficientes de entrada deben estar en [0, MOD).
    ~ MOD debe ser un primo de la forma c * 2^k + 1 y ROOT debe ser raíz
      primitiva de MOD. El tamaño máximo de la convolución no puede exceder 2^k.
    ~ Primos útiles de la forma c * 2^k + 1, todos con ROOT = 62:
      998244353 = 119 * 2^23 + 1
      167772161 = 5 * 2^25 + 1
      469762049 = 7 * 2^26 + 1
      1004535809 = 479 * 2^21 + 1
      1012924417 = 483 * 2^21 + 1
    ~ Para convolución manual: aplica NTT a los arreglos de entrada, multiplica
      punto a punto, divide entre N, aplica reverse(start + 1, end) y aplica
      NTT de vuelta.

 - Complejidad:
    ~ O(n log n) ntt y conv_ntt
    ~ Memoria: O(n)
*/

const ll MOD = 998244353;
const ll ROOT = 62;

void ntt(vll& A) {
    ll n = ll(A.size()), L = 31 - __builtin_clz(n);
    static vll rt(2, 1);
    for (static int k = 2, s = 2; k < n; k *= 2, s++) {
        rt.resize(n);
        ll z[] = {1, modpow(ROOT, MOD >> s, MOD)};
        for (int i = k; i < 2 * k; i++) {
            rt[i] = (rt[i / 2] * z[i & 1]) % MOD;
        }
    }
    vll rev(n);
    for (int i = 0; i < n; i++) {
        rev[i] = (rev[i / 2] | (i & 1) << L) / 2;
        if (i < rev[i]) swap(A[i], A[rev[i]]);
    }
    for (int len = 1; len < n; len *= 2) {
        for (int i = 0; i < n; i += 2 * len) {
            for (int j = 0; j < len; j++) {
                ll x = A[i + j], y = (rt[j + len] * A[i + j + len]) % MOD;
                A[i + j] = x + y - (x + y >= MOD ? MOD : 0);
                A[i + j + len] = x - y + (x >= y ? 0 : MOD);
            }
        }
    }
}

vll conv_ntt(const vll& A, const vll& B) {
    if (A.empty() || B.empty()) return {};
    ll sz = ll(A.size() + B.size() - 1), e = 32 - __builtin_clz(sz);
    ll n = 1ll << e, inv_n = inv(n);
    vll L(A), R(B), ret(n);
    L.resize(n); R.resize(n);
    ntt(L); ntt(R);
    for (int i = 0; i < n; i++) {
        ret[-i & (n - 1)] = ((L[i] * R[i]) % MOD * inv_n) % MOD;
    }
    ntt(ret);
    return {ret.begin(), ret.begin() + sz};
}