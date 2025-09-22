// Different cases of the using directive

#include <iostream>
#include <vector>
#include <map>

// A simple alias for a complex type
using IntVector = std::vector<int>;

// alias template - modern typedef
template<typename T>
using StringMap = std::map<std::string, T>;

int main() {
    IntVector nums = {1, 2, 3}; // same as std::vector<int>
    StringMap<double> scores;   // same as std::map<std::string, double>
    scores["Alice"] = 95.5;

    std::cout << "First num: " << nums[0] << "\n";
    std::cout << "Alice's sore: " << scores["Alice"] << "\n";
}