#include<bits/stdc++.h>

using namespace std;

int n;
int tab[150][150];

void p1() {
    int res = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 1; k + i < n && k + j < n; k++) {
                if (tab[i][j] && tab[i][j + k] && tab[i + k][j] && tab[i + k][j + k]) {
                    res++;
                }
            }
        }
    }
    cout << res << endl;
}

void p2() {
    int res = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 1; k + i < n && k + j < n; k++) {
                for (int l = -k; l < k; l++) {
                    if (i + l < 0 || i + l >= n) continue;
                    if (j - l < 0 || j - l >= n) continue;
                    if (i + k + l < 0 || i + k + l >= n) continue;
                    if (j + k - l < 0 || j + k - l >= n) continue;
                    if (tab[i][j] && tab[i + l][j + k] && tab[i + k][j - l] && tab[i + k + l][j + k - l]) {
                        res++;
                    }
                }
            }
        }
    }
    cout << res << endl;
}

int main() {
    string s;
    for (int i = 0; cin >> s; i++) {
        n = s.length();
        for (int j = 0; j < s.length(); j++) {
            tab[i][j] = s[j] == '.' ? 0 : 1;
        }
    }

    p2();
}
