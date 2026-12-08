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

int minimumAverageDifference(int* nums, int numsSize) {
    long long totalSum = 0;
    for (int i = 0; i < numsSize; totalSum += nums[i],i++);

    long long leftSum = 0;
    long long minDiff = totalSum + 1;
    int bestIdx = 0;

    for (int i = 0; i < numsSize; i++) {
        leftSum += nums[i];
        long long leftAvg = leftSum / (i + 1);
        long long rightAvg = (i == numsSize - 1) ? 0 : (totalSum - leftSum) / (numsSize - i - 1);
        long long diff = leftAvg > rightAvg ? leftAvg - rightAvg : rightAvg - leftAvg;

        if (diff < minDiff)
            minDiff = diff,bestIdx = i;
    }

    return bestIdx;
}
