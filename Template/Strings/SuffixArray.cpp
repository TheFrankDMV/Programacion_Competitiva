/*
 - Descripción:
    ~ Suffix Array de una string.
    ~ sa[i] es la posición donde empieza el i-ésimo sufijo en orden lexicográfico.
    ~ lcp[i] es la longitud del prefijo común entre los sufijos sa[i] y sa[i - 1].
    ~ Ambos incluyen al sufijo vacío al inicio.

 - Inicialización:
    ~ SuffixArray(s) construye sa y lcp de s.

 - Funciones:
    ~ occurrences(p) devuelve la cantidad de ocurrencias de p en s.

 - Advertencias:
    ~ s y p no deben contener '\0'.

 - Complejidad:
    ~ O(n log n) construir
    ~ O(|p| log n) occurrences
*/

struct SuffixArray {
    string s;
    vector<int> sa, lcp;

    SuffixArray(const string& t): s(t) {
        s.push_back(0);
        ll n = ll(s.size()), lcp_len = 0, u, v;
        vector<int> rank(s.begin(), s.end()), temp(n), cnt(max(n, 256ll));
        sa = lcp = temp; iota(sa.begin(), sa.end(), 0);
        for (int len = 0, groups = 0, lim = 256; groups < n; len = max(1, len * 2), lim = groups) {
            ll pos = len; iota(temp.begin(), temp.end(), n - len);
            fill(cnt.begin(), cnt.end(), 0);
            for (int i = 0; i < n; i++) {
                if (sa[i] >= len) temp[pos++] = sa[i] - len;
            }
            for (int i = 0; i < n; i++) cnt[rank[i]]++;
            for (int i = 1; i < lim; i++) cnt[i] += cnt[i - 1];
            for (int i = n; i--;) sa[--cnt[rank[temp[i]]]] = temp[i];
            swap(rank, temp);
            groups = 1; rank[sa[0]] = 0;
            for (int i = 1; i < n; i++) {
                u = sa[i - 1]; v = sa[i];
                rank[v] = ((temp[u] == temp[v] && temp[u + len] == temp[v + len]) ? groups - 1 : groups++);
            }
        }
        for (int i = 0, other; i < n - 1; lcp[rank[i++]] = lcp_len) {
            if (lcp_len) lcp_len--;
            other = sa[rank[i] - 1];
            while (s[i + lcp_len] == s[other + lcp_len]) lcp_len++;
        }
        s.pop_back();
    }

    ll occurrences(const string& p) const {
        auto suffix_less = [&](int pos, const string& pat) {
            return s.compare(pos, pat.size(), pat) < 0;
        };
        auto pattern_less = [&](const string& pat, int pos) {
            return s.compare(pos, pat.size(), pat) > 0;
        };
        ll l = lower_bound(sa.begin(), sa.end(), p, suffix_less) - sa.begin();
        ll r = upper_bound(sa.begin(), sa.end(), p, pattern_less) - sa.begin();
        return r - l;
    }
};