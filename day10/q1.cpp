#include <bits/stdc++.h>
using namespace std;

/*
 We solve each machine as a system of XOR equations:

   A * x = target   (mod 2)

 where:
   - A[i][j] = 1 if button j toggles light i
   - target[i] = 1 if the desired light is '#'
   - x[j] = 1 if we press button j, 0 otherwise

 Each button can be pressed at most once because pressing twice cancels.

 We use Gaussian Elimination over GF(2) to find all solutions,
 then try all combinations of free variables to get the minimum number of presses.
*/

// Trim whitespace
string trim(const string &s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

int main(int argc, char const *argv[]) {
    
    ifstream fin(argv[1]);

    string line;
    long long total_min = 0;

    while (true) {
        if (!getline(fin, line)) break;
        line = trim(line);
        if (line.empty()) continue;

        /* ----------------------------------------
           1. Parse target diagram [.##.]
           ---------------------------------------- */
        size_t L = line.find('[');
        size_t R = line.find(']');
        string diag = line.substr(L + 1, R - L - 1);
        int m = diag.size();   // number of lights

        vector<int> target(m, 0);
        for (int i = 0; i < m; i++)
            target[i] = (diag[i] == '#');

        /* ----------------------------------------
           2. Parse button specs: (0,2,3)
           ---------------------------------------- */
        vector<vector<int>> buttons;
        size_t pos = R + 1;

        while (true) {
            size_t p = line.find('(', pos);
            if (p == string::npos) break;
            size_t q = line.find(')', p + 1);
            if (q == string::npos) break;

            string inside = trim(line.substr(p + 1, q - p - 1));
            vector<int> toggles;

            if (!inside.empty()) {
                stringstream ss(inside);
                string x;
                while (getline(ss, x, ',')) {
                    x = trim(x);
                    if (!x.empty()) toggles.push_back(stoi(x));
                }
            }

            buttons.push_back(toggles);
            pos = q + 1;
        }

        int n = buttons.size();   // number of buttons

        /* ----------------------------------------
           3. Build matrix A (m x n)
           ---------------------------------------- */
        vector<vector<int>> A(m, vector<int>(n, 0));
        for (int j = 0; j < n; j++) {
            for (int idx : buttons[j]) {
                A[idx][j] ^= 1;    // toggle light idx when pressing button j
            }
        }

        /* ----------------------------------------
           4. Gaussian Elimination (XOR version)
           ---------------------------------------- */
        vector<int> pivotCol(m, -1);
        int row = 0;

        for (int col = 0; col < n && row < m; col++) {

            // find row with 1 in this column
            int sel = -1;
            for (int r = row; r < m; r++) {
                if (A[r][col]) { sel = r; break; }
            }
            if (sel == -1) continue; // no pivot in this column

            // bring it to 'row'
            swap(A[sel], A[row]);
            swap(target[sel], target[row]);

            pivotCol[row] = col;

            // eliminate all other rows' 1s in this column
            for (int r = 0; r < m; r++) {
                if (r != row && A[r][col]) {
                    for (int c = col; c < n; c++)
                        A[r][c] ^= A[row][c];
                    target[r] ^= target[row];
                }
            }

            row++;
        }

        int rank = row;

        // Check for contradiction: 0 = 1
        for (int r = rank; r < m; r++) {
            bool allZero = true;
            for (int c = 0; c < n; c++)
                if (A[r][c]) allZero = false;
            if (allZero && target[r]) {
                // No solution (should not happen in puzzle)
                cerr << "No solution for line: " << line << "\n";
                return 0;
            }
        }

        /* ----------------------------------------
           5. Identify pivot columns & free columns
           ---------------------------------------- */
        vector<int> pivotOf(n, -1);
        for (int r = 0; r < rank; r++) {
            pivotOf[pivotCol[r]] = r;
        }

        vector<int> freeCols;
        for (int c = 0; c < n; c++)
            if (pivotOf[c] == -1)
                freeCols.push_back(c);

        int f = freeCols.size();

        /* ----------------------------------------
           6. Try all combinations of free variables
           ---------------------------------------- */
        long long best = LLONG_MAX;

        long long limit = (f <= 26) ? (1LL << f) : (1LL << 26);

        for (long long mask = 0; mask < limit; mask++) {

            vector<int> x(n, 0);

            // assign free variables
            for (int i = 0; i < f; i++) {
                int col = freeCols[i];
                x[col] = (mask >> i) & 1;
            }

            // compute pivot variables
            for (int r = 0; r < rank; r++) {
                int col = pivotCol[r];
                int val = target[r];

                for (int fc = 0; fc < f; fc++) {
                    int c = freeCols[fc];
                    if (A[r][c] && x[c]) val ^= 1;
                }
                x[col] = val;
            }

            // weight = number of pressed buttons
            int weight = 0;
            for (int j = 0; j < n; j++)
                if (x[j]) weight++;

            best = min(best, (long long)weight);
        }

        total_min += best;
    }

    /* ----------------------------------------
       Print total minimum presses for all machines
       ---------------------------------------- */
    cout << total_min << "\n";
    return 0;
}
