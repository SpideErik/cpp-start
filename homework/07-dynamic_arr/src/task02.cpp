#include <iostream>
#include <vector>

int main()
{
    int n;
    std::cin >> n;

    std::vector<int> arr;
    for(unsigned i = 0; i < n; ++i) {
        int tmp;
        std::cin >> tmp;
        arr.push_back(tmp);
    }

    for(auto it = arr.begin(); it < arr.end(); ++it) {
        if (*it < 0) {
            *it = 0;
        }
    }

    int sum = 0;
    for(auto it = arr.cbegin(); it < arr.cend(); ++it) {
        sum += *it;
    }

    if (arr.empty()) {
        std::cout << "EMPTY";
    } else {
        for(auto it = arr.cbegin(); it < arr.cend(); ++it) {
            std::cout << *it << " ";
        }
    }

    std::cout << "\n" << sum << "\n";
}
