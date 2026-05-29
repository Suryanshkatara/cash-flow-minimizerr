#include <vector>
#include <string>
#include <unordered_map>
#include <queue>
#include <algorithm>

using namespace std;

vector<vector<string>> minimizeCashFlow(vector<vector<string>>& transactions) {
    // Step 1: Compute net balance for each person
    unordered_map<string, long long> balance;
    for (const auto& t : transactions) {
        string debtor = t[0];
        string creditor = t[1];
        long long amount = stoll(t[2]); // Convert string amount to long long

        balance[debtor] -= amount;   // Debtor loses money
        balance[creditor] += amount; // Creditor gains money
    }

    // Step 2: Categorize into max-heaps
    // Max-heap stores pairs of {amount, name}
    priority_queue<pair<long long, string>> max_creditors;
    priority_queue<pair<long long, string>> max_debtors;

    for (const auto& entry : balance) {
        if (entry.second > 0) {
            max_creditors.push({entry.second, entry.first});
        } else if (entry.second < 0) {
            max_debtors.push({-entry.second, entry.first}); // Store absolute value
        }
    }

    vector<vector<string>> optimized_transactions;

    // Step 3: Greedily settle debts
    while (!max_creditors.empty() && !max_debtors.empty()) {
        auto creditor = max_creditors.top(); max_creditors.pop();
        auto debtor = max_debtors.top(); max_debtors.pop();

        // Settle the minimum of the two amounts
        long long settle_amount = min(creditor.first, debtor.first);

        // Record the transaction: [Debtor, Creditor, Amount]
        optimized_transactions.push_back({debtor.second, creditor.second, to_string(settle_amount)});

        // Update remaining balances
        long long remaining_credit = creditor.first - settle_amount;
        long long remaining_debt = debtor.first - settle_amount;

        if (remaining_credit > 0) {
            max_creditors.push({remaining_credit, creditor.second});
        }
        if (remaining_debt > 0) {
            max_debtors.push({remaining_debt, debtor.second});
        }
    }

    return optimized_transactions;
}