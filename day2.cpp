#include <bits/stdc++.h>

using namespace std;

string s;

void p1() {
    map<char, int> assoc;
    assoc['r'] = 0;
    assoc['o'] = 1;
    assoc['y'] = 2;
    assoc['g'] = 3;
    assoc['b'] = 4;
    assoc['v'] = 5;

    int res = 0;
    int v = 0;

    for (const auto& c: s) {
        int t = (assoc[c] - v + 6) % 6;
        v += t;
        v %= 6;
        if (t == 0) t = 6;
        res += t;
    }
    cout << res << endl;
}

void p2() {
    map<char, int> assoc;
    assoc['r'] = 0;
    assoc['o'] = 1;
    assoc['y'] = 2;
    assoc['g'] = 3;
    assoc['b'] = 4;
    assoc['v'] = 5;

    int res = 0;
    int v = 0;

    sort(s.begin(), s.end(), [&assoc](char a, char b) {
        int a1 = assoc[a];
        int b1 = assoc[b];
        if (a1 == 0) a1 = 6;
        if (b1 == 0) b1 = 6;
        return a1 > b1;
    });

    for (const auto& c: s) {
        int t = (assoc[c] - v + 6) % 6;
        v += t;
        v %= 6;
        if (t == 0) t = 6;
        res += t;
    }
    cout << res << endl;
}

int main() {
    cin >> s;

    p2();
}
