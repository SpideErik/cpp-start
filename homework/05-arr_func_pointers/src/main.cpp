#include <iostream>

// Раздел 2 (аналог map) ---------------------------------------------------

// Тип указателя на функцию которая преобразовывает элемент
using Operation = int (*)(int);


int increase(int x) 
{
    return x + 5;
}

int negate(int x) 
{
    return -x;
}

int absolute(int x) 
{
    return abs(x);
}


// Выбор операции по режиму
Operation selectOperation(int mode)
{
    // таблица операций, т.к. коды идут подряд можно обойтись без switch
    // таблица не меняется ее лучше описать как static const
    static const Operation op_table[]{increase, negate, absolute}; 

    // проверка номера
    if (mode >= 1 && mode <= 3) {
        return op_table[mode - 1]; // индекс это номер - 1;  
        // можно конечно написать как return *(op_table + mode - 1); но это не читается.
    }
    return nullptr;
}

// Преобразовывает все элементы
void transform(int* data, int n, Operation op)
{
    while(n--) { // т.к. n передается по значению, индекс нам не нужен я использую такой цикл.
        *data++ = op(*data); // вызывам калбек с данными по текущему указателю, 
                             // записывам по текущему указателю резулльтат и сразу переходим на следующий адрес
    }
}

// Раздел 3.1
// Тип указателя на функцию отбора
using Predicate = bool (*)(int);

bool isEven(int x)
{
    return x % 2 == 0;
}

bool isPositive(int x)
{
    return x > 0;
}

bool isNegative(int x)
{
    return x < 0;
}

// Выбирает условие по режиму (аналогично selectOperation)
Predicate selectPredicate(int mode)
{
    static const Predicate pred_table[]{isEven, isPositive, isNegative};
    if (mode >= 1 && mode <= 3) {
        return pred_table[mode - 1];
    }
    return nullptr;
}


// Считает элементы удовлетворяющие условию
int count(const int* data, int n, Predicate pred)
{
    int cnt{0};
    while(n--) {
        cnt += pred(*data++); // т.к. true это 1 false 0, поссчитаем количество true
    }
    return cnt;
}

void statistics(const int* data, int n, int& sum, int& minimum, int& maximum)
{
    sum = 0;
    minimum = data[0];
    maximum = data[0];
    
    while(n--) { // т.к. n передается по значению, индекс нам не нужен я использую такой цикл.
        if (*data < minimum) {
            minimum = *data;
        }
        if (*data > maximum) {
            maximum = *data;
        }
        sum += *data++; // теперь можно прибавить теущий элемент к сумме и сразу перейти к следующему
    }
}

void show(const int* data, int n)
{
    while(n--) {
        std::cout << *data++;
        if (n) {
            std::cout << " ";
        }  
    }
    std::cout << "\n";
}

void swapValues(int& a, int& b)
{
    int tmp{a};
    a = b;
    b = tmp;
}

int main()
{
    int data[20]{};
    int n;
    std::cin >> n;
    for(unsigned i = 0; i < n; ++i) {
        std::cin >> data[i];
    }

    int q;
    std::cin >> q;
    for(unsigned i = 0; i < q; ++i) {
        int cmd;
        std::cin >> cmd;
        switch (cmd) {
            case 1:
            {  // что бы не было конфликтов переменных я использую {}
                int pos, value;
                std::cin >> pos >> value;
                if (pos >=1 && pos <= n) {
                    data[pos-1] = value;
                    std::cout << "OK\n";
                } else {
                    std::cout << "Invalid\n";
                }
                break;
            }
            case 2:
            {
                int mode;
                std::cin >> mode;
                Operation op{selectOperation(mode)};
                if (op) {
                    transform(data, n, op);
                    show(data, n);
                } else {
                    std::cout << "Invalid\n";
                }
                break;
            }
            case 3:
            {
                int mode;
                std::cin >> mode;
                Predicate pred{selectPredicate(mode)};
                if (pred) {
                    std::cout << count(data, n, pred) << "\n";
                } else {
                    std::cout << "Invalid\n";
                }
                break;
            }
            case 4:
            {
                int sum, minimum, maximum;
                statistics(data, n, sum, minimum, maximum);
                std::cout << sum << " " << minimum << " " << maximum << "\n";
                break;
            }
            case 5:
                show(data, n);
                break;
            case 6:
            {
                int pos1, pos2;
                std::cin >> pos1 >> pos2;
                if (pos1 >=1 && pos1 <= n && pos2 >=1 && pos2 <= n) {
                    swapValues(data[pos1 - 1], data[pos2 - 1]);
                    std::cout << "OK\n";
                } else {
                    std::cout << "Invalid\n";
                }
                break;
            }
            default:
                std::cout << "Invalid\n";
        }
    }
}
