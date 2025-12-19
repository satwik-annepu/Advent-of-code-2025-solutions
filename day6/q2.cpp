#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char const *argv[]) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> lines;
    string row;
    ifstream fin(argv[1]);
    while (getline(fin, row))
        lines.push_back(row);

    // Remove trailing empty lines
    while (!lines.empty() && lines.back().find_first_not_of(" \t") == string::npos)
        lines.pop_back();

    if (lines.empty()) return 0;

    int H = lines.size();
    int W = 0;
    for (auto &l : lines) W = max(W, (int)l.size());
    for (auto &l : lines) l.resize(W, ' ');

    string opRow = lines.back();        // last line: operations
    vector<string> numLines(lines.begin(), lines.end() - 1);  // all above the operator row

    vector<pair<vector<ll>, char>> problems;

    int blockEnd = W - 1;

    while (blockEnd >= 0) {

        // Skip columns that are entirely spaces (vertical separator)
        while (blockEnd >= 0) {
            bool allSpace = true;

            if (opRow[blockEnd] != ' ')
                break;

            for (const string &nr : numLines)
                if (nr[blockEnd] != ' ')
                    allSpace = false;

            if (!allSpace) break;

            blockEnd--;
        }

        if (blockEnd < 0) break;

        // Find blockStart going left
        int blockStart = blockEnd;

        while (blockStart >= 0) {
            bool hasContent = false;

            // If operator is here, include it
            if (opRow[blockStart] == '+' || opRow[blockStart] == '*') {
                hasContent = true;
            } else {
                // Check any digit in column
                for (const string &nr : numLines)
                    if (nr[blockStart] != ' ')
                        hasContent = true;
            }

            if (!hasContent) break;

            blockStart--;
        }

        blockStart++;

        // Extract operation
        char op = opRow[blockStart];

        vector<ll> numbers;

        // Extract each column right→left inside block
        for (int col = blockEnd; col >= blockStart; col--) {
            string digitStr;
            for (const string &nr : numLines) {
                char ch = nr[col];
                if (isdigit(ch)) digitStr.push_back(ch);
            }
            if (!digitStr.empty()) {
                numbers.push_back(stoll(digitStr));
            }
        }

        if (!numbers.empty())
            problems.push_back({numbers, op});

        blockEnd = blockStart - 1;
    }

    // Compute total
    ll grand = 0;
    for (auto &[nums, op] : problems) {
        ll v = (op == '+') ? 0 : 1;
        for (ll x : nums) {
            if (op == '+') v += x;
            else v *= x;
        }
        grand += v;
    }

    cout << grand << "\n";
    return 0;
}
