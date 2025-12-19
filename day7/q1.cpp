#include <bits/stdc++.h>
using namespace std;

int main(int argc, char const *argv[]) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> grid;
    string line;
    ifstream fin(argv[1]);
    // Read the grid from stdin
    while (getline(fin, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back(); // handle CRLF if present
        if (!line.empty())
            grid.push_back(line);
    }

    if (grid.empty()) return 0;

    int R = grid.size();
    int C = grid[0].size();

    // Find S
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

    if (sr == -1) {
        cerr << "No S found\n";
        return 0;
    }

    // visited[r][c] = have we already processed a beam entering this cell?
    vector<vector<bool>> visited(R, vector<bool>(C, false));

    queue<pair<int,int>> q;
    q.push({sr, sc});

    long long splits = 0;

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        // Out of bounds? beam is gone
        if (r < 0 || r >= R || c < 0 || c >= C)
            continue;

        // Already processed this cell for any beam
        if (visited[r][c])
            continue;

        visited[r][c] = true;
        char cell = grid[r][c];

        if (cell == '.' || cell == 'S') {
            // Beam just moves down
            q.push({r + 1, c});
        } else if (cell == '^') {
            // Splitter: count once, then spawn left/right
            ++splits;
            q.push({r, c - 1});
            q.push({r, c + 1});
        }
        // No other characters in puzzle
    }

    cout << splits << "\n";
    return 0;
}
