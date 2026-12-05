#include <bits/stdc++.h>

using namespace std;

enum Op {
    append,
    mult,
    divs,
    change,
    octa,
    bksp
};

struct Button {
    Op op;
    int a;
    int b;
};

void print_button(const Button& button) {
    switch (button.op) {
        case append:
            cout << "append " << button.a;
            break;
        case mult:
            cout << "mult " << button.a;
            break;
        case divs:
            cout << "divs " << button.a;
            break;
        case change:
            cout << "change " << button.a << " " << button.b;
            break;
        case octa:
            cout << "octa";
            break;
        case bksp:
            cout << "bksp";
            break;
    }
}

Button parse(string s) {
    if (s[1] == 'o') {
        return { octa, 0, 0 };
    }

    if (s[1] == 'b') {
        return { bksp, 0, 0 };
    }

    if (s[1] == '*') {
        stringstream ss(s);
        char tmp;
        int n;
        ss >> tmp;
        ss >> tmp;
        ss >> n;
        return { mult, n, 0 };
    }

    if (s[1] == '/') {
        stringstream ss(s);
        char tmp;
        int n;
        ss >> tmp;
        ss >> tmp;
        ss >> n;
        return { divs, n, 0 };
    }

    if (s[2] == '-') {
        stringstream ss(s);
        char tmp;
        int n, m;
        ss >> tmp;
        ss >> n;
        ss >> tmp;
        ss >> tmp;
        ss >> m;
        return { change, n, m };
    }

    stringstream ss(s);
    char tmp;
    int n;
    ss >> tmp;
    ss >> n;
    return { append, n, 0 };
}

int apply_op(int num, const Button& button) {
    switch (button.op) {
        case append:
            return num * 10 + button.a;
        case mult:
            return num * button.a;
        case divs:
            return num / button.a;
        case change: {
            stringstream ss {};
            ss << num;
            string s;
            ss >> s;
            char from = '0' + button.a;
            char to = '0' + button.b;
            std::replace(s.begin(), s.end(), from, to);
            stringstream ss2 {};
            ss2 << s;
            int res;
            ss2 >> res;
            return res;
        }
        case octa: {
            stringstream ss {};
            ss << oct << num;
            int res;
            ss >> dec >> res;
            return res;
        }
        case bksp:
            return num / 10;
            break;
    }
}

vector<Button> buttons;

set<int> possible;

void force_apply(int i, int n) {
    possible.insert(n);
    if (i == 0) {
        return;
    }

    for (const auto& b: buttons) {
        force_apply(i - 1, apply_op(n, b));
    }
}

void p1() {
    force_apply(3, 0);
    int res = 0;
    for (const auto& e: possible) {
        res += e;
    }
    cout << res << endl;
}

void explore(int n) {
    for (const auto& b: buttons) {
        int nxt = apply_op(n, b);
        if (nxt >= 10000) {
            continue;
        }
        if (possible.find(nxt) != possible.end()) {
            continue;
        }
        possible.insert(nxt);
        explore(nxt);
    }
}

void p2() {
    possible.insert(0);
    explore(0);
    unsigned long long res = 0;
    for (const auto& e: possible) {
        res += static_cast<unsigned long long>(e);
    }
    cout << res << endl;
}

int main() {
    string s;
    while (cin >> s) {
        cout << s << " ";
        Button b = parse(s);
        print_button(b);
        cout << endl;
        buttons.push_back(b);
    }

    p2();
}
