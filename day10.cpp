#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long llu;

int boards;
vector<array<array<char, 100>, 100>> bs;
vector<vector<pair<int, int>>> robots;
vector<vector<pair<int, int>>> shelters;
vector<pair<int, int>> sizes;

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

int dfs(int b, int i, int j, int pi, int pj) {
    if (bs[b][i][j] == 'S') return 1;
    int res = 0;
    if (i + 1 != pi && bs[b][i + 1][j] != '#') {
        res += dfs(b, i + 1, j, i, j);
    }
    if (i - 1 != pi && bs[b][i - 1][j] != '#') {
        res += dfs(b, i - 1, j, i, j);
    }
    if (j + 1 != pj && bs[b][i][j + 1] != '#') {
        res += dfs(b, i, j + 1, i, j);
    }
    if (j - 1 != pj && bs[b][i][j - 1] != '#') {
        res += dfs(b, i, j - 1, i, j);
    }
    return res;
}

enum Direction {
    DOWN,
    UP,
    LEFT,
    RIGHT,
};

pair<int, int> move(int b, int i, int j, Direction d) {
    if (d == DOWN) {
        if (bs[b][i + 1][j] == '#') return {i, j};
        return {i + 1, j};
    } else if (d == UP) {
        if (bs[b][i - 1][j] == '#') return {i, j};
        return {i - 1, j};
    } else if (d == LEFT) {
        if (bs[b][i][j - 1] == '#') return {i, j};
        return {i, j - 1};
    } else if (d == RIGHT) {
        if (bs[b][i][j + 1] == '#') return {i, j};
        return {i, j + 1};
    }
    return {};
}

int heur(const array<array<int, 100>, 100>& dist, const vector<pair<int, int>> vec) {
    int cost = 0;
    for (const auto& [i, j]: vec) {
        cost = max(cost, dist[i][j]);
    }
    return cost;
}

void p2() {
    llu res = 1;
    for (int b = 0; b < boards; b++) {
        array<array<int, 100>, 100> dist;
        for (int x = 0; x < 100;x ++) {
            for (int y = 0; y < 100; y++) {
                dist[x][y] = 0;
            }
        }
        for (const auto& [i, j] : shelters[b]) {
            dist[i][j] = 1;
            queue<pair<int, int>> bfs;
            bfs.emplace(i, j);
            while (!bfs.empty()) {
                auto [ci, cj] = bfs.front();
                bfs.pop();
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
        }
        for (int i = 0; i < sizes[b].second; i++) {
            for (int j = 0; j < sizes[b].first; j++) {
                if (dist[i][j] > 0) {
                    dist[i][j]--;
                }
            }
        }

        priority_queue<pair<int, vector<pair<int, int>>>, vector<pair<int, vector<pair<int, int>>>>, greater<pair<int, vector<pair<int, int>>>>> pq;
        map<vector<pair<int, int>>, vector<pair<int, int>>> came_from;
        map<vector<pair<int, int>>, int> g_score;
        map<vector<pair<int, int>>, int> f_score;

        int cost = heur(dist, robots[b]);
        g_score[robots[b]] = 0;
        f_score[robots[b]] = cost;
        pq.emplace(cost, robots[b]);

        while (!pq.empty()) {
            auto [cost, vec] = pq.top();
            pq.pop();

            if (vec == shelters[b]) {
                break;
            }

            int tentative = g_score[vec] + 1;
            vector<pair<int, int>> n_vec;
            int n_cost;

            for (const auto& [i, j]: vec) {
                n_vec.push_back(move(b, i, j, RIGHT));
            }
            n_cost = heur(dist, n_vec);

            if (g_score.find(n_vec) == g_score.end() || g_score[n_vec] > tentative) {
                came_from[n_vec] = vec;
                g_score[n_vec] = tentative;
                f_score[n_vec] = tentative + n_cost;
                pq.emplace(f_score[n_vec], n_vec);
            }

            n_vec.clear();
            for (const auto& [i, j]: vec) {
                n_vec.push_back(move(b, i, j, LEFT));
            }
            n_cost = heur(dist, n_vec);

            if (g_score.find(n_vec) == g_score.end() || g_score[n_vec] > tentative) {
                came_from[n_vec] = vec;
                g_score[n_vec] = tentative;
                f_score[n_vec] = tentative + n_cost;
                pq.emplace(f_score[n_vec], n_vec);
            }

            n_vec.clear();
            for (const auto& [i, j]: vec) {
                n_vec.push_back(move(b, i, j, UP));
            }
            n_cost = heur(dist, n_vec);

            if (g_score.find(n_vec) == g_score.end() || g_score[n_vec] > tentative) {
                came_from[n_vec] = vec;
                g_score[n_vec] = tentative;
                f_score[n_vec] = tentative + n_cost;
                pq.emplace(f_score[n_vec], n_vec);
            }

            n_vec.clear();
            for (const auto& [i, j]: vec) {
                n_vec.push_back(move(b, i, j, DOWN));
            }
            n_cost = heur(dist, n_vec);

            if (g_score.find(n_vec) == g_score.end() || g_score[n_vec] > tentative) {
                came_from[n_vec] = vec;
                g_score[n_vec] = tentative;
                f_score[n_vec] = tentative + n_cost;
                pq.emplace(f_score[n_vec], n_vec);
            }
        }
        res *= static_cast<llu>(g_score[shelters[b]]);
    }
    cout << res << endl;
}

int main() {
    string s;
    boards = 1;
    bs.push_back({});
    robots.push_back({});
    shelters.push_back({});
    sizes.push_back({0, 0});
    int i = 0;
    while (getline(cin, s)) {
        if (s == "") {
            i = 0;
            bs.push_back({});
            robots.push_back({});
            shelters.push_back({});
            sizes.push_back({0, 0});
            boards++;
            continue;
        }
        for (int j = 0; j < s.length(); j++) {
            bs[boards-1][i][j] = s[j];
            if (s[j] == '@') {
                robots[boards - 1].emplace_back(i, j);
            }
            if (s[j] == 'S') {
                shelters[boards - 1].emplace_back(i, j);
            }
        }
        i++;
        sizes[boards - 1].first = s.length();
        sizes[boards - 1].second = i;
    }

    p2();
}
