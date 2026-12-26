/*
 * AnyPush — AI explanation
 * Core Idea: We track the state of each bulb (1 to 100) using a fixed-size frequency array acting as a toggle switch. As we process the input array, we flip the bit for each bulb and maintain a running count of currently lit bulbs, finally collecting the active ones into a dynamically allocated result array.
 *
 * Complexity: Time complexity is O(N + M) where N is the number of operations and M is the maximum bulb value (100), since we iterate through the input once and then scan the small fixed-size state array; Space complexity is O(1) auxiliary space (excluding the output), as the tracking array uses a constant 101 bytes regardless of input size.
 *
 * Trade-off & Why It Works: A naive approach of simulating a dynamic list or sorting the bulbs on every toggle would result in O(N^2) or unnecessary overhead. Leveraging the problem's strict constraint that bulb identifiers are bounded (<= 100) allows us to replace heavy hash sets with a direct-address array, trading a tiny fixed memory footprint for optimal O(1) state lookups.
 *
 * Room for Improvement: While optimal for the stated constraints, this solution hardcodes the upper bound of 100; if generalized to arbitrary 32-bit integers, this array-based approach would waste memory, requiring a hash table or sorting-based deduplication instead.
 */

int* toggleLightBulbs(int* bulbs, int bulbsSize, int* returnSize) {
    unsigned char on[101] = {0};
    int count = 0;

    for (int i = 0; i < bulbsSize; i++) {
        int b = bulbs[i];
        on[b] ^= 1;
        count += on[b] ? 1 : -1;
    }

    *returnSize = count;
    if (count == 0) 
        return NULL;

    int* res = (int*)malloc(count * sizeof(int));
    int idx = 0;
    for (int b = 1; b <= 100 && idx < count; b++)
        if (on[b])
            res[idx++] = b;

    return res;
}
