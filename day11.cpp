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

vector<pair<ll, ll>> coagulate(const vector<pair<ll, ll>>& v) {
    vector<pair<ll, ll>> res{};
    for (int i = 0; i < v.size(); i++) {
        res.push_back(v[i]);
        while (i < v.size() - 1 && v[i].second + 1 == v[i + 1].first) {
            i++;
            res[res.size() - 1].second = v[i].second;
        }
    }
    return res;
}

void p2() {
    vector<pair<ll, ll>> ths, prev;
    ths.emplace_back(2026, 2026);

    for (int i = coms.size() - 1; i >= 0; i--) {
        prev = std::move(ths);
        ths.clear();
        const Command& c = coms[i];
        for (const auto& [i, j]: prev) {
            if (c.cond == NONE && c.op == PLUS) {
                ths.emplace_back(i - c.val, j - c.val);
            } else if (c.cond == NONE && c.op == MINUS) {
                ths.emplace_back(c.val - j, c.val - i);
            } else if (c.cond ==  GT && c.op == PLUS) {
                ll ni = i - c.val;
                ll nj = j - c.val;
                set<ll> cuts;
                cuts.insert(ni);
                cuts.insert(nj + 1);
                cuts.insert(i);
                cuts.insert(j + 1);
                cuts.insert(c.cond_v + 1);
                vector<ll> cutsv(cuts.begin(), cuts.end());
                for (int k = 0; k < cutsv.size() - 1; k++) {
                    ll beg = cutsv[k];
                    ll end = cutsv[k + 1] - 1;
                    ll obeg = beg;
                    ll oend = end;
                    if (beg > c.cond_v) {
                        beg += c.val;
                        end += c.val;
                    }
                    if (beg >= i && end <= j) {
                        ths.emplace_back(obeg, oend);
                    }
                }
            } else if (c.cond == LT && c.op == PLUS) {
                ll ni = i - c.val;
                ll nj = j - c.val;
                set<ll> cuts;
                cuts.insert(ni);
                cuts.insert(nj + 1);
                cuts.insert(i);
                cuts.insert(j + 1);
                cuts.insert(c.cond_v);
                vector<ll> cutsv(cuts.begin(), cuts.end());
                for (int k = 0; k < cutsv.size() - 1; k++) {
                    ll beg = cutsv[k];
                    ll end = cutsv[k + 1] - 1;
                    ll obeg = beg;
                    ll oend = end;
                    if (beg < c.cond_v) {
                        beg += c.val;
                        end += c.val;
                    }
                    if (beg >= i && end <= j) {
                        ths.emplace_back(obeg, oend);
                    }
                }
            } else if (c.cond ==  GT && c.op == MINUS) {
                ll ni = c.val - j;
                ll nj = c.val - i;
                set<ll> cuts;
                cuts.insert(ni);
                cuts.insert(nj + 1);
                cuts.insert(i);
                cuts.insert(j + 1);
                cuts.insert(c.cond_v + 1);
                vector<ll> cutsv(cuts.begin(), cuts.end());
                for (int k = 0; k < cutsv.size() - 1; k++) {
                    ll beg = cutsv[k];
                    ll end = cutsv[k + 1] - 1;
                    ll obeg = beg;
                    ll oend = end;
                    if (beg > c.cond_v) {
                        beg = c.val - oend;
                        end = c.val - obeg;
                    }
                    if (beg >= i && end <= j) {
                        ths.emplace_back(obeg, oend);
                    }
                }
            } else if (c.cond == LT && c.op == MINUS) {
                ll ni = c.val - j;
                ll nj = c.val - i;
                set<ll> cuts;
                cuts.insert(ni);
                cuts.insert(nj + 1);
                cuts.insert(i);
                cuts.insert(j + 1);
                cuts.insert(c.cond_v);
                vector<ll> cutsv(cuts.begin(), cuts.end());
                for (int k = 0; k < cutsv.size() - 1; k++) {
                    ll beg = cutsv[k];
                    ll end = cutsv[k + 1] - 1;
                    ll obeg = beg;
                    ll oend = end;
                    if (beg < c.cond_v) {
                        beg = c.val - oend;
                        end = c.val - obeg;
                    }
                    if (beg >= i && end <= j) {
                        ths.emplace_back(obeg, oend);
                    }
                }
            }
        }
        sort(ths.begin(), ths.end());
        ths = coagulate(ths);
    }
    ll res = 0;
    for (const auto& [i, j]: ths) {
        res += j - i + 1;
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

    p2();
}
