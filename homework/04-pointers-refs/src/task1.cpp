#include <iostream>

int main() 
{
    int light, delta;

    std::cout << "Enter light delta: ";
    std::cin >> light >> delta;

    int& control = light;
    const int& display = light;
    std::cout << light << " " << display << "\n";

    control += delta;
    std::cout << light << " " << display << "\n";
}
