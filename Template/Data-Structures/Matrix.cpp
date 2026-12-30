/*
 - Descripción:
    ~ Matriz rectangular n x m con multiplicación y exponenciación binaria.

 - Inicialización:
    ~ Matrix(n, m) inicializa una matriz n x m llena de ceros.
    ~ Matrix(n) inicializa una matriz cuadrada n x n llena de ceros.
    ~ Matrix(A) inicializa la matriz copiando un vvll.

 - Funciones:
    ~ A * B multiplica matrices. Requiere columnas(A) == filas(B).
    ~ A.pow(e) devuelve A^e, con e >= 0. Requiere que A sea cuadrada.

 - Variables:
    ~ mat guarda la matriz.

 - Complejidad:
    ~ O(n * p * m) multiplicar (n x p) por (p x m)
    ~ O(n^3 log e) exponenciación
*/

struct Matrix {
    vvll mat;
    Matrix(ll n = 0): mat(n, vll(n)) {}
    Matrix(ll n, ll m): mat(n, vll(m)) {}
    Matrix(const vvll& A): mat(A) {}

    Matrix operator*(const Matrix& other) const {
        ll n = ll(mat.size()), p = ll(mat[0].size()), m = ll(other.mat[0].size());
        Matrix ret(n, m);
        for (int i = 0; i < n; i++) for (int j = 0; j < p; j++) {
            for (int k = 0; k < m; k++) ret.mat[i][k] += mat[i][j] * other.mat[j][k];
        }
        return ret;
    }
    Matrix pow(ll e) const {
        ll n = ll(mat.size());
        Matrix ret(n), pot(*this);
        for (int i = 0; i < n; i++) ret.mat[i][i] = 1;
        while (e > 0) {
            if (e & 1) ret = ret * pot;
            pot = pot * pot;
            e >>= 1;
        }
        return ret;
    }
};