#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long llu;

string seed;
llu start;
llu length;

void p1() {
    string s = seed;
    int n = 1;
    while (s.length() < start + length) {
        for (int i = 2 * n - 2; i >= n - 1; i--) {
            s += s[i];
        }
        n++;
    }
    cout << s.substr(start - 1, length) << endl;
}

void p2() {
    start += 100000000000000;
    string s = seed;
    int n = 1;
    llu l = seed.length();
    while (s.length() < 30000000) {
        for (int i = 2 * n - 2; i >= n - 1; i--) {
            s += s[i];
        }
        l += n;
        n++;
    }
    while (l + n < start) {
        l += n;
        n++;
    }
    start -= l;
    string ns {};
    while (ns.length() < start + length) {
        for (int i = 2 * n - 2; i >= n - 1; i--) {
            ns += s[i];
        }
        l += n;
        n++;
    }
    cout << ns.substr(start - 1, length) << endl;
}

int main() {
    regex r_seed("^Seed: (\\w+)$");
    regex r_start("^Password start: (\\d+)$");
    regex r_length("^Password length: (\\d+)$");
    smatch match;

    string s;
    getline(cin, s);
    regex_match(s, match, r_seed);
    seed = match[1];

    getline(cin, s);
    regex_match(s, match, r_start);
    start = stoi(match[1]);

    getline(cin, s);
    regex_match(s, match, r_length);
    length = stoi(match[1]);

    p2();
}
