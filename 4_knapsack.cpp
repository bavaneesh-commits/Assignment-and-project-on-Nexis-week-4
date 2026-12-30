#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n, capacity;
    cout << "Number of items and capacity: ";
    if (!(cin >> n >> capacity) || n <= 0 || capacity < 0) { cout << "Invalid input\n"; return 1; }

    vector<int> wt(n), val(n);
    cout << "Enter weight and value of each item:\n";
    for (int i = 0; i < n; i++)
        if (!(cin >> wt[i] >> val[i]) || wt[i] < 0) { cout << "Invalid item\n"; return 1; }

    vector<int> dp(capacity + 1, 0);
    for (int i = 0; i < n; i++)
        for (int c = capacity; c >= wt[i]; c--)   // backwards: each item used once
            dp[c] = max(dp[c], val[i] + dp[c - wt[i]]);

    cout << "Maximum value: " << dp[capacity] << endl;
}
