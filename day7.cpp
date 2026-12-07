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
    cout << m.eval(x) << ", " << m.eval(y) << endl;
}

void p2() {
    z3::model m = solver.get_model();
    auto [x, y] = add_var("X");
    cout << m.eval(x) << ", " << m.eval(y) << endl;
}

int main() {
    string s;

    while (cin >> s) {
        string a, b;
        cin >> a >> b;
        if (b == "between") {
            cin >> a >> b >> b;
            auto [sx, sy] = add_var(s);
            auto [ax, ay] = add_var(a);
            auto [bx, by] = add_var(b);
            solver.add(sx * 2 == ax + bx);
            solver.add(sy * 2 == ay + by);
        } else if (b == "at") {
            getline(cin, a, ',');
            cin >> b;
            int x = stoi(a);
            int y = stoi(b);
            auto [sx, sy] = add_var(s);
            solver.add(sx == x);
            solver.add(sy == y);
        } else {
            cin >> a >> a;
            stringstream ss(b);
            char tmp;
            string num;
            getline(ss, num, ',');
            int x = stoi(num);
            getline(ss, num, ',');
            int y = stoi(num);
            auto [sx, sy] = add_var(s);
            auto [ax, ay] = add_var(a);
            solver.add(sx == ax + x);
            solver.add(sy == ay + y);
        }
    }

    cout << solver.check() << endl;

    p2();
}
