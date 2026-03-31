#include <bits/stdc++.h>

class Solution {
public:
    int findMin(std::vector<int>& nums) {
        int size = nums.size();
        int left = 0;
        int right = size - 1;
        int mid = right / 2;

        while(left < right) {
            if(nums[mid] == nums[right]) {
                right--;
            }
            else if(nums[mid] < nums[right]) {
                right = mid;
            }
            else{
                left = mid + 1;
            }
            
            mid = (left + right) / 2;
        }

        return nums[right];
    }
};


