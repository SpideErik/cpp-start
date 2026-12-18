#include <iostream>
int main() {
    int* data = new int[3]{4, 6, 8};
    int total = 0;
    for (int i = 0; i < 3; ++i) // индекс на 1 меньше чем номер элемента, поэтому максимальный индекс < длины
        total += data[i];
    // delete data;  удалять данные пока нельзя потому что они нужны для печати!
    std::cout << data[0] << ' ' << total << '\n';
    delete data; // а теперь больше не нужны можно удалять
    data = nullptr; // хорошо бы обнулять указатели после удаления
}
