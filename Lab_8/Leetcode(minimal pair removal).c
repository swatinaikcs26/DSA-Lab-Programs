#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

bool isNonDecreasing(int* arr, int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }
    return true;
}

int minimumPairRemoval(int* nums, int numsSize) {
    int operations = 0;
    int n = numsSize;

    while (!isNonDecreasing(nums, n)) {
        int minSum = INT_MAX;
        int bestIdx = 0;

        for (int i = 0; i < n - 1; i++) {
            int pairSum = nums[i] + nums[i + 1];
            if (pairSum < minSum) {
                minSum = pairSum;
                bestIdx = i;
            }
        }

        nums[bestIdx] = minSum;
        for (int i = bestIdx + 1; i < n - 1; i++) {
            nums[i] = nums[i + 1];
        }

        n--;
        operations++;
    }

    return operations;
}

int main() {
    // Example 1
    int nums1[] = {5, 2, 3, 1};
    int size1 = sizeof(nums1) / sizeof(nums1[0]);
    printf("Example 1 Output: %d\n", minimumPairRemoval(nums1, size1));

    // Example 2
    int nums2[] = {1, 2, 2};
    int size2 = sizeof(nums2) / sizeof(nums2[0]);
    printf("Example 2 Output: %d\n", minimumPairRemoval(nums2, size2));

    return 0;
}
