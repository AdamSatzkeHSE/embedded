// Sorting with a Lambda Comparator

#include <vector>
#include <iterator>
#include <algorithm>


int main() {
    // Express comparator inline instead of writing a separate function
    std::vector<int> readings = {4, 1, 3, 2};
    std::sort(readings.begin(), readings.end(), [](int a, int b) { return a > b; }); // descending order
}
