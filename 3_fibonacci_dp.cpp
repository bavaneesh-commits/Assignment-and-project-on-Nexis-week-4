#include <iostream>
#include <vector>
using namespace std;

long long memo(int n, vector<long long>& dp) {
    if (n <= 1) return n;
    if (dp[n] != -1) return dp[n];
    return dp[n] = memo(n - 1, dp) + memo(n - 2, dp);
}

long long tabulation(int n) {
    vector<long long> dp(n + 2, 0);
    dp[1] = 1;
    for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}

int main() {
    int n;
    cout << "Enter n (0 to 92): ";
    if (!(cin >> n) || n < 0 || n > 92) { cout << "Invalid n\n"; return 1; }

    vector<long long> dp(n + 1, -1);
    cout << "Memoization: " << memo(n, dp) << endl;
    cout << "Tabulation: " << tabulation(n) << endl;
}
