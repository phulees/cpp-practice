#include <iostream>
#include <vector>
using namespace std;

// Tìm vị trí đầu tiên >= x
int my_lower_bound(const vector<int>& a, int x) {
    int left = 0, right = a.size() - 1;
    int res = a.size(); // Mặc định nếu không tìm thấy sẽ trả về size của mảng
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (a[mid] >= x) {
            res = mid;       // Ghi nhận vị trí tiềm năng
            right = mid - 1; // Tiếp tục tìm sang nửa bên trái để tìm vị trí đầu tiên
        } else {
            left = mid + 1;  // Thu hẹp sang nửa bên phải
        }
    }
    return res;
}

// Tìm vị trí đầu tiên > x
int my_upper_bound(const vector<int>& a, int x) {
    int left = 0, right = a.size() - 1;
    int res = a.size(); // Mặc định nếu không tìm thấy sẽ trả về size của mảng
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (a[mid] > x) {
            res = mid;       // Ghi nhận vị trí tiềm năng
            right = mid - 1; // Tiếp tục tìm sang nửa bên trái để tìm vị trí đầu tiên > x
        } else {
            left = mid + 1;  // Thu hẹp sang nửa bên phải nếu a[mid] <= x
        }
    }
    return res;
}
