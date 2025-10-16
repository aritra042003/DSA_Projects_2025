// file: pattern_search.cpp
#include <bits/stdc++.h>
using namespace std;

// KMP: compute LPS (longest proper prefix which is suffix)
vector<int> computeLPS(const string &pat) {
    int n = pat.size();
    vector<int> lps(n);
    lps[0] = 0;
    int len = 0, i = 1;
    while (i < n) {
        if (pat[i] == pat[len]) lps[i++] = ++len;
        else if (len) len = lps[len-1];
        else lps[i++] = 0;
    }
    return lps;
}
vector<int> KMPsearch(const string &txt, const string &pat) {
    vector<int> ans;
    if (pat.empty()) return ans;
    auto lps = computeLPS(pat);
    int i = 0, j = 0;
    while (i < (int)txt.size()) {
        if (txt[i] == pat[j]) { i++; j++; }
        if (j == (int)pat.size()) { ans.push_back(i - j); j = lps[j-1]; }
        else if (i < (int)txt.size() && txt[i] != pat[j]) {
            if (j) j = lps[j-1]; else i++;
        }
    }
    return ans;
}

// Rabin-Karp (single pattern)
vector<int> RabinKarp(const string &txt, const string &pat) {
    vector<int> ans;
    int n = txt.size(), m = pat.size();
    if (m == 0 || m > n) return ans;
    const long long base = 256, mod = 1000000007LL;
    long long ph = 0, th = 0, power = 1;
    for (int i = 0; i < m; ++i) {
        ph = (ph * base + pat[i]) % mod;
        th = (th * base + txt[i]) % mod;
        if (i) power = (power * base) % mod;
    }
    for (int i = 0; i + m <= n; ++i) {
        if (ph == th) { // possible match -> verify
            if (txt.substr(i, m) == pat) ans.push_back(i);
        }
        if (i + m < n) {
            th = ( (th - txt[i]*power % mod + mod) * base + txt[i+m]) % mod;
        }
    }
    return ans;
}

int main() {
    string text = "ababcabcabababd";
    string pat  = "ababd";

    cout << "KMP matches at indices: ";
    for (int idx : KMPsearch(text, pat)) cout << idx << " ";
    cout << "\nRabin-Karp matches at indices: ";
    for (int idx : RabinKarp(text, pat)) cout << idx << " ";
    cout << "\n";
}
