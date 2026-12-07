#include <bits/stdc++.h>

using namespace std;

struct At {
    int x;
    int y;
};

struct From {
    int x;
    int y;
    string target;
};

struct Between {
    string fst;
    string snd;
};

struct Direction {
    string src;
    enum { AT, FROM, BETWEEN } type;
    int x;
    int y;
    string a;
    string b;

    Direction() {};
    Direction(string src, Between b): src(src), type(BETWEEN), a(b.fst), b(b.snd) {}
    Direction(string src, From f): src(src), type(FROM), x(f.x), y(f.y), a(f.target) {}
    Direction(string src, At a): src(src), type(AT), x(a.x), y(a.y) {}
    ~Direction() {};
};

map<string, Direction> directions;

void print_dir(const string& s) {
    Direction& dir = directions[s];
    cout << dir.src << ": ";
    switch (dir.type) {
        case Direction::AT:
            cout << "at (" << dir.x << ", " << dir.y << ")" << endl;
            break;
        case Direction::BETWEEN:
            cout << "between " << dir.a << " and " << dir.b << endl;
            break;
        case Direction::FROM:
            cout << "(" << dir.x << ", " << dir.x << ") from " << dir.a << endl;
            break;
    }
}

void find(const string& s) {
    Direction& dir = directions[s];
    switch (dir.type) {
        case Direction::AT:
            return;
        case Direction::BETWEEN: {
            find(dir.a);
            find(dir.b);
            const Direction& da = directions[dir.a];
            const Direction& db = directions[dir.b];
            dir.type = Direction::AT;
            dir.x = (da.x + db.x) / 2;
            dir.y = (da.y + db.y) / 2;
            dir.a = "";
            dir.b = "";
            return;
        }
        case Direction::FROM: {
            find(dir.a);
            const Direction& da = directions[dir.a];
            dir.type = Direction::AT;
            dir.x += da.x;
            dir.y += da.y;
            dir.a = "";
            dir.b = "";
            return;
        }
    }
}

void p1() {
    find("SHOVEL");
    print_dir("SHOVEL");
}

int main() {
    string s;

    while (cin >> s) {
        string a, b;
        cin >> a >> b;
        if (b == "between") {
            cin >> a >> b >> b;
            Between btw = {
                a,
                b
            };
            directions[s] = Direction(s, btw);
        } else if (b == "at") {
            getline(cin, a, ',');
            cin >> b;
            int x = stoi(a);
            int y = stoi(b);
            At at = {
                x,
                y
            };
            directions[s] = Direction(s, at);
        } else {
            cin >> a >> a;
            stringstream ss(b);
            char tmp;
            string num;
            getline(ss, num, ',');
            int x = stoi(num);
            getline(ss, num, ',');
            int y = stoi(num);
            From from = {
                x,
                y,
                a
            };
            directions[s] = Direction(s, from);
        }
    }

    for (const auto& [k, v]: directions) {
        print_dir(k);
    }

    cout << "===========================" << endl;

    p1();
}
