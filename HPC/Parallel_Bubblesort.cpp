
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

void bubbleSort(vector<int>& nums, int length)
{
    for (int i = 0; i < length; i++)
    {
        int start = i % 2;

#pragma omp parallel for
        for (int j = start; j < length - 1; j += 2)
        {
            if (nums[j] > nums[j + 1])
            {
                int temp = nums[j];
                nums[j] = nums[j + 1];
                nums[j + 1] = temp;
            }
        }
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

    cout << "\nBubble Sort:" << endl;

    displayArray("Before", nums);

    auto start_bubble = high_resolution_clock::now();

    bubbleSort(nums, n);

    auto end_bubble = high_resolution_clock::now();

    displayArray("After", nums);

    auto duration_bubble =
        duration_cast<microseconds>(end_bubble - start_bubble);

    cout << "\nExecution time for Bubble Sort: "
         << duration_bubble.count()
         << " microseconds" << endl;

    return 0;
}