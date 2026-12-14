#include <bits/stdc++.h>

using namespace std;
typedef unsigned long long llu;

#define N 4
#define HALF_N 2

struct Room {
    char label;
    vector<string> rec;
    vector<string> mun;
};

map<char, Room> rooms;

void print_room(const Room& r) {
    cout << r.label << ":" << endl;
    cout << "------------" << endl;
    for (const auto& rc: r.rec) {
        cout << rc << endl;
    }
    cout << "------------" << endl;
    for (const auto& rc: r.mun) {
        cout << rc << endl;
    }
    cout << "------------" << endl;
}

struct Dists {
    llu ns;
    llu we;
    llu wn;
    llu ws;
    llu ne;
    llu se;
};

map<char, Dists> dists;

llu dfs(const vector<string>& map, int i, int j, int pi, int pj, int ti, int tj, llu d) {
    if (i == ti && j == tj) {
        return d;
    }

    llu res = numeric_limits<llu>::max();

    if (i > 0 && i != pi + 1 && map[i-1][j] == '.') {
        res = min(res, dfs(map, i - 1, j, i, j, ti, tj, d + 1));
    }

    if (i < N && i != pi - 1 && map[i+1][j] == '.') {
        res = min(res, dfs(map, i + 1, j, i, j, ti, tj, d + 1));
    }

    if (j > 0 && j != pj + 1 && map[i][j-1] == '.') {
        res = min(res, dfs(map, i, j - 1, i, j, ti, tj, d + 1));
    }

    if (j < N && j != pj - 1 && map[i][j+1] == '.') {
        res = min(res, dfs(map, i, j + 1, i, j, ti, tj, d + 1));
    }

    return res;
}

vector<map<char, Dists>> rec_dists;

llu dfs_rec(const vector<string>& map, ::map<char, Dists>& dsts, int i, int j, int pi, int pj, int ti, int tj, llu d) {
    char cur = map[i][j];

    if (i == ti && j == tj) {
        if (tj == N) {
            // Into E
            if (pi + 1 == i && dsts[cur].ne != numeric_limits<llu>::max()) {
                return d + dsts[cur].ne;
            } else if (pi == i + 1 && dsts[cur].se != numeric_limits<llu>::max()) {
                return d + dsts[cur].se;
            } else if (pj + 1 == j && dsts[cur].we != numeric_limits<llu>::max()) {
                return d + dsts[cur].we;
            }
        } else if (tj == 0) {
            // Into W
            if (pi + 1 == i && dsts[cur].wn != numeric_limits<llu>::max()) {
                return d + dsts[cur].wn;
            } else if (pi == i + 1 && dsts[cur].ws != numeric_limits<llu>::max()) {
                return d + dsts[cur].ws;
            } else if (pj == j + 1 && dsts[cur].we != numeric_limits<llu>::max()) {
                return d + dsts[cur].we;
            }
        } else if (ti == 0) {
            // Into N
            if (pj + 1 == j && dsts[cur].wn != numeric_limits<llu>::max()) {
                return d + dsts[cur].wn;
            } else if (pj == j + 1 && dsts[cur].ne != numeric_limits<llu>::max()) {
                return d + dsts[cur].ne;
            } else if (pi == i + 1 && dsts[cur].ns != numeric_limits<llu>::max()) {
                return d + dsts[cur].ns;
            }
        } else if (ti == N) {
            // Into S
            if (pj + 1 == j && dsts[cur].ws != numeric_limits<llu>::max()) {
                return d + dsts[cur].ws;
            } else if (pj == j + 1 && dsts[cur].se != numeric_limits<llu>::max()) {
                return d + dsts[cur].se;
            } else if (pi == i - 1 && dsts[cur].ns != numeric_limits<llu>::max()) {
                return d + dsts[cur].ns;
            }
        }
        return numeric_limits<llu>::max();
    }

    llu res = numeric_limits<llu>::max();


    if (pi + 1 == i) {
        // From N
        if (j > 0 && dsts[cur].wn != numeric_limits<llu>::max()) {
            res = min(res, dfs_rec(map, dsts, i, j - 1, i, j, ti, tj, d + dsts[cur].wn + 1));
        }

        if (i < N && dsts[cur].ns != numeric_limits<llu>::max()) {
            res = min(res, dfs_rec(map, dsts, i + 1, j, i, j, ti, tj, d + dsts[cur].ns + 1));
        }

        if (j < N && dsts[cur].ne != numeric_limits<llu>::max()) {
            res = min(res, dfs_rec(map, dsts, i, j + 1, i, j, ti, tj, d + dsts[cur].ne + 1));
        }
    } else if (pi == i + 1) {
        // From S
        if (j > 0 && dsts[cur].ws != numeric_limits<llu>::max()) {
            res = min(res, dfs_rec(map, dsts, i, j - 1, i, j, ti, tj, d + dsts[cur].ws + 1));
        }

        if (i > 0 && dsts[cur].ns != numeric_limits<llu>::max()) {
            res = min(res, dfs_rec(map, dsts, i - 1, j, i, j, ti, tj, d + dsts[cur].ns + 1));
        }

        if (j < N && dsts[cur].se != numeric_limits<llu>::max()) {
            res = min(res, dfs_rec(map, dsts, i, j + 1, i, j, ti, tj, d + dsts[cur].se + 1));
        }
    } else if (pj + 1 == j) {
        // From W
        if (i > 0 && dsts[cur].wn != numeric_limits<llu>::max()) {
            res = min(res, dfs_rec(map, dsts, i - 1, j, i, j, ti, tj, d + dsts[cur].wn + 1));
        }

        if (j < N && dsts[cur].we != numeric_limits<llu>::max()) {
            res = min(res, dfs_rec(map, dsts, i, j + 1, i, j, ti, tj, d + dsts[cur].we + 1));
        }

        if (i < N && dsts[cur].ws != numeric_limits<llu>::max()) {
            res = min(res, dfs_rec(map, dsts, i + 1, j, i, j, ti, tj, d + dsts[cur].ws + 1));
        }
    } else if (pj == j + 1) {
        // From E
        if (i > 0 && dsts[cur].ne != numeric_limits<llu>::max()) {
            res = min(res, dfs_rec(map, dsts, i - 1, j, i, j, ti, tj, d + dsts[cur].ne + 1));
        }

        if (j > 0 && dsts[cur].we != numeric_limits<llu>::max()) {
            res = min(res, dfs_rec(map, dsts, i, j - 1, i, j, ti, tj, d + dsts[cur].we + 1));
        }

        if (i < N && dsts[cur].se != numeric_limits<llu>::max()) {
            res = min(res, dfs_rec(map, dsts, i + 1, j, i, j, ti, tj, d + dsts[cur].se + 1));
        }
    }

    return res;
}



void p1() {
    for (const auto& [l, r]: rooms) {
        Dists ds = {
            dfs(rooms[l].mun, 0, HALF_N, -100, -100, N, HALF_N, 0),
            dfs(rooms[l].mun, HALF_N, 0, -100, -100, HALF_N, N, 0),
            dfs(rooms[l].mun, HALF_N, 0, -100, -100, 0, HALF_N, 0),
            dfs(rooms[l].mun, HALF_N, 0, -100, -100, N, HALF_N, 0),
            dfs(rooms[l].mun, 0, HALF_N, -100, -100, HALF_N, N, 0),
            dfs(rooms[l].mun, N, HALF_N, -100, -100, HALF_N, N, 0)
        };
        dists[l] = ds;
        cout << "room_" << l << ": " << dists[l].ns << " " << dists[l].we << " " << dists[l].wn << " " << dists[l].ws << " " << dists[l].ne << " " << dists[l].se << endl;
    }
    cout << "------" << endl;

    for (int i = 0; i < 8; i++) {
        map<char, Dists> r_dists;
        auto& prev_d = i == 0 ? dists : rec_dists[i - 1];
        for (const auto& [l, r]: rooms) {
            Dists ds = {
                dfs_rec(rooms[l].rec, prev_d, 0, HALF_N, -1, HALF_N, N, HALF_N, 0),
                dfs_rec(rooms[l].rec, prev_d, HALF_N, 0, HALF_N, -1, HALF_N, N, 0),
                dfs_rec(rooms[l].rec, prev_d, HALF_N, 0, HALF_N, -1, 0, HALF_N, 0),
                dfs_rec(rooms[l].rec, prev_d, HALF_N, 0, HALF_N, -1, N, HALF_N, 0),
                dfs_rec(rooms[l].rec, prev_d, 0, HALF_N, -1, HALF_N, HALF_N, N, 0),
                dfs_rec(rooms[l].rec, prev_d, N, HALF_N, N+1, HALF_N, HALF_N, N, 0)
            };
            r_dists[l] = ds;
            cout << "room_" << l << ": " << r_dists[l].ns << " " << r_dists[l].we << " " << r_dists[l].wn << " " << r_dists[l].ws << " " << r_dists[l].ne << " " << r_dists[l].se << endl;
        }
        cout << "------" << endl;
        rec_dists.push_back(std::move(r_dists));
    }

    //cout << dists['T'].we << endl;
    cout << rec_dists[rec_dists.size() - 1]['T'].we - 0 << endl;
}

int main() {
    regex r_room("^Room \"(.)\":$");
    smatch match;
    string s;

    while (getline(cin, s)) {
        regex_match(s, match, r_room);
        string label_str = match[1];
        getline(cin, s);
        vector<string> rec;
        while(getline(cin, s), s != "") {
            rec.push_back(s);
        }
        vector<string> mun;
        while(getline(cin, s), s != "") {
            mun.push_back(s);
        }
        getline(cin, s);
        rooms[label_str[0]] = {
            label_str[0],
            rec,
            mun
        };
    }

    for (const auto& [k, v]: rooms) {
        print_room(v);
    }

    p1();

}
