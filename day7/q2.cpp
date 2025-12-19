#include <bits/stdc++.h>
using namespace std;

int R, C;
vector<string> grid;
vector<vector<long long>> memo;

// Returns number of timelines starting with particle at (r, c)
long long dfs(int r, int c) {
    // If particle leaves the manifold, that's one completed timeline
    if (r >= R || c < 0 || c >= C) {
        return 1LL;
    }

    long long &res = memo[r][c];
    if (res != -1) return res;

    char cell = grid[r][c];

    if (cell == '.' || cell == 'S') {
        // Just move down
        res = dfs(r + 1, c);
    } else if (cell == '^') {
        // Split left and right
        long long left  = dfs(r, c - 1);
        long long right = dfs(r, c + 1);
        res = left + right;
    } else {
        // No other chars expected; treat as dead end = 1 timeline?
        // But per puzzle, there shouldn't be any other chars.
        res = dfs(r + 1, c);
    }

    return res;
}

int main(int argc, char const *argv[]) {

    ifstream fin(argv[1]);
    string line;
    while (getline(fin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) grid.push_back(line);
    }

    if (grid.empty()) return 0;

    R = grid.size();
    C = grid[0].size();

    int sr = -1, sc = -1;
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            if (grid[r][c] == 'S') {
                sr = r;
                sc = c;
                break;
            }
        }
        if (sr != -1) break;
    }

    memo.assign(R, vector<long long>(C, -1));

    long long ans = dfs(sr, sc);
    cout << ans << "\n";

    return 0;
}
