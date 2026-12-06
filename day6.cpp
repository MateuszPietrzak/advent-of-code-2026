#include <bits/stdc++.h>

using namespace std;

set<int> nodes;
vector<int> graph[100000];

void calcdist(map<int, int>& dist, int start) {
    queue<int> bfs;
    bfs.push(start);
    dist[start] = 0;

    while (!bfs.empty()) {
        int r = bfs.front();
        bfs.pop();

        for (const auto& ne: graph[r]) {
            if(dist.find(ne) == dist.end()) {
                dist[ne] = dist[r] + 1;
                bfs.push(ne);
            }
        }
    }
}

void p1() {
    vector<int> corners;
    for (const auto& n: nodes) {
        if (graph[n].size() == 2) {
            corners.push_back(n);
        }
    }

    map<int, int> dist1;
    map<int, int> dist2;
    map<int, int> dist3;

    calcdist(dist1, corners[0]);
    calcdist(dist2, corners[1]);
    calcdist(dist3, corners[2]);

    for (const auto& n: nodes) {
        if (dist1[n] == dist2[n] && dist2[n] == dist3[n]) {
            cout << n << endl;
            break;
        }
    }
}

int arr[50][50];

void number_grid(int start, int node01, int node10) {
    arr[0][0] = start;
    arr[0][1] = node01;
    arr[1][0] = node10;
    int n = static_cast<int>(sqrt(nodes.size()));
    for (int i = 2; i <= 2 * n; i++) {
        for (int j = 0; j <= i; j++) {
            int x = i - j;
            int y = j;
            if (x >= n || x < 0 || y >= n || y < 0) {
                continue;
            }

            if (y == 0) {
                for (const auto& e: graph[arr[x-1][y]]) {
                    if (e != arr[x-2][y] && graph[e].size() < 4) {
                        arr[x][y] = e;
                        break;
                    }
                }
            } else if (x == 0) {
                for (const auto& e: graph[arr[x][y-1]]) {
                    if (e != arr[x][y-2] && graph[e].size() < 4) {
                        arr[x][y] = e;
                        break;
                    }
                }
            } else {
                set<int> intersection {};
                set_intersection(graph[arr[x-1][y]].begin(), graph[arr[x-1][y]].end(), graph[arr[x][y-1]].begin(), graph[arr[x][y-1]].end(), inserter(intersection, intersection.end()));
                for (const auto& w: intersection) {
                    if (arr[x-1][y-1] != w) {
                        arr[x][y] = w;
                        break;
                    }
                }
            }
        }
    }

    pair<int, int> coords1;
    pair<int, int> coords2;
    pair<int, int> coords3;
    pair<int, int> coords4;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (arr[i][j] == 1) {
                coords1 = { i, j };
            } else if (arr[i][j] == 2) {
                coords2 = { i, j };
            } else if (arr[i][j] == 3) {
                coords3 = { i, j };
            } else if (arr[i][j] == 2026) {
                coords4 = { i, j };
            }
        }
    }

    int dx = 47 - coords1.first;
    int dy = 30 - coords1.second;

    coords1.first += dx;
    coords2.first += dx;
    coords3.first += dx;
    coords4.first += dx;

    coords1.second += dy;
    coords2.second += dy;
    coords3.second += dy;
    coords4.second += dy;

    cout << "1: (" << coords1.first << ", " << coords1.second << ")" << endl;
    cout << "2: (" << coords2.first << ", " << coords2.second << ")" << endl;
    cout << "3: (" << coords3.first << ", " << coords3.second << ")" << endl;
    cout << "2026: (" << coords4.first << ", " << coords4.second << ")" << endl;

    cout << "============" << endl;;
}

void p2() {
    for (const auto& n: nodes) {
        if (graph[n].size() == 2) {
            number_grid(n, graph[n][0], graph[n][1]);
            number_grid(n, graph[n][1], graph[n][0]);
        }
    }
}

int main() {
    string s;
    while (cin >> s) {
        stringstream ss {};
        ss << s;
        int l;
        int r;
        char tmp;
        ss >> l >> tmp;
        ss >> r;
        graph[l].push_back(r);
        graph[r].push_back(l);
        nodes.insert(l);
        nodes.insert(r);
        while (ss >> tmp) {
            ss >> r;
            graph[l].push_back(r);
            graph[r].push_back(l);
            nodes.insert(r);
        }
    }

    for (const auto& n: nodes) {
        cout << n << ": [ ";
        sort(graph[n].begin(), graph[n].end());
        for (const auto& r: graph[n]) {
            cout << r << " ";
        }
        cout << "]" << endl;
    }
    cout << "=====================" << endl;

    p2();
}
