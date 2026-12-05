#include <iostream>

int main() 
{
    int readings[5]{};
    for(auto &val : readings) {
        std::cin >> val;
    }

    int pos, value;
    std::cin >> pos >> value;

    int* p = readings;
    if (pos > 0 && pos < 6) {
        p = &readings[pos - 1];
        *p = value;
    } else {
        std::cout << "Invalid\n";    
    }

    for(int i = 0; i < 5; ++i) {
        std::cout << readings[i] << " ";
    }
    std::cout << "\n";
}
