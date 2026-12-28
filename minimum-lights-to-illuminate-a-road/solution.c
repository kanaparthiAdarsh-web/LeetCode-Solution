/*
 * AnyPush — AI explanation
 * Problem: Minimum Lights to Illuminate a Road (LeetCode Medium)
 * Language: C
 *
 * Approach:
 * This solution uses a difference array to track coverage ranges and identify dark
 * segments along the road. By marking the start (+1) and end (-1) of each lit
 * interval, a single sweep calculates the active coverage at every position.
 * Uncovered gaps are then counted and greedily spanned with the minimum number
 * of lights required.
 *
 * Complexity:
 * - Time: O(n) because we make a constant number of linear passes over the array.
 * - Space: O(n) to allocate the auxiliary difference array for range updates.
 *
 * Trade-off:
 * A naive simulation approach would update each light's range element-by-element,
 * costing O(n * max_range) time and risking TLE on dense inputs. The difference
 * array trades O(n) extra space to drop the time complexity down to optimal linear
 * time.
 *
 * Improvement Note:
 * While clean, this solution dynamically allocates heap memory via calloc; a more
 * embedded-friendly version could eliminate malloc entirely by using state variables
 */

int minLights(int* lights, int lightsSize) {
    int n = lightsSize;
    int* diff = (int*)calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        int v = lights[i];
        if (v > 0) {
            int l = i - v;
            if (l < 0) 
                l = 0;
            diff[l]++;

            int r = i + v + 1;
            if (r < n) 
                diff[r]--;
        }
    }

    int cov = 0;
    int run = 0;
    int ans = 0;

    for (int i = 0; i < n; i++) {
        cov += diff[i];
        if (cov == 0)
            run++;
         else 
            if (run > 0) {
                ans += (run + 2) / 3;
                run = 0;
        }
    }

    if (run > 0)
        ans += (run + 2) / 3;

    free(diff);
    return ans;
}
