/*
 * Hash Map (chained, fixed bucket count)
 *
 * Description: Maps integer keys to integer values. Uses an array of
 *              singly-linked-list "buckets" so collisions are handled by
 *              chaining: every key whose hash maps to bucket b lives on
 *              that bucket's list.
 * Use cases:   Constant-time lookup, frequency tables, deduplication, set
 *              membership, caches.
 * Time complexity (with a good hash and load factor ~ alpha):
 *              put    -> O(1) average, O(n) worst case
 *              get    -> O(1) average, O(n) worst case
 *              remove -> O(1) average, O(n) worst case
 *              hash   -> O(1)
 * Space complexity: O(n + bucketCount).
 *
 * Interview notes:
 *  - Bad hash + heavy collisions degrade everything to O(n).
 *  - For full credit be ready to discuss open addressing (linear / quadratic
 *    probing, double hashing) and dynamic resizing when load factor crosses
 *    a threshold (~0.7).
 *  - Negative keys: use abs() or unsigned arithmetic before mod.
 */

#include <iostream>

// Each entry in a bucket chain holds a key/value pair plus a `next` link.
struct HashEntry {
    int key;
    int value;
    HashEntry* next;
};

class HashMap {
private:
    HashEntry** buckets;     // Array of chain heads.
    int bucketCount;
    int entryCount;          // Total number of (key, value) pairs stored.

    /*
     * hash
     *  Map an integer key to a bucket index.
     *  Returns: an index in [0, bucketCount).
     *  Time complexity: O(1).
     */
    int hash(int key) {
        // Use absolute value so negative keys still produce a non-negative index.
        int hashedValue = key;
        if (hashedValue < 0) {
            hashedValue = -hashedValue;
        }
        return hashedValue % bucketCount;
    }

public:
    /*
     * Constructor
     *  Allocate the bucket array and zero out every chain head.
     *  Time complexity: O(bucketCount).
     */
    HashMap(int numberOfBuckets) {
        bucketCount = numberOfBuckets;
        entryCount = 0;
        buckets = new HashEntry*[bucketCount];
        for (int i = 0; i < bucketCount; i = i + 1) {
            buckets[i] = 0;
        }
    }

    /*
     * Destructor
     *  Walk every chain and free every entry.
     *  Time complexity: O(n + bucketCount).
     */
    ~HashMap() {
        for (int i = 0; i < bucketCount; i = i + 1) {
            HashEntry* currentEntry = buckets[i];
            while (currentEntry != 0) {
                HashEntry* nextEntry = currentEntry->next;
                delete currentEntry;
                currentEntry = nextEntry;
            }
        }
        delete[] buckets;
    }

    /*
     * put
     *  Insert or update a key/value pair.
     *  Time complexity: O(1) average.
     */
    void put(int key, int value) {
        int bucketIndex = hash(key);

        // First, check whether the key already exists in the bucket; update if so.
        HashEntry* currentEntry = buckets[bucketIndex];
        while (currentEntry != 0) {
            if (currentEntry->key == key) {
                currentEntry->value = value;
                return;
            }
            currentEntry = currentEntry->next;
        }

        // Otherwise, prepend a new entry to the bucket's chain (O(1) insert).
        HashEntry* newEntry = new HashEntry();
        newEntry->key = key;
        newEntry->value = value;
        newEntry->next = buckets[bucketIndex];
        buckets[bucketIndex] = newEntry;
        entryCount = entryCount + 1;
    }

    /*
     * get
     *  Look up a value by key.
     *  Returns: the value, or -1 if the key is not present.
     *  Time complexity: O(1) average.
     */
    int get(int key) {
        int bucketIndex = hash(key);
        HashEntry* currentEntry = buckets[bucketIndex];
        while (currentEntry != 0) {
            if (currentEntry->key == key) {
                return currentEntry->value;
            }
            currentEntry = currentEntry->next;
        }
        return -1;
    }

    /*
     * remove
     *  Delete the entry for `key`, if any.
     *  Returns: true if removed.
     *  Time complexity: O(1) average.
     */
    bool remove(int key) {
        int bucketIndex = hash(key);
        HashEntry* previousEntry = 0;
        HashEntry* currentEntry = buckets[bucketIndex];

        // Walk the chain with a trailing previous pointer so we can rewire on match.
        while (currentEntry != 0) {
            if (currentEntry->key == key) {
                if (previousEntry == 0) {
                    buckets[bucketIndex] = currentEntry->next;
                } else {
                    previousEntry->next = currentEntry->next;
                }
                delete currentEntry;
                entryCount = entryCount - 1;
                return true;
            }
            previousEntry = currentEntry;
            currentEntry = currentEntry->next;
        }
        return false;
    }

    /*
     * containsKey
     *  Time complexity: O(1) average.
     */
    bool containsKey(int key) {
        int bucketIndex = hash(key);
        HashEntry* currentEntry = buckets[bucketIndex];
        while (currentEntry != 0) {
            if (currentEntry->key == key) {
                return true;
            }
            currentEntry = currentEntry->next;
        }
        return false;
    }

    int size() {
        return entryCount;
    }

    /*
     * print
     *  Print every bucket and its chain. Useful to visualize collisions.
     *  Time complexity: O(n + bucketCount).
     */
    void print() {
        for (int i = 0; i < bucketCount; i = i + 1) {
            std::cout << "bucket[" << i << "]: ";
            HashEntry* currentEntry = buckets[i];
            while (currentEntry != 0) {
                std::cout << "(" << currentEntry->key << "->" << currentEntry->value << ") ";
                currentEntry = currentEntry->next;
            }
            std::cout << std::endl;
        }
    }
};

// --- DEMO ---
int main() {
    // Use a small bucket count so we can clearly see collisions.
    HashMap map(5);

    map.put(1, 100);
    map.put(2, 200);
    map.put(6, 600);    // Collides with key 1 (both hash to bucket 1).
    map.put(11, 1100);  // Also collides with bucket 1.
    map.put(-3, -300);  // abs(-3) % 5 = 3.

    map.print();
    std::cout << "size = " << map.size() << std::endl;

    std::cout << "get(6)  = " << map.get(6) << std::endl;
    std::cout << "get(99) = " << map.get(99) << std::endl;
    std::cout << "containsKey(11) = " << (map.containsKey(11) ? "true" : "false") << std::endl;

    // Update existing key, then remove some.
    map.put(1, 999);
    std::cout << "after put(1, 999) get(1) = " << map.get(1) << std::endl;
    map.remove(6);
    map.remove(11);
    std::cout << "after removing 6 and 11:" << std::endl;
    map.print();

    return 0;
}
