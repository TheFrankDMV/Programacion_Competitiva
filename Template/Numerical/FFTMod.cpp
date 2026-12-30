/*
 - Descripción:
    ~ Convolución de polinomios módulo un entero arbitrario usando FFT partida.
    ~ No requiere que el módulo sea primo ni que tenga raíces potencia de 2.
    ~ Los coeficientes usan índices 0-indexados.
    ~ Permite calcular C donde C[x] = sum_i (A[i] * B[x - i]).

 - Requerimientos:
    ====> FFT
    ====> FastMod

 - Funciones:
    ~ conv_fft_mod(a, b, mod) devuelve la convolución de a y b módulo mod.

 - Advertencias:
    ~ Los coeficientes de entrada deben estar en [0, mod).
    ~ Requiere 2 <= mod < 2^31.
    ~ La precisión es segura si n * log2(n) * mod < 8.6e14, donde n es el
      tamaño de la transformada. En la práctica aguanta más, pero si se excede
      demasiado conviene usar multi-NTT con CRT.
    ~ FastMod se usa porque el módulo se conoce hasta ejecución.

 - Complejidad:
    ~ O(n log n) conv_fft_mod
    ~ Memoria: O(n)
*/

vll conv_fft_mod(const vll& A, const vll& B, ll mod) {
    if (A.empty() || B.empty()) return {};
    vll res(A.size() + B.size() - 1);
    ll e = 32 - __builtin_clz(ll(res.size())), n = 1ll << e;
    ll cut = ll(sqrtl(ld(mod)));
    vector<cd> L(n), R(n), outl(n), outs(n);
    for (int i = 0; i < ll(A.size()); i++) L[i] = cd(A[i] / cut, A[i] % cut);
    for (int i = 0; i < ll(B.size()); i++) R[i] = cd(B[i] / cut, B[i] % cut);
    fft(L); fft(R);
    for (int i = 0; i < n; i++) {
        ll j = -i & (n - 1);
        outl[j] = (L[i] + conj(L[j])) * R[i] / (2.0 * n);
        outs[j] = (L[i] - conj(L[j])) * R[i] / (2.0 * n) / cd(0, 1);
    }
    fft(outl); fft(outs);
    FastMod fm(mod);
    for (int i = 0; i < ll(res.size()); i++) {
        ll av = llround(real(outl[i])), cv = llround(imag(outs[i]));
        ll bv = llround(imag(outl[i])) + llround(real(outs[i]));
        av = fm.reduce(av);
        bv = fm.reduce(av * cut + bv);
        res[i] = fm.reduce(bv * cut + cv);
    }
    return res;
}