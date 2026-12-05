#include <iostream>

void exchange(int& a, int& b) 
{
    // Выполните обмен значениями.
    int tmp = a;
    a = b;
    b = tmp;
}

int main() 
{
    int left, right;

    std::cout << "Enter left right: ";
    std::cin >> left >> right;
    
    exchange(left, right);

    std::cout << left <<" "<< right << "\n";
}
