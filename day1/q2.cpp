#include <bits/stdc++.h>
using namespace std;

int main(int argc, char const *argv[]) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream fin(argv[1]);
    string line;

    long long pos = 50;   // current dial position
    long long ans = 0;    // total times any click lands on 0

    while (fin >> line) {
        char dir = line[0];
        long long d = stoll(line.substr(1));  // distance

        long long s = pos; // starting position for this rotation
        long long hits = 0;

        if (dir == 'L') {
            long long first;
            if (s == 0) first = 100;
            else        first = s;

            if (d >= first) {
                hits = 1 + (d - first) / 100;
            }

            ans += hits;

            // update final position
            long long tmp = (s - d) % 100;
            if (tmp < 0) tmp += 100;
            pos = tmp;
        } else if (dir == 'R') {
            long long first;
            if (s == 0) first = 100;
            else        first = 100 - s;

            if (d >= first) {
                hits = 1 + (d - first) / 100;
            }

            ans += hits;

            // update final position
            pos = (s + d) % 100;
        }
    }

    cout << ans << "\n";
    return 0;
}
