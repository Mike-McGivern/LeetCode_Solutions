#include <stdlib.h>
#include <limits.h>

int minimumAverageDifference(int* nums, int numsSize) {
    long long totalSum = 0;
    for(int i = 0; i < numsSize; i++)
        totalSum += nums[i];
    long long leftSum = 0;
    long long minDiff = LLONG_MAX;
    int answer = 0;
    for(int i = 0; i < numsSize; i++) {
        leftSum += nums[i];
        long long leftAvg = leftSum / (i + 1);
        long long rightSum = totalSum - leftSum;
        long long rightAvg = 0;
        if(i != numsSize - 1) rightAvg = rightSum / (numsSize - i - 1);
        long long diff = leftAvg > rightAvg ? leftAvg - rightAvg : rightAvg - leftAvg; 
        if(diff < minDiff) {
            minDiff = diff;
            answer = i;
        }  
    }

    return answer;
}
