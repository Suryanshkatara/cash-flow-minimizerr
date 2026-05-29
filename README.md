# Cash Flow Minimizer

## Problem
Minimize the number of transactions required to settle debts among people.

## Approach
1. Calculate net balance of each person.
2. Positive balance = creditor.
3. Negative balance = debtor.
4. Use priority queues to match debtors and creditors.
5. Settle the maximum possible amount in each transaction.

## Data Structures
- unordered_map
- priority_queue
- vector

## Time Complexity
O(N + M log M)

## Space Complexity
O(M)