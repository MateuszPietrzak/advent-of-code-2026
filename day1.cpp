#include <bits/stdc++.h>

using namespace std;

std::map<int, int> amounts;

void p1() {
    vector<pair<int, int>> v;
    for (const auto& [key, value]: amounts) {
        v.push_back({value, key});
    }

    sort(v.begin(), v.end(), greater<pair<int, int>>());

    cout << v[0].second * v[1].second * v[2].second << endl;
}

void p2() {
    vector<pair<int, int>> v;
    for (const auto& [key, value]: amounts) {
        v.push_back({value, key});
    }

    sort(v.begin(), v.end(), less<pair<int, int>>());

    cout << v[0].second * v[1].second * v[2].second << endl;
}

int main() {
    int n;
    while (cin >> n) {
        amounts[n] ++;
    }

    p2();
}
