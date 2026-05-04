/*
 * Fibonacci (naive recursion + memoized with a plain array cache)
 *
 * Description: The Fibonacci sequence is defined by
 *                F(0) = 0, F(1) = 1, F(n) = F(n-1) + F(n-2)
 *              The naive recursive implementation recomputes the same
 *              subproblems over and over, taking exponential time. A plain
 *              array used as a memo turns it into a linear-time algorithm.
 * Use cases:   Teaching recursion, dynamic programming intuition,
 *              benchmarking memoization.
 * Time complexity:
 *              naiveFibonacci    -> O(phi^n) ~ exponential
 *              memoizedFibonacci -> O(n)
 * Space complexity:
 *              naiveFibonacci    -> O(n) recursion depth only
 *              memoizedFibonacci -> O(n) for the cache + recursion stack
 *
 * Interview notes:
 *  - Be ready to also show the iterative O(n) two-variable form. It uses
 *    O(1) memory and is what you would actually ship.
 *  - Memoization is *top-down* DP; tabulation is *bottom-up* DP. Mention
 *    both terms by name.
 */

#include <iostream>

const int MEMO_SIZE = 64;
const long UNCOMPUTED = -1;

/*
 * naiveFibonacci
 *  Direct recursion, exponential time.
 *  Time complexity: O(phi^n).
 */
long naiveFibonacci(int n) {
    // Base cases match the mathematical definition.
    if (n < 2) {
        return n;
    }
    return naiveFibonacci(n - 1) + naiveFibonacci(n - 2);
}

/*
 * memoizedFibonacciHelper
 *  Recursion with a plain-array cache.
 *  Time complexity: O(n).
 */
long memoizedFibonacciHelper(int n, long memo[]) {
    if (n < 2) {
        return n;
    }
    // If we have already computed this value, return it instantly.
    if (memo[n] != UNCOMPUTED) {
        return memo[n];
    }
    long result = memoizedFibonacciHelper(n - 1, memo)
                + memoizedFibonacciHelper(n - 2, memo);
    memo[n] = result;
    return result;
}

/*
 * memoizedFibonacci
 *  Public driver. Builds the cache and delegates.
 *  Time complexity: O(n).
 */
long memoizedFibonacci(int n) {
    long memo[MEMO_SIZE];
    for (int i = 0; i < MEMO_SIZE; i = i + 1) {
        memo[i] = UNCOMPUTED;
    }
    if (n >= MEMO_SIZE) {
        std::cout << "memoizedFibonacci: n too large for static memo" << std::endl;
        return -1;
    }
    return memoizedFibonacciHelper(n, memo);
}

// --- DEMO ---
int main() {
    // Compare both versions on small inputs where the naive version still finishes.
    for (int n = 0; n <= 10; n = n + 1) {
        std::cout << "F(" << n << ") naive = " << naiveFibonacci(n)
                  << "  memoized = " << memoizedFibonacci(n) << std::endl;
    }

    // Larger n shows where memoization wins decisively.
    std::cout << "memoizedFibonacci(40) = " << memoizedFibonacci(40) << std::endl;
    std::cout << "memoizedFibonacci(60) = " << memoizedFibonacci(60) << std::endl;

    return 0;
}
