#include <iostream>

int main()
{
    int n;
    std::cin >> n;

    int *arr = new int[n]; // инициализацию ставить не буду потому что массив будет вводится целиком
    for(unsigned i = 0; i < n; ++i) {
        std::cin >> arr[i];
    }

    int min = arr[0];
    int positive = 0;

    for(unsigned i = 0; i < n; ++i) {
        if (arr[i] < min) {
            min = arr[i];
        }
        positive += arr[i] > 0;
        // if (arr[i] > 0) {
        //     ++positive;
        // }
    }

    // данные больше не нужны можно удалять
    delete arr;
    arr = nullptr;

    std::cout << min << " " << positive << "\n";
}
