#include <iostream>

int main() 
{
    int readings[5]{};
    for (auto& x : readings) {
        std::cin >> x;
    }

    int delta;
    std::cin >> delta;

    for (auto& x : readings) {
        x += delta;
    }

    int sum{0};
    for (const auto& x : readings) {
        sum += x;
        std::cout << x << " ";
    }
    std::cout << "\n" << sum << "\n";
}
