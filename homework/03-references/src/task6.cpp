#include <iostream>

void adjust(double& x) 
{
    x += 0.5;
}

int main() 
{
    double value = 2.5;
    adjust(value);
    std::cout << value << '\n';
}
