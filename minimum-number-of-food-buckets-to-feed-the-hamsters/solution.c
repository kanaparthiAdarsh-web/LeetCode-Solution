/*
 * AnyPush — AI explanation
 * Core Idea:
 * Greedy left-to-right placement. When we encounter a hamster ('H'), we prioritize placing a bucket to its right (at i + 1) because that same bucket can also feed a potential hamster at i + 2. If the right spot is blocked or unavailable, we fall back to placing the bucket on the left (at i - 1).
 *
 * Complexity:
 * Time Complexity: O(N) since we make a single linear pass through the string.
 * Space Complexity: O(1) as we modify no extra structures and use only a few scalar variables.
 *
 * Trade-off & Rationale:
 * A purely brute-force or backtracking approach would try every possible bucket configuration, exploding exponentially to O(3^N) or requiring complex dynamic programming. This greedy strategy makes locally optimal choices that are globally provable, achieving optimal time and space with minimal code complexity.
 *
 * What a Naive Attempt Costs:
 * A simpler initial thought is to place a bucket adjacent to every single hamster without checking future overlaps, which would easily over-allocate buckets and fail the minimum constraint. The learning here is that looking one step ahead (checking i + 2) is all it takes to transition from a wasteful local placement to an optimal one.
 */

int minimumBuckets(char* hamsters) {
    int buckets = 0;

    for (int i = 0; hamsters[i]; i++)
        if (hamsters[i] == 'H')
            if (hamsters[i + 1] == '.') {
                buckets++;
                if (hamsters[i + 2] == '\0')
                    break;
                i += 2;
            } else 
                if (i > 0 && hamsters[i - 1] == '.')
                    buckets++;
            else
                return -1;

    return buckets;
}
