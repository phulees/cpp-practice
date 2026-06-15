#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include <algorithm>
#include <set>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <stack>
#include <cstdlib>
using namespace std;

// 34
class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        return {binarySearchLeft(nums, target), binarySearchRight(nums, target)};
    }
private:
    int binarySearchLeft(const vector<int>& nums, const int& target) {
        int left = 0, right = nums.size() - 1, ans = -1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (nums[mid] == target) {
                ans = mid;
                right = mid - 1;
            }
            else if (nums[mid] > target) right = mid - 1;
            else left = mid + 1;
        }
        return ans;
    }

    int binarySearchRight(const vector<int>& nums, const int& target) {
        int left = 0, right = nums.size() - 1, ans = -1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (nums[mid] == target) {
                ans = mid;
                left = mid + 1;
            }
            else if (nums[mid] > target) right = mid - 1;
            else left = mid + 1;
        }
        return ans;
    }
};

// 35
class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        int left = 0, right = nums.size() - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (nums[mid] == target) {
                return mid;
            }
            else if (nums[mid] > target) right = mid - 1;
            else left = mid + 1;
        }
        return left;
    }
};

// 74
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        if (matrix.empty() || matrix[0].empty()) return false;
        int left = 0, row = matrix.size(), col = matrix[0].size(), right = row * col - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2, mrow = mid / row, mcol = mid - mrow * row;
            if (matrix[mrow][mcol] == target) {
                return true;
            }
            else if (matrix[mrow][mcol] > target) right = mid - 1;
            else left = mid + 1;
        }
        return false;
    }
};

// 88
class Solution {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        vector<int> temp(m + n);
        int i = 0, j = 0, k = 0;
        while (i < m && j < n) {
            if (nums1[i] <= nums2[j]) temp[k++] = nums1[i++];
            else temp[k++] = nums2[j++];
        }
        while (i < m) temp[k++] = nums1[i++];
        while (j < n) temp[k++] = nums2[j++];
        for (int i = 0; i < m + n; i++) nums1[i] = temp[i];
    }
};

// 162
class Solution {
private:
    bool peakVCl(const vector<int>& nums, const int& index) {
        int n = nums.size();
        if (n == 1) return true;
        if (index == 0) return nums[index] > nums[index + 1];
        if (index == n - 1) return nums[index] > nums[index - 1];
        return nums[index] > nums[index + 1] && nums[index] > nums[index - 1];
    }
public:
    int findPeakElement(vector<int>& nums) {
        int left = 0, right = nums.size() - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (peakVCl(nums, mid)) return mid;
            else if (nums[mid + 1] > nums[mid]) left = mid + 1;
            else right = mid - 1;
        }
    }
};

// 912
class Solution {
private:
    void selectionSort(vector<int>& a) {
        int n = a.size();
        for (int i = 0; i < n - 1; i++) {
            int min_pos = i;
            for (int j = i + 1; j < n; j++) {
                if (a[j] < a[min_pos]) min_pos = j;
            }
            swap(a[i], a[min_pos]);
        }
    }
    void insertionSort(vector<int>& a) {
        int n = a.size();
        for (int i = 1; i < n; i++) {
            int x = a[i];
            int j = i - 1;
            while (j >= 0 && a[j] > x) {
                a[j + 1] = a[j];
                j--;
            }
            a[j + 1] = x;
        }
    }
    void bubbleSort(vector<int>& a) {
        int n = a.size();
        for (int i = 0; i < n - 1; i++) {
            bool swaped = false;
            for (int j = 0; j < n - i - 1; j++) {
                if (a[j] > a[j + 1]) {
                    swaped = true;
                    swap(a[j], a[j + 1]);
                }
            }
            if (!swaped) break;
        }
    }
    void merge(vector<int>& a, int left, int mid,int right) {
        vector<int> L(a.begin() + left, a.begin() + mid + 1);
        vector<int> R(a.begin() + mid + 1, a.begin() + right + 1);
        int i = 0, j = 0;
        while (i < L.size() && j < R.size()) {
            if (L[i] <= R[j]) a[left++] = L[i++];
            else a[left++] = R[j++];
        }
        while (i < L.size()) a[left++] = L[i++];
        while (j < R.size()) a[left++] = R[j++];
    }
    void mergeSort(vector<int>& a, int left, int right) {
        if (left < right) {
            int mid = left + (right - left) / 2;
            mergeSort(a, left, mid);
            mergeSort(a, mid + 1, right);
            merge(a, left, mid, right);
        }
    }
    int partitionLomuto(vector<int>& a, int left, int right) {
        int rd = left + rand() % (right - left + 1);
        swap(a[rd], a[right]);
        int pivot = a[right],i = left - 1;
        for (int j = left; j < right; j++) {
            if (a[j] <= pivot) {
                i++;
                swap(a[i], a[j]);
            }
        }
        i++;
        swap(a[i], a[right]);
        return i;
    }
    void quickSortLomuto(vector<int>& a, int left, int right) {
        if (left < right) {
            int pos = partitionLomuto(a, left, right);
            quickSortLomuto(a, left, pos - 1);
            quickSortLomuto(a, pos + 1, right);
        }
    }
    int partitionHoare(vector<int>& a, int left, int right) {
        int rd = left + rand() % (right - left + 1);
        int i = left - 1, j = right + 1, pivot = a[rd];
        while (true) {
            do {
                i++;
            } while (a[i] < pivot);
            do {
                j--;
            } while (a[j] > pivot);
            if (i < j) swap(a[i], a[j]);
            else return j;
        }
    }
    void quickSortHoare(vector<int>& a, int left, int right) {
        if (left < right) {
            int pos = partitionHoare(a, left, right);
            quickSortHoare(a, left, pos);
            quickSortHoare(a, pos + 1, right);
        }
    }
    void quickSort3Way(vector<int>& a, int left, int right) {
    if (left >= right) return;

    int rd = left + rand() % (right - left + 1);
    swap(a[left], a[rd]);
    
    int pivot = a[left];
    int lt = left;
    int gt = right;
    int i = left + 1;

    while (i <= gt) {
        if (a[i] < pivot) {
            swap(a[lt], a[i]);
            lt++;
            i++;
        } else if (a[i] > pivot) {
            swap(a[i], a[gt]);
            gt--;
        } else {
            i++;
        }
    }

    quickSort3Way(a, left, lt - 1);
    quickSort3Way(a, gt + 1, right);
    }
    void countingSortByDigit(vector<int>& a, int exp) {
        int n = a.size();
        vector<int> count(10, 0), output(n);

        for (int i = 0; i < n; i++) {
            int digit = (a[i] / exp) % 10;
            count[digit]++;
        }
        for (int i = 1; i < 10; i++) {
            count[i] += count[i - 1];
        }
        for (int i = n - 1; i >= 0; i--) {
            int digit = (a[i] / exp) % 10;
            output[count[digit] - 1] = a[i];
            count[digit]--;
        }
        a = output;
    }
    void radixSort(vector<int>& a) {
        if (!a.empty()) return;
        int mx = *max_element(a.begin(), a.end());
        for (int exp = 1; mx / exp > 0; exp *= 10) {
            countingSortByDigit(a, exp);
        }
    }
public:
    vector<int> sortArray(vector<int>& nums) {
        radixSort(nums);
        return nums;
    }
};

// 215
class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        return nums[nums.size() - k];
    }
};

// 973
class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        int n = points.size();
        vector<pair<int, vector<int>>> d(n);
        for (int i = 0; i < n; i++) {
            d[i].first = points[i][0] * points[i][0] + points[i][1] * points[i][1];
            d[i].second = points[i];
        }
        
        sort(d.begin(), d.end());
        d.resize(k);
        vector<vector<int>> ans(k);

        for (int i = 0; i < k; i++) ans[i] = d[i].second;
        return ans;
    }
};

// 414
class Solution {
public:
    int thirdMax(vector<int>& nums) {
        long long st = LLONG_MIN, nd = LLONG_MIN, rd = LLONG_MIN;
        for (int num : nums) {
            if (num == st || num == nd || num == rd) continue;
            else if (num > st) {
                rd = nd;
                nd = st;
                st = num;
            } else if (num > nd) {
                rd = nd;
                nd = num;
            } else if (num > rd) rd = num;
        }
        return (rd != LLONG_MIN) ? st : rd;
    }
};

// 389
class Solution {
public:
    char findTheDifference(string s, string t) {
        unordered_map<char, int> mp;
        for (char c : s) {
            mp[c]++;
        }

        for (char c : t) {
            if (--mp[c] < 0) return c;
        }
        return NULL;
    }
};