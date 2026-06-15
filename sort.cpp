#include <iostream>
#include <vector>
using namespace std;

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
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                swapped = true;
                swap(a[j], a[j + 1]);
            }
        }
        if (!swapped) break;
    }
}

void merge(vector<int>& a, int left, int mid, int right) {
    vector<int> L(a.begin() + left, a.begin() + mid + 1);
    vector<int> R(a.begin() + mid + 1, a.begin() + right + 1);
    int i = 0, j = 0;
    while(i < L.size() && j < R.size()){
        if (L[i] <= R[j]) a[left++] = L[i++];
        else a[left++] = R[j++];
    }

    while(i < L.size()) a[left++] = L[i++];
    while(j < R.size()) a[left++] = R[j++];
}

void mergeSort(vector<int>& a, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(a, left, mid);
        mergeSort(a, mid + 1, right);
        merge(a, left, mid, right);
    }
}

int partition(vector<int>& a, int left, int right) {
    int pivot = a[left + (right - left) / 2];
    int i = left - 1, j = right + 1;
    while (true) {
        do {
            i++;
        } while (a[i] < pivot);
        do {
            j--;
        } while (a[j] > pivot);
        if (i >= j) return j;
        swap(a[i], a[j]);
    }
}

void quickSort(vector<int>& a, int left, int right) {
    if (left < right) {
        int pos = partition(a, left, right);
        quickSort(a, left, pos);
        quickSort(a, pos + 1, right);
    }
}

void heapify(vector<int>& a, int n, int i) {
    int largest = i;
    int left = 2 * i + 1, right = 2 * i + 2;

    if (left < n && a[largest] < a[left]) largest = left;
    if (right < n && a[largest] < a[right]) largest = right;

    if (largest != i) {
        swap(a[largest], a[i]);
        heapify(a, n, largest);
    }
}

void heapSort(vector<int>& a) {
    int n = a.size();
    for (int i = n / 2 - 1; i >= 0; i--) heapify(a, n, i);
    for (int i = n - 1; i > 0; i--) {
        swap(a[0], a[i]);
        heapify(a, i, 0);
    }
}

void countingSortByDigit(vector<int>& a, int exp) {
    int n = a.size();
    vector<int> output(n);
    vector<int> count(10, 0);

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
    for (int i = 0; i < n; i++) a[i] = output[i];
}

void radixSort(vector<int>& a) {
    int n = a.size(), max_Val = -1e9;
    for (int i = 0; i < n; i++) max_Val = max(max_Val, a[i]); 
    for (int exp = 1; max_Val / exp > 0; exp *= 10) countingSortByDigit(a, exp);
}

void printArray(const vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n; i++) cout << a[i] << ' ';
    cout << endl;
}

int main() {
    vector<int> a = {9, 7, 5, 3, 1, 2, 4, 6, 8};
    quickSort(a, 0, a.size() - 1);
    printArray(a);

    return 0;
}