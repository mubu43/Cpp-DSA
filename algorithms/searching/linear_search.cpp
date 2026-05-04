/*
 * Linear Search
 *
 * Description: Walk the array from the start, checking each element until
 *              the target is found or the end is reached.
 * Use cases:   Unsorted data, very small arrays, when the target is likely
 *              near the front.
 * Time complexity:
 *              Best  -> O(1)   (target at index 0)
 *              Avg   -> O(n)
 *              Worst -> O(n)
 * Space complexity: O(1).
 *
 * Interview notes:
 *  - On unsorted data this is the best you can do without preprocessing.
 *  - If you are going to do many searches, sorting once and using binary
 *    search amortizes to O(log n) per query.
 */

#include <iostream>

/*
 * linearSearch
 *  Return the index of the first occurrence of `target`, or -1.
 *  Time complexity: O(n).
 */
int linearSearch(int values[], int length, int target) {
    for (int i = 0; i < length; i = i + 1) {
        if (values[i] == target) {
            return i;
        }
    }
    return -1;
}

// --- DEMO ---
int main() {
    int values[] = {7, 3, 11, 5, 1, 9, 4};
    int length = 7;

    std::cout << "linearSearch(11) = " << linearSearch(values, length, 11) << std::endl;
    std::cout << "linearSearch(7)  = " << linearSearch(values, length, 7)  << std::endl;
    std::cout << "linearSearch(99) = " << linearSearch(values, length, 99) << std::endl;

    return 0;
}
