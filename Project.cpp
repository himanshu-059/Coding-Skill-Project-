#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, W;

    cout << "Enter number of items: ";
    cin >> n;

    vector<int> weight(n), value(n);

    cout << "Enter weights:\n";
    for(int i = 0; i < n; i++) cin >> weight[i];

    cout << "Enter values:\n";
    for(int i = 0; i < n; i++) cin >> value[i];

    cout << "Enter maximum capacity: ";
    cin >> W;

    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    // Fill DP
    for(int i = 1; i <= n; i++) {
        for(int w = 0; w <= W; w++) {
            if(weight[i-1] <= w) {
                dp[i][w] = max(dp[i-1][w],
                               value[i-1] + dp[i-1][w - weight[i-1]]);
            } else {
                dp[i][w] = dp[i-1][w];
            }
        }
    }

    cout << "\n\n========== DP TABLE (COMPACT VIEW) ==========\n\n";

    // Header
    cout << "Item | ";
    for(int w = 0; w <= W; w++) {
        cout << setw(3) << w << " ";
    }

    cout << "\n---------------------------------------------\n";

    // Rows
    for(int i = 0; i <= n; i++) {
        cout << setw(4) << i << " | ";
        for(int w = 0; w <= W; w++) {
            cout << setw(3) << dp[i][w] << " ";
        }
        cout << "\n";
    }

    cout << "\nMaximum Value: " << dp[n][W] << endl;

    // Backtracking
    int w = W;
    vector<int> selected;

    for(int i = n; i > 0 && w > 0; i--) {
        if(dp[i][w] != dp[i-1][w]) {
            selected.push_back(i - 1);
            w -= weight[i - 1];
        }
    }

    reverse(selected.begin(), selected.end());

    cout << "Selected items (0-based index): ";
    for(int x : selected) cout << x << " ";
    cout << endl;

    return 0;
}
