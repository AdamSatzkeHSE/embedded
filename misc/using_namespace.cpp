#include <iostream>
#include <filesystem>

// make a shorter alias
namespace fs = std::filesystem;

// import specific names from a namespace
using std::cout;
using std::endl;

int main() {
    fs::path p = "/tmp";
    std::cout << "Path: " << p << "\n";
    cout << "This is the same: " << p << endl;
}

