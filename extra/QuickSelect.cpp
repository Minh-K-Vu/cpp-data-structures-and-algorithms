#include <utility>
#include <vector>

int partition(std::vector<int>& numbers, int low, int high) {
    int i = low;
    int j = low;
    int pivot = high;
    while (j < pivot){
        if (numbers[j] < numbers[pivot]){
            int temp = numbers[i];
            numbers[i] = numbers[j];
            numbers[j] = temp;
            i++;
        } 
        j++;
    }
    int temp = numbers[i];
    numbers[i] = numbers[pivot];
    numbers[pivot] = temp;
    return i;
}

int quickSelect(std::vector<int>& numbers, int k) {
    int target = k - 1;
    int low = 0;
    int high = numbers.size() - 1;
    while (low < high) {
        int pivotIndex = partition(numbers, low, high);
        if (pivotIndex == target) {
            return numbers[pivotIndex];
        }
        if (pivotIndex > target) {
            low = pivotIndex + 1;
        } else {
            high = pivotIndex - 1;
        }
    }
    return numbers[low];
}