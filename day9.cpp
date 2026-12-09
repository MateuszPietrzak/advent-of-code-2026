#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long llu;

string s;

char arr[200][200];
int n;

void p1() {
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

    enum Connect {
        FORCE_YES,
        FORCE_NO,
        UNDEFINED,
    };

    while (!to_fill.empty()) {
        auto [i, j] = to_fill.front();
        to_fill.pop();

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

        char new_c = '.';

        if (t == FORCE_YES && b == FORCE_YES) new_c = '|';
        if (r == FORCE_NO && l == FORCE_NO) new_c = '|';

        if (r == FORCE_YES && l == FORCE_YES) new_c = '-';
        if (t == FORCE_NO && b == FORCE_NO) new_c = '-';

        if (b == FORCE_YES && r == FORCE_YES) new_c = 'F';
        if (t == FORCE_NO && l == FORCE_NO) new_c = 'F';

        if (b == FORCE_YES && l == FORCE_YES) new_c = '7';
        if (t == FORCE_NO && r == FORCE_NO) new_c = '7';

        if (t == FORCE_YES && r == FORCE_YES) new_c = 'L';
        if (b == FORCE_NO && l == FORCE_NO) new_c = 'L';

        if (t == FORCE_YES && l == FORCE_YES) new_c = 'J';
        if (b == FORCE_NO && r == FORCE_NO) new_c = 'J';

        if (new_c != '.') {
            if (arr[i+1][j] == '.') to_fill.emplace(i + 1, j);
            if (arr[i-1][j] == '.') to_fill.emplace(i - 1, j);
            if (arr[i][j+1] == '.') to_fill.emplace(i, j + 1);
            if (arr[i][j-1] == '.') to_fill.emplace(i, j - 1);
            arr[i][j] = new_c;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << arr[i][j];
        }
        cout << endl;
    }
    cout << endl;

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
    cout << res << endl;
}

int main() {
    for (int i = 1; cin >> s; i++) {
        arr[i][0] = '#';
        n = s.length();
        for (int j = 1; j <= n; j++) {
            arr[i][j] = s[j - 1];
        }
        arr[i][n + 1] = '#';
    }
    for (int j = 0; j <= n + 1; j++) {
        arr[0][j] = '#';
        arr[n + 1][j] = '#';
    }
    n += 2;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << arr[i][j];
        }
        cout << endl;
    }
    cout << endl;

    p1();
}
