/*
 * AnyPush — AI explanation
 * * Problem: Minimum Number of Food Buckets to Feed the Hamsters (LeetCode)
 * * Language: C
 * *
 * * Approach:
 * * Greedy strategy: When we find a hamster ('H'), we first try to place a bucket
 * * to its right (i+1) so it can also potentially serve the next hamster. If the
 * * right spot is blocked or unavailable, we fall back to placing it on the left (i-1).
 * *
 * * Evolution from v1:
 * * Our initial v1 logic laid the exact algorithmic foundation using direct array
 * * indexing. This resubmission transitions the traversal cleanly to pointer arithmetic,
 * * teaching us how low-level memory offsets express sequence traversal just as safely.
 * *
 * * Complexity:
 * * Time: O(N) because we traverse the string of length N at most once.
 * * Space: O(1) as we only use a counter variable without extra allocations.
 * *
 * * Trade-offs & What a naive approach costs:
 * * A naive simulation would try all combinations or complex interval scheduling
 * * (O(N^2) or extra memory), whereas this greedy single-pass approach achieves
 * * optimal time and space by always prioritizing the most versatile bucket spot.
 */

int minimumBuckets(char* hamsters) {
    int buckets = 0;

    for (int i = 0; *(hamsters+i); i++)
        if (*(hamsters+i) == 'H')
            if (*(hamsters+i+1) == '.') {
                buckets++;
                if (*(hamsters+i+2) == '\0')
                    break;
                i += 2;
            } else 
                if (i > 0 && *(hamsters+i - 1) == '.')
                    buckets++;
            else
                return -1;

    return buckets;
}
