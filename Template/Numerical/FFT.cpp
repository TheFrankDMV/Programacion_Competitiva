/*
 - Descripción:
    ~ Fast Fourier Transform (FFT) para convoluciones de polinomios.
    ~ Los coeficientes usan índices 0-indexados.
    ~ Permite calcular C donde C[x] = sum_i (A[i] * B[x - i]).

 - Funciones:
    ~ fft(A) aplica la transformada al vector A. Su tamaño debe ser potencia de 2.
    ~ conv_fft_real(A, B) devuelve la convolución de dos vectores reales.
    ~ conv_fft(A, B) devuelve la convolución entera de A y B.

 - Advertencias:
    ~ La precisión es segura si (sum_i (A[i]^2 + B[i]^2)) * log2(n) < 9e14.
      En la práctica aguanta alrededor de 1e16, pero para coeficientes más
      grandes conviene usar NTT o una convolución modular.

 - Complejidad:
    ~ O(n log n) fft y conv_fft
    ~ Memoria: O(n)
*/

using cd = complex<double>;
using cll = complex<long double>;

void fft(vector<cd>& A) {
    ll n = ll(A.size()), L = 31 - __builtin_clz(n);
    static vector<cll> R(2, 1);
    static vector<cd> rt(2, 1);
    for (static int k = 2; k < n; k *= 2) {
        R.resize(n); rt.resize(n);
        cll x = polar(1.0L, acos(-1.0L) / k);
        for (int i = k; i < 2 * k; i++) {
            rt[i] = R[i] = (i & 1 ? R[i / 2] * x : R[i / 2]);
        }
    }
    vll rev(n);
    for (int i = 0; i < n; i++) rev[i] = (rev[i / 2] | (i & 1) << L) / 2;
    for (int i = 0; i < n; i++) {
        if (i < rev[i]) swap(A[i], A[rev[i]]);
    }
    for (int len = 1; len < n; len *= 2) {
        for (int i = 0; i < n; i += 2 * len) {
            for (int j = 0; j < len; j++) {
                double xr = rt[j + len].real(), xi = rt[j + len].imag();
                double yr = A[i + j + len].real(), yi = A[i + j + len].imag();
                cd z(xr * yr - xi * yi, xr * yi + xi * yr);
                A[i + j + len] = A[i + j] - z;
                A[i + j] += z;
            }
        }
    }
}

vd conv_fft_real(const vd& A, const vd& B) {
    if (A.empty() || B.empty()) return {};
    vd res(A.size() + B.size() - 1);
    ll L = 32 - __builtin_clz(ll(res.size())), n = 1ll << L;
    vector<cd> in(n), out(n);
    copy(A.begin(), A.end(), in.begin());
    for (int i = 0; i < ll(B.size()); i++) in[i].imag(B[i]);
    fft(in);
    for (auto& x : in) x *= x;
    for (int i = 0; i < n; i++) {
        out[i] = in[-i & (n - 1)] - conj(in[i]);
    }
    fft(out);
    for (int i = 0; i < ll(res.size()); i++) {
        res[i] = imag(out[i]) / (4 * n);
    }
    return res;
}

vll conv_fft(const vll& A, const vll& B) {
    if (A.empty() || B.empty()) return {};
    vd DA(A.begin(), A.end()), DB(B.begin(), B.end());
    vd res = conv_fft_real(DA, DB);
    vll out(res.size());
    for (int i = 0; i < int(res.size()); i++) out[i] = llround(res[i]);
    return out;
}