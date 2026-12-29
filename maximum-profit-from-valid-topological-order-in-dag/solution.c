/*
 * AnyPush — AI explanation
 * (AnyPush: AI explanation unavailable — Gemini error 503: {
 *   "error": {
 *     "code": 503,
 *     "message": "This model is currently experiencing high demand. Spikes in demand are usually temporary. Please try again later.",
 *     "status": "UNAVAILABLE"
 *   }
 * }
 * )
 */

int maxProfit(int n, int** edges, int edgesSize, int* edgesColSize, int* score, int scoreSize) {
    if (edgesSize == 0) {
        int vals[22];
        for (int i = 0; i < n; i++) vals[i] = score[i];
        for (int i = 1; i < n; i++) {
            int key = vals[i];
            int j = i - 1;
            while (j >= 0 && vals[j] > key) {
                vals[j + 1] = vals[j];
                j--;
            }
            vals[j + 1] = key;
        }
        int ans = 0;
        for (int i = 0; i < n; i++)
            ans += vals[i] * (i + 1);
        return ans;
    }

    int prereq[22] = {0};
    int anc[22] = {0};
    int desc[22] = {0};

    for (int i = 0; i < edgesSize; i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        prereq[v] |= (1 << u);
        anc[v] |= (1 << u);
        desc[u] |= (1 << v);
    }

    for (int k = 0; k < n; k++) {
        int kbit = 1 << k;
        for (int i = 0; i < n; i++) {
            if (anc[i] & kbit) 
                anc[i] |= anc[k];
            if (desc[i] & kbit) 
                desc[i] |= desc[k];
        }
    }

    unsigned char used[22] = {0};
    for (int i = 0; i < n; i++) {
        if (used[i]) 
            continue;
        int group[22];
        int gsz = 0;
        for (int j = i; j < n; j++) {
            if (!used[j] && anc[j] == anc[i] && desc[j] == desc[i]) {
                used[j] = 1;
                group[gsz++] = j;
            }
        }
        if (gsz > 1) {
            for (int a = 1; a < gsz; a++) {
                int key = group[a];
                int b = a - 1;
                while (b >= 0 && score[group[b]] > score[key]) {
                    group[b + 1] = group[b];
                    b--;
                }
                group[b + 1] = key;
            }
            for (int a = 1; a < gsz; a++)
                prereq[group[a]] |= (1 << group[a - 1]);
            
        }
    }

    int total = 1 << n;
    int full = total - 1;
    int half = n / 2;
    int maxLayer = 1;
    for (int i = 1; i <= half; i++)
        maxLayer = (int)((long long)maxLayer * (n - i + 1) / i);

    int* dp = (int*)calloc((size_t)total, sizeof(int));
    int* cur = (int*)malloc((size_t)maxLayer * sizeof(int));
    int* nxt = (int*)malloc((size_t)maxLayer * sizeof(int));

    int curSz = 1;
    cur[0] = 0;

    for (int pos = 1; pos <= n; pos++) {
        int nxtSz = 0;
        for (int k = 0; k < curSz; k++) {
            int mask = cur[k];
            int base = dp[mask];
            int rem = full ^ mask;
            while (rem) {
                int bit = rem & -rem;
                int i = __builtin_ctz(bit);
                rem ^= bit;
                if ((mask & prereq[i]) == prereq[i]) {
                    int nm = mask | bit;
                    int val = base + score[i] * pos;
                    if (dp[nm] == 0) {
                        nxt[nxtSz++] = nm;
                        dp[nm] = val;
                    } else if (val > dp[nm]) {
                        dp[nm] = val;
                    }
                }
            }
        }
        int* tmp = cur;
        cur = nxt;
        nxt = tmp;
        curSz = nxtSz;
    }

    int ans = dp[full];
    free(dp);
    free(cur);
    free(nxt);
    return ans;
}
