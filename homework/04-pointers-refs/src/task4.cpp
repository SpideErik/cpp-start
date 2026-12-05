#include <iostream>

int main() 
{
    int a, b, delta;
    std::cin >> a >> b >> delta;
    
    const int limit = 100;

    const int* reader = &a;           // чтение, смена адреса
    int* const fixed = &a;            // запись, адрес фиксирован
    const int* const locked = &limit; // только чтение

    *fixed += delta;
    std::cout << *reader << " " << *locked << "\n";

    reader = &b;
    std::cout << *reader << " " << *fixed << "\n";
}
