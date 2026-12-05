#include <iostream>

void split(int boxes, int capacity, int& full, int& rest) 
{
    // Вычислите full и rest.
    full = boxes / capacity;
    rest = boxes % capacity;
}

int main() 
{
    int boxes, capacity;

    std::cout << "Enter boxes capacity: ";
    std::cin >> boxes >> capacity;
    
    int full{0};
    int rest{0};
    split(boxes, capacity, full, rest);

    std::cout << full <<" "<< rest << "\n";

}
