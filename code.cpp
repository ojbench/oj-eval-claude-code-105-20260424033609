#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;

    // dp[i][j] = expected days to eat j apples starting with i apples
    // We want dp[n][m]
    // dp[i][j] = 1 + sum_{k=1}^{min(i, j)} (1/i) * dp[i-k][j-k] + sum_{k=min(i, j)+1}^{i} (1/i) * 0
    // Actually, if we eat k apples, we have i-k left, and we need to eat j-k more.
    // If k >= j, we have already eaten at least j apples, so 0 more days needed.
    // So dp[i][j] = 1 + (1/i) * sum_{k=1}^{min(i, j-1)} dp[i-k][j-k]

    vector<vector<double>> dp(n + 1, vector<double>(m + 1, 0.0));

    for (int j = 1; j <= m; ++j) {
        for (int i = 1; i <= n; ++i) {
            double sum = 0;
            for (int k = 1; k < j && k <= i; ++k) {
                sum += dp[i - k][j - k];
            }
            dp[i][j] = 1.0 + sum / (double)i;
        }
    }

    cout << fixed << setprecision(2) << dp[n][m] << endl;

    return 0;
}
