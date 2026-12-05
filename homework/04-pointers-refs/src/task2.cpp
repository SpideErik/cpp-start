#include <iostream>

void splitCharge(int total, int& first, int& second) 
{
    first = total / 2;
    second = total - first;
}

int main() 
{
    int total, first, second;

    std::cin >> total;

    splitCharge(total, first, second);

    std::cout << total << " " << first <<" " << second << "\n";
}
