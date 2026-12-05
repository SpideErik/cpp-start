#include <iostream>

int main() 
{
    int data[5]{};
    for(auto &val : data) {
        std::cin >> val;
    }

    int delta;
    std::cin >> delta;

    for (auto& x : data) {
        x += delta;
    }

    for (auto val : data) {
        std::cout << val << " ";
    }
    std::cout << "\n";
    
    int sum = 0;
    int maximum = data[0];
    for (int i = 0; i < 5; ++i) {
        const int* p = &data[i];
        // Используйте *p для расчёта.
        sum += *p;
        if (*p > maximum) {
            maximum = *p;
        }
    }
    std::cout << sum << " " << maximum << "\n";
}
