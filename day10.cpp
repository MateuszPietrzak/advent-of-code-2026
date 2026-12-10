#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long llu;

int boards;
vector<array<array<char, 100>, 100>> bs;
vector<vector<pair<int, int>>> robots;

void p1() {
    llu res = 1;
    for (int b = 0; b < boards; b++) {
        int bres = 0;
        for (const auto& [i, j] : robots[b]) {
            int rs = numeric_limits<int>::max();
            array<array<int, 100>, 100> dist;
            for (int x = 0; x < 100;x ++) {
                for (int y = 0; y < 100; y++) {
                    dist[x][y] = 0;
                }
            }
            dist[i][j] = 1;
            queue<pair<int, int>> bfs;
            bfs.emplace(i, j);
            while (!bfs.empty()) {
                auto [ci, cj] = bfs.front();
                bfs.pop();
                if (bs[b][ci][cj] == 'S') {
                    rs = min(rs, dist[ci][cj] - 1);
                }
                if (bs[b][ci][cj + 1] != '#' && dist[ci][cj + 1] == 0) {
                    dist[ci][cj + 1] = dist[ci][cj] + 1;
                    bfs.emplace(ci, cj + 1);
                }
                if (bs[b][ci][cj - 1] != '#' && dist[ci][cj - 1] == 0) {
                    dist[ci][cj - 1] = dist[ci][cj] + 1;
                    bfs.emplace(ci, cj - 1);
                }
                if (bs[b][ci + 1][cj] != '#' && dist[ci + 1][cj] == 0) {
                    dist[ci + 1][cj] = dist[ci][cj] + 1;
                    bfs.emplace(ci + 1, cj);
                }
                if (bs[b][ci - 1][cj] != '#' && dist[ci - 1][cj] == 0) {
                    dist[ci - 1][cj] = dist[ci][cj] + 1;
                    bfs.emplace(ci - 1, cj);
                }
            }
            bres += rs;
        }
        res *= static_cast<llu>(bres);
    }
    cout << res << endl;
}

int main() {
    string s;
    boards = 1;
    bs.push_back({});
    robots.push_back({});
    int i = 0;
    while (getline(cin, s)) {
        if (s == "") {
            i = 0;
            bs.push_back({});
            robots.push_back({});
            boards++;
            continue;
        }
        for (int j = 0; j < s.length(); j++) {
            bs[boards-1][i][j] = s[j];
            if (s[j] == '@') {
                robots[boards - 1].emplace_back(i, j);
            }
        }
        i++;
    }

    p1();
}
