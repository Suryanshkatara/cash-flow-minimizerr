# Strategy

1. Compute net balance for every person.
2. Separate debtors and creditors.
3. Store them in max-heaps.
4. Pick the largest debtor and largest creditor.
5. Transfer the minimum required amount.
6. Repeat until all balances become zero.

This removes unnecessary intermediate transactions and simplifies debt settlement.