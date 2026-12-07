#include <bits/stdc++.h>
#include <z3++.h>

using namespace std;

z3::context ctx;
z3::solver solver(ctx);
map<string, pair<z3::expr, z3::expr>> coords;

pair<z3::expr, z3::expr> add_var(string s) {
    if (coords.find(s) == coords.end()) {
        string label_x = s + "_x";
        string label_y = s + "_y";
        coords.emplace(s, make_pair(ctx.real_const(label_x.c_str()), ctx.real_const(label_y.c_str())));
    }
    pair<z3::expr, z3::expr> res = (*coords.find(s)).second;
    return res;
}

void p1() {
    z3::model m = solver.get_model();
    auto [x, y] = add_var("SHOVEL");
    cout << m.eval(x).get_numeral_int() << "," << m.eval(y).get_numeral_int() << endl;
}

void p2() {
    z3::model m = solver.get_model();
    auto [x, y] = add_var("X");
    cout << m.eval(x).get_numeral_int() << "," << m.eval(y).get_numeral_int() << endl;
}

int main() {
    string s;

    regex r_at("(\\w+) is at (\\d+),(\\d+)");
    regex r_between("(\\w+) is between (\\w+) and (\\w+)");
    regex r_from("(\\w+) is ([-\\+]\\d+),([-\\+]\\d+) from (\\w+)");
    smatch match;

    while (getline(cin, s)) {
        if (regex_match(s, match, r_between)) {
            string e, a, b;
            e = match[1];
            a = match[2];
            b = match[3];
            auto [ex, ey] = add_var(e);
            auto [ax, ay] = add_var(a);
            auto [bx, by] = add_var(b);
            solver.add(ex * 2 == ax + bx);
            solver.add(ey * 2 == ay + by);
        } else if (regex_match(s, match, r_at)) {
            string e;
            int x, y;
            e = match[1];
            x = stoi(match[2]);
            y = stoi(match[3]);
            auto [ex, ey] = add_var(e);
            solver.add(ex == x);
            solver.add(ey == y);
        } else if (regex_match(s, match, r_from)){
            string e, a;
            int x, y;
            e = match[1];
            x = stoi(match[2]);
            y = stoi(match[3]);
            a = match[4];
            auto [ex, ey] = add_var(e);
            auto [ax, ay] = add_var(a);
            solver.add(ex == ax + x);
            solver.add(ey == ay + y);
        }
    }

    cout << solver.check() << endl;

    p2();
}
