#include <bits/stdc++.h>

using namespace std;

vector<string> inp;

string get_forced(int i, string pref, string s) {
    if (i == pref.length()) return pref;

    bool something = false;
    char c = '#';
    if (pref[i] != '?') {
        something = true;
        c = pref[i];
    }
    for (int k = i + pref.length(); k < s.length(); k += pref.length()) {
        if (s[k] == '?' && !something) continue;
        if (s[k] != '?' && something && s[k] != c) {
            return get_forced(i + 1, pref, s);
        }
        if (s[k] != '?' && !something) {
            string npref = pref;
            npref[i] = s[k];
            return get_forced(i + 1, npref, s);
        }
    }
    return get_forced(i + 1, pref, s);
}

bool try_cover(string pref, string s) {
    for (int i = 0; i < pref.length(); i++) {
        for (int j = i + pref.length(); j < s.length(); j += pref.length()) {
            if (s[j] == '?') continue;
            if (pref[i] != s[j]) {
                return false;
            }
        }
    }
    return true;
}

void p1() {
    int res = 0;
    for (const string& s: inp) {
        bool found = false;
        for (int i = 1; i < s.length(); i++) {
            string pref = s.substr(0, i);
            string forced = get_forced(0, pref, s);
            if (try_cover(forced, s)) {
                res += i;
                found = true;
                break;
            }
        }
        if (!found) {
            res += s.length();
        }
    }
    cout << res << endl;
}


void p2() {
    string s;
    for (const auto& p: inp) {
        s += p;
    }

    int res = 0;
    for (int i = 1; i < s.length(); i++) {
        string pref = s.substr(0, i);
        string forced = get_forced(0, pref, s);
        int q = 0;
        for (const auto& r: forced) {
            if (r == '?') q++;
        }
        if (try_cover(forced, s)) {
            res = i;
            break;
        }
    }

    cout << res << endl;
}

int main() {
    string s;
    while (cin >> s) {
        inp.push_back(s);
    }

    p2();
}
