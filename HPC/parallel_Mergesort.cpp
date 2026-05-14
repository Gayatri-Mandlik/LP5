
#include <omp.h>
#include <iostream>
#include <vector>
#include <chrono>

using namespace std;
using namespace std::chrono;

void displayArray(string message, vector<int>& nums)
{
    cout << "\t" << message << ": [";

    for (int i = 0; i < nums.size(); i++)
    {
        cout << nums[i];

        if (i != nums.size() - 1)
            cout << ", ";
    }

    cout << "]" << endl;
}

void merge(vector<int>& nums, int leftStart, int leftEnd,
           int rightStart, int rightEnd)
{
    int n = (rightEnd - leftStart) + 1;

    vector<int> tempArray(n);

    int t = 0;
    int l = leftStart;
    int r = rightStart;

    while (l <= leftEnd && r <= rightEnd)
    {
        if (nums[l] <= nums[r])
            tempArray[t++] = nums[l++];
        else
            tempArray[t++] = nums[r++];
    }

    while (l <= leftEnd)
        tempArray[t++] = nums[l++];

    while (r <= rightEnd)
        tempArray[t++] = nums[r++];

    for (int i = 0; i < n; i++)
        nums[leftStart + i] = tempArray[i];
}

void mergeSort(vector<int>& nums, int start, int end)
{
    if (start < end)
    {
        int mid = (start + end) / 2;

#pragma omp parallel sections num_threads(2)
        {
#pragma omp section
            mergeSort(nums, start, mid);

#pragma omp section
            mergeSort(nums, mid + 1, end);
        }

        merge(nums, start, mid, mid + 1, end);
    }
}

int main()
{
    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> nums(n);

    cout << "Enter " << n << " elements:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> nums[i];
    }

    cout << "\nMerge Sort:" << endl;

    displayArray("Before", nums);

    auto start_merge = high_resolution_clock::now();

    mergeSort(nums, 0, n - 1);

    auto end_merge = high_resolution_clock::now();

    displayArray("After", nums);

    auto duration_merge =
        duration_cast<microseconds>(end_merge - start_merge);

    cout << "\nExecution time for Merge Sort: "
         << duration_merge.count()
         << " microseconds" << endl;

    return 0;
}