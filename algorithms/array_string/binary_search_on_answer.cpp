/*
 * Binary Search on the Answer
 *
 * Description: When you cannot directly index a sorted array but the answer
 *              space is monotonic (you can ask "is X feasible?" and the
 *              feasibility flips exactly once as X grows), you can binary
 *              search over the answer instead of over data. Classic example:
 *              find the integer square root of a non-negative integer.
 * Use cases:   Square root, capacity planning ("smallest ship that can
 *              deliver in D days"), minimum largest sum partition,
 *              "Koko eating bananas".
 * Time complexity: O(log range) feasibility-check calls.
 * Space complexity: O(1).
 *
 * Interview notes:
 *  - Identify the monotone predicate first; without monotonicity you cannot
 *    binary search on the answer.
 *  - Decide whether you want the smallest valid value (lower bound) or the
 *    largest (upper bound), and write the loop accordingly.
 */

#include <iostream>

/*
 * integerSquareRoot
 *  Return the largest integer r such that r * r <= target.
 *  Equivalent to floor(sqrt(target)) for target >= 0.
 *  Time complexity: O(log target).
 */
int integerSquareRoot(int target) {
    if (target < 2) {
        return target;          // sqrt(0) = 0, sqrt(1) = 1.
    }

    int low = 1;
    int high = target / 2;      // For target >= 2, sqrt(target) <= target / 2.
    int bestSoFar = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        // Use long arithmetic to avoid overflow when squaring mid.
        long midSquared = (long)mid * (long)mid;
        if (midSquared == (long)target) {
            return mid;
        }
        if (midSquared < (long)target) {
            // mid is feasible (mid*mid <= target); try larger candidates.
            bestSoFar = mid;
            low = mid + 1;
        } else {
            // mid is too big; shrink the upper half.
            high = mid - 1;
        }
    }
    return bestSoFar;
}

// --- DEMO ---
int main() {
    int targets[] = {0, 1, 2, 4, 7, 16, 26, 100, 2147395599};
    for (int i = 0; i < 9; i = i + 1) {
        std::cout << "integerSquareRoot(" << targets[i] << ") = "
                  << integerSquareRoot(targets[i]) << std::endl;
    }
    return 0;
}
