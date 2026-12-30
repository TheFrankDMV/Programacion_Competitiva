/*
 - Descripción:
    ~ Number Theoretic Transform (NTT) usando Mint para convoluciones de
      polinomios.
    ~ Los coeficientes usan índices 0-indexados.
    ~ Permite calcular C donde C[x] = sum_i (A[i] * B[x - i]).

 - Requerimientos:
    ====> Mint

 - Funciones:
    ~ ntt(A) aplica la transformada al vector A. Su tamaño debe ser potencia de 2.
    ~ conv_ntt(A, B) devuelve la convolución de A y B módulo MOD.

 - Advertencias:
    ~ Los coeficientes de entrada deben estar en [0, MOD).
    ~ MOD debe ser un primo de la forma c * 2^k + 1 y ROOT debe ser raíz
      primitiva de MOD. El tamaño máximo de la convolución no puede exceder 2^k.
    ~ Para usar otro primo hay que cambiar manualmente MOD y ROOT.
    ~ Primos útiles de la forma c * 2^k + 1, todos con root = 62:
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

const ll ROOT = 62;

void ntt(vmint& A) {
    ll n = ll(A.size()), L = 31 - __builtin_clz(n);
    static vmint rt(2, 1);
    for (static int k = 2, s = 2; k < n; k *= 2, s++) {
        rt.resize(n);
        Mint z[] = {1, Mint(ROOT).modpow(MOD >> s)};
        for (int i = k; i < 2 * k; i++) {
            rt[i] = rt[i / 2] * z[i & 1];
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
                Mint z = rt[j + len] * A[i + j + len];
                A[i + j + len] = A[i + j] - z;
                A[i + j] += z;
            }
        }
    }
}

vmint conv_ntt(const vmint& A, const vmint& B) {
    if (A.empty() || B.empty()) return {};
    ll sz = ll(A.size() + B.size() - 1), e = 32 - __builtin_clz(sz);
    ll n = 1ll << e;
    Mint inv_n = Mint(1) / n;
    vmint L(A), R(B), ret(n);
    L.resize(n); R.resize(n);
    ntt(L); ntt(R);
    for (int i = 0; i < n; i++) {
        ret[-i & (n - 1)] = L[i] * R[i] * inv_n;
    }
    ntt(ret);
    return {ret.begin(), ret.begin() + sz};
}