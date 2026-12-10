#include <algorithm>
#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long llu;

string s;

char arr[200][200];
int n;
int non_block_count;

enum Connect {
    FORCE_YES,
    FORCE_NO,
    UNDEFINED,
};

struct ConState {
    Connect t;
    Connect b;
    Connect l;
    Connect r;
};

ConState get_con_state(int i, int j) {
    Connect l, r, t, b;

    if (arr[i-1][j] == '#') t = FORCE_NO;
    if (arr[i-1][j] == '.') t = UNDEFINED;
    if (arr[i-1][j] == '|') t = FORCE_YES;
    if (arr[i-1][j] == '-') t = FORCE_NO;
    if (arr[i-1][j] == 'F') t = FORCE_YES;
    if (arr[i-1][j] == '7') t = FORCE_YES;
    if (arr[i-1][j] == 'L') t = FORCE_NO;
    if (arr[i-1][j] == 'J') t = FORCE_NO;

    if (arr[i+1][j] == '#') b = FORCE_NO;
    if (arr[i+1][j] == '.') b = UNDEFINED;
    if (arr[i+1][j] == '|') b = FORCE_YES;
    if (arr[i+1][j] == '-') b = FORCE_NO;
    if (arr[i+1][j] == 'F') b = FORCE_NO;
    if (arr[i+1][j] == '7') b = FORCE_NO;
    if (arr[i+1][j] == 'L') b = FORCE_YES;
    if (arr[i+1][j] == 'J') b = FORCE_YES;

    if (arr[i][j-1] == '#') l = FORCE_NO;
    if (arr[i][j-1] == '.') l = UNDEFINED;
    if (arr[i][j-1] == '|') l = FORCE_NO;
    if (arr[i][j-1] == '-') l = FORCE_YES;
    if (arr[i][j-1] == 'F') l = FORCE_YES;
    if (arr[i][j-1] == '7') l = FORCE_NO;
    if (arr[i][j-1] == 'L') l = FORCE_YES;
    if (arr[i][j-1] == 'J') l = FORCE_NO;

    if (arr[i][j+1] == '#') r = FORCE_NO;
    if (arr[i][j+1] == '.') r = UNDEFINED;
    if (arr[i][j+1] == '|') r = FORCE_NO;
    if (arr[i][j+1] == '-') r = FORCE_YES;
    if (arr[i][j+1] == 'F') r = FORCE_NO;
    if (arr[i][j+1] == '7') r = FORCE_YES;
    if (arr[i][j+1] == 'L') r = FORCE_NO;
    if (arr[i][j+1] == 'J') r = FORCE_YES;

    return { t, b, l, r };
}

void only_char(const ConState& cs, char& new_c) {
    auto [t, b, l, r] = cs;
    if (t == FORCE_YES && b == FORCE_YES) new_c = '|';
    else if (r == FORCE_NO && l == FORCE_NO) new_c = '|';

    if (r == FORCE_YES && l == FORCE_YES) new_c = '-';
    else if (t == FORCE_NO && b == FORCE_NO) new_c = '-';

    if (b == FORCE_YES && r == FORCE_YES) new_c = 'F';
    else if (t == FORCE_NO && l == FORCE_NO) new_c = 'F';

    if (b == FORCE_YES && l == FORCE_YES) new_c = '7';
    else if (t == FORCE_NO && r == FORCE_NO) new_c = '7';

    if (t == FORCE_YES && r == FORCE_YES) new_c = 'L';
    else if (b == FORCE_NO && l == FORCE_NO) new_c = 'L';

    if (t == FORCE_YES && l == FORCE_YES) new_c = 'J';
    else if (b == FORCE_NO && r == FORCE_NO) new_c = 'J';
}

vector<char> possible_chars(const ConState& cs) {
    auto [t, b, l, r] = cs;
    vector<char> res {};

    if (t != FORCE_NO && b != FORCE_NO && l != FORCE_YES && r != FORCE_YES) res.push_back('|');
    if (t != FORCE_YES && b != FORCE_YES && l != FORCE_NO && r != FORCE_NO) res.push_back('-');
    if (t != FORCE_YES && b != FORCE_NO && l != FORCE_YES && r != FORCE_NO) res.push_back('F');
    if (t != FORCE_YES && b != FORCE_NO && l != FORCE_NO && r != FORCE_YES) res.push_back('7');
    if (t != FORCE_NO && b != FORCE_YES && l != FORCE_YES && r != FORCE_NO) res.push_back('L');
    if (t != FORCE_NO && b != FORCE_YES && l != FORCE_NO && r != FORCE_YES) res.push_back('J');

    return res;
}

vector<pair<int, int>> forced_pos;

void fill_forced() {
    forced_pos.clear();
    queue<pair<int, int>> to_fill {};
    for (int i = 1; i < n - 1; i++) {
        for (int j = 1; j < n - 1; j++) {
            if (arr[i][j] != '.') {
                continue;
            }
            int score = 0;
            score += arr[i][j-1] == '.' ? 0 : 1;
            score += arr[i][j+1] == '.' ? 0 : 1;
            score += arr[i-1][j] == '.' ? 0 : 1;
            score += arr[i+1][j] == '.' ? 0 : 1;
            if (score >= 2) {
                to_fill.emplace(i,j);
            }
        }
    }

    while (!to_fill.empty()) {
        auto [i, j] = to_fill.front();
        to_fill.pop();

        char new_c = '.';

        ConState cs = get_con_state(i, j);

        only_char(cs, new_c);

        if (new_c != '.') {
            if (arr[i+1][j] == '.') to_fill.emplace(i + 1, j);
            if (arr[i-1][j] == '.') to_fill.emplace(i - 1, j);
            if (arr[i][j+1] == '.') to_fill.emplace(i, j + 1);
            if (arr[i][j-1] == '.') to_fill.emplace(i, j - 1);
            forced_pos.emplace_back(i, j);
            arr[i][j] = new_c;
        }
    }
}

void undo_forced() {
    for (const auto& [i, j]: forced_pos) {
        arr[i][j] = '.';
    }
    forced_pos.clear();
}

llu get_cost() {
    map<char, int> cost {};
    cost['|'] = 2;
    cost['-'] = 3;
    cost['F'] = 5;
    cost['7'] = 7;
    cost['L'] = 11;
    cost['J'] = 13;
    cost['#'] = 0;
    cost['.'] = 0;

    llu res = 0;
    for (int i = 1; i < n - 1; i++) {
        for (int j = 1; j < n - 1; j++) {
            llu value = static_cast<llu>(cost[arr[i][j]]);
            llu factor = 1 + (i - 1) + 1000 * (j - 1);
            res += value * factor;
        }
    }
    return res;
}

void print_board() {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << arr[i][j];
        }
        cout << endl;
    }
    cout << endl;
}

void p1() {
    fill_forced();

    llu res = get_cost();

    cout << res << endl;
}


bool vis[200][200];

bool dfs(int i, int j, int pi, int pj) {
    if (i == 1 && j == 1 && vis[i][j]) {
        for (int y = 1; y < n - 1; y++) {
            for (int x = 1; x < n - 1; x++) {
                if (arr[y][x] == '#') continue;
                if (!vis[y][x]) return false;
            }
        }
        return true;
    }
    if (vis[i][j]) return false;
    if (arr[i][j] == 'F') {
        vis[i][j] = true;
        bool res = false;
        if (i + 1 == pi) {
            res = dfs(i, j + 1, i, j);
        } else {
            res = dfs(i + 1, j, i, j);
        }
        if (!res) vis[i][j] = false;
        return res;
    } else if (arr[i][j] == '7') {
        vis[i][j] = true;
        bool res = false;
        if (i + 1 == pi) {
            res = dfs(i, j - 1, i, j);
        } else {
            res = dfs(i + 1, j, i, j);
        }
        if (!res) vis[i][j] = false;
        return res;
    } else if (arr[i][j] == 'L') {
        vis[i][j] = true;
        bool res = false;
        if (i - 1 == pi) {
            res = dfs(i, j + 1, i, j);
        } else {
            res = dfs(i - 1, j, i, j);
        }
        if (!res) vis[i][j] = false;
        return res;
    } else if (arr[i][j] == 'J') {
        vis[i][j] = true;
        bool res = false;
        if (i - 1 == pi) {
            res = dfs(i, j - 1, i, j);
        } else {
            res = dfs(i - 1, j, i, j);
        }
        if (!res) vis[i][j] = false;
        return res;
    } else if (arr[i][j] == '|') {
        vis[i][j] = true;
        bool res = false;
        if (i - 1 == pi) {
            res = dfs(i + 1, j, i, j);
        } else {
            res = dfs(i - 1, j, i, j);
        }
        if (!res) vis[i][j] = false;
        return res;
    } else if (arr[i][j] == '-') {
        vis[i][j] = true;
        bool res = false;
        if (j - 1 == pj) {
            res = dfs(i, j + 1, i, j);
        } else {
            res = dfs(i, j - 1, i, j);
        }
        if (!res) vis[i][j] = false;
        return res;
    } else {
        int ci, cj;
        char cc;
        vis[i][j] = true;


        ci = i - 1;
        cj = j;
        cc = arr[ci][cj];
        if ((pi != ci || pj != cj) && cc != '#' && cc != '-' && cc != 'L' && cc != 'J') {
            if (i + 1 == pi) {
                arr[i][j] = '|';
            } else if (j - 1 == pj) {
                arr[i][j] = 'J';
            } else {
                arr[i][j] = 'L';
            }

            if (dfs(ci, cj, i, j)) {
                return true;
            }
        }

        ci = i + 1;
        cj = j;
        cc = arr[ci][cj];
        if ((pi != ci || pj != cj) && cc != '#' && cc != '-' && cc != '7' && cc != 'F') {
            if (i - 1 == pi) {
                arr[i][j] = '|';
            } else if (j - 1 == pj) {
                arr[i][j] = '7';
            } else {
                arr[i][j] = 'F';
            }

            if (dfs(ci, cj, i, j)) {
                return true;
            }
        }

        ci = i;
        cj = j - 1;
        cc = arr[ci][cj];
        if ((pi != ci || pj != cj) && cc != '#' && cc != '|' && cc != '7' && cc != 'J') {
            if (i - 1 == pi) {
                arr[i][j] = 'J';
            } else if (j + 1 == pj) {
                arr[i][j] = '-';
            } else {
                arr[i][j] = '7';
            }

            if (dfs(ci, cj, i, j)) {
                return true;
            }
        }

        ci = i;
        cj = j + 1;
        cc = arr[ci][cj];
        if ((pi != ci || pj != cj) && cc != '#' && cc != '|' && cc != 'F' && cc != 'L') {
            if (i - 1 == pi) {
                arr[i][j] = 'L';
            } else if (j - 1 == pj) {
                arr[i][j] = '-';
            } else {
                arr[i][j] = 'F';
            }

            if (dfs(ci, cj, i, j)) {
                return true;
            }
        }

        arr[i][j] = '.';
        vis[i][j] = false;
        return false;
    }
}

bool is_small_circuit(int i, int j, int pi, int pj, int si, int sj, int depth) {
    if (i == si && j == sj && depth > 0) {
        return depth != non_block_count;
    }
    if (arr[i][j] == '.') return false;
    if (arr[i][j] == '|') {
        if (i - 1 == pi) {
            if (arr[i+1][j] == '-' || arr[i+1][j] == '7' || arr[i+1][j] == 'F' || arr[i+1][j] == '#') return false;
            return is_small_circuit(i + 1, j, i, j, si, sj, depth + 1);
        } else {
            if (arr[i-1][j] == '-' || arr[i-1][j] == 'J' || arr[i-1][j] == 'L' || arr[i-1][j] == '#') return false;
            return is_small_circuit(i - 1, j, i, j, si, sj, depth + 1);
        }
    } else if (arr[i][j] == '-') {
        if (j - 1 == pj) {
            if (arr[i][j+1] == '|' || arr[i][j+1] == 'L' || arr[i][j+1] == 'F' || arr[i][j+1] == '#') return false;
            return is_small_circuit(i, j + 1, i, j, si, sj, depth + 1);
        } else {
            if (arr[i][j-1] == '|' || arr[i][j-1] == 'J' || arr[i][j-1] == '7' || arr[i][j-1] == '#') return false;
            return is_small_circuit(i, j - 1, i, j, si, sj, depth + 1);
        }
    } else if (arr[i][j] == 'F') {
        if (i + 1 == pi) {
            if (arr[i][j+1] == '|' || arr[i][j+1] == 'L' || arr[i][j+1] == 'F' || arr[i][j+1] == '#') return false;
            return is_small_circuit(i, j + 1, i, j, si, sj, depth + 1);
        } else {
            if (arr[i+1][j] == '-' || arr[i+1][j] == '7' || arr[i+1][j] == 'F' || arr[i+1][j] == '#') return false;
            return is_small_circuit(i + 1, j, i, j, si, sj, depth + 1);
        }
    } else if (arr[i][j] == '7') {
        if (i + 1 == pi) {
            if (arr[i][j-1] == '|' || arr[i][j-1] == 'J' || arr[i][j-1] == '7' || arr[i][j-1] == '#') return false;
            return is_small_circuit(i, j - 1, i, j, si, sj, depth + 1);
        } else {
            if (arr[i+1][j] == '-' || arr[i+1][j] == '7' || arr[i+1][j] == 'F' || arr[i+1][j] == '#') return false;
            return is_small_circuit(i + 1, j, i, j, si, sj, depth + 1);
        }
    } else if (arr[i][j] == 'L') {
        if (i - 1 == pi) {
            if (arr[i][j+1] == '|' || arr[i][j+1] == 'L' || arr[i][j+1] == 'F' || arr[i][j+1] == '#') return false;
            return is_small_circuit(i, j + 1, i, j, si, sj, depth + 1);
        } else {
            if (arr[i-1][j] == '-' || arr[i-1][j] == 'J' || arr[i-1][j] == 'L' || arr[i-1][j] == '#') return false;
            return is_small_circuit(i - 1, j, i, j, si, sj, depth + 1);
        }
    } else if (arr[i][j] == 'J') {
        if (i - 1 == pi) {
            if (arr[i][j-1] == '|' || arr[i][j-1] == 'J' || arr[i][j-1] == '7' || arr[i][j-1] == '#') return false;
            return is_small_circuit(i, j - 1, i, j, si, sj, depth + 1);
        } else {
            if (arr[i-1][j] == '-' || arr[i-1][j] == 'J' || arr[i-1][j] == 'L' || arr[i-1][j] == '#') return false;
            return is_small_circuit(i - 1, j, i, j, si, sj, depth + 1);
        }
    }
    return false;
}

bool fill_2_cycles() {
    bool did_something = false;
    for (int i = 1; i < n - 1; i++) {
        for (int j = 1; j < n - 1; j++) {
            if (arr[i][j] != '.') continue;
            ConState cs = get_con_state(i, j);
            vector<char> res = possible_chars(cs);
            if (res.size() > 2) continue;
            if (res.size() == 1) {
                arr[i][j] = res[0];
                continue;
            }

            arr[i][j] = res[0];
            fill_forced();
            if (is_small_circuit(i, j, -1000, -1000, i, j, 0)) {
                arr[i][j] = res[1];
                did_something = true;
                undo_forced();
                fill_forced();
                continue;
            }
            undo_forced();


            arr[i][j] = res[1];
            fill_forced();
            if (is_small_circuit(i, j, -1000, -1000, i, j, 0)) {
                arr[i][j] = res[0];
                did_something = true;
                undo_forced();
                fill_forced();
                continue;
            }
            undo_forced();

            arr[i][j] = '.';
        }
    }
    return did_something;
}

void p2() {
    fill_forced();

    while(fill_2_cycles());

    dfs(1, 1, 2, 1);

    llu res = get_cost();

    cout << res << endl;
}

int main() {
    for (int i = 1; cin >> s; i++) {
        arr[i][0] = '#';
        n = s.length();
        for (int j = 1; j <= n; j++) {
            arr[i][j] = s[j - 1];
            if(arr[i][j] != '#') {
                non_block_count++;
            }
        }
        arr[i][n + 1] = '#';
    }
    for (int j = 0; j <= n + 1; j++) {
        arr[0][j] = '#';
        arr[n + 1][j] = '#';
    }
    n += 2;

    p2();
}
