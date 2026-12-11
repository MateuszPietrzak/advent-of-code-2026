#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

enum Op {
    PLUS,
    MINUS
};

enum If {
    NONE,
    GT,
    LT
};

struct Command {
    Op op;
    ll val;
    If cond;
    ll cond_v;
};

vector<Command> coms;

void print_com(const Command& c) {
    if (c.op == PLUS) {
        cout << "plus ";
    } else {
        cout << "minus ";
    }
    cout << c.val;
    if (c.cond == GT) {
        cout << " GT " << c.cond_v;
    } else if (c.cond == LT) {
        cout << " LT " << c.cond_v;
    }
    cout << endl;
}

void p1() {
    ll res = 2026;

    for (const auto& c: coms) {
        if (c.cond == GT && res <= c.cond_v) continue;
        if (c.cond == LT && res >= c.cond_v) continue;
        if (c.op == PLUS) {
            res += c.val;
        } else {
            res = c.val - res;
        }
    }

    cout << res << endl;
}

int main() {
    regex r_plus("^acc = acc \\+ ([-]?\\d+)$");
    regex r_minus("^acc = ([-]?\\d+) - acc$");
    regex r_plus_if("^acc = acc \\+ ([-]?\\d+) if acc (.) ([-]?\\d+)$");
    regex r_minus_if("^acc = ([-]?\\d+) - acc if acc (.) ([-]?\\d+)$");
    smatch match;
    string s;
    while (getline(cin, s)) {
        if (regex_match(s, match, r_plus)) {
            ll num = stol(match[1]);
            coms.push_back({PLUS, num, NONE, 0});
        } else if (regex_match(s, match, r_minus)) {
            ll num = stol(match[1]);
            coms.push_back({MINUS, num, NONE, 0});
        } else if (regex_match(s, match, r_plus_if)) {
            ll num = stol(match[1]);
            string scond = match[2];
            If cond = scond[0] == '>' ? GT : LT;
            ll cond_num = stol(match[3]);
            coms.push_back({PLUS, num, cond, cond_num});
        } else if (regex_match(s, match, r_minus_if)) {
            ll num = stol(match[1]);
            string scond = match[2];
            If cond = scond[0] == '>' ? GT : LT;
            ll cond_num = stol(match[3]);
            coms.push_back({MINUS, num, cond, cond_num});
        }
    }

    p1();
}
