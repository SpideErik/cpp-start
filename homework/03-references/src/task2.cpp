#include <iostream>

void increase(int x)
{
    // Увеличьте x на 10 и выведите x.
    x += 10;
    std::cout << x << "\n";
}

int main() 
{
    int a;

    std::cout << "a (from -100 to 100): ";
    std::cin >> a;

    int& alias = a;
    increase(alias);
    std::cout << a << "\n";
}
