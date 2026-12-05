#include <iostream>

int main() 
{
    int energy, delta;

    std::cout << "Enter energy delta: ";
    std::cin >> energy >> delta;

    int& service = energy;
    const int& display = energy;

    service += delta;
    std::cout << energy << " " << display << "\n";
}
