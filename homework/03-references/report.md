# Практика. Ссылки в C++

## 1. Дисплей заряда

Робот хранит уровень заряда в переменной energy. Сервисное меню меняет заряд,
дисплей показывает его через константную ссылку.

1) Считайте целые числа energy и delta (от -100 до 100).

2) Создайте ссылку int& service = energy; и константную ссылку const int& display =
energy;.

3) Прибавьте delta через service. Выведите energy и display через пробел.

```cpp
// in: 40 15
#include <iostream>

int main() 
{
    int energy, delta;

    std::cout << "Enter energy delta: ";
    std::cin >> energy >> delta;

    int& service = energy;
    const int& display = energy;

    service += delta;
    std::cout << energy << " " << display << "\n";
}

```

```output
=== Ввод: 40 15 ===
Enter energy delta: 40 15
55 55
```

Через service изменяется energy. Дисплей показывает обновлённое значение.

# 2. Копия в функции

Допишите функцию increase. Она увеличивает параметр на 10 и печатает его.
Исследуйте, что происходит с исходным числом.

void increase(int x) {
    // Увеличьте x на 10 и выведите x.
}

1) В main считайте целое a (от -100 до 100), создайте int& alias = a.

2) Вызовите increase(alias), затем выведите a на новой строке.

```cpp
// in: 7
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
```

```output
=== Ввод: 7 ===
a (from -100 to 100): 7
17
7
```

3) Запустите программу. Измените тип параметра на int& и повторите запуск с тем же
вводом.

```cpp
// in: 7
#include <iostream>

void increase(int &x)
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
```

```output
=== Ввод: 7 ===
a (from -100 to 100): 7
17
17
```

> После изменения сигнатуры на int& ожидаются строки 17 и 17. Объясните оба результата.

В первом варианте параметр передается по значению, т.е. функция рвботает с копией параметра, и изменяет именно копию.

Во втором варианте параметр передается по сслыке т.е. в функцию передается ссылка на оригинальное значение, поэтому оригинальная переменная тоже меняется.

## 3. Обмен батареями

У двух роботов батареи с разным зарядом. Требуется обменять значения переменных left и right через одну функцию.

1) В main считайте left и right (целые от 0 до 100).

2) Реализуйте exchange. Сохраните исходное a во временной переменной,  присвойте a значение b, затем b сохранённое число.

3) Вызовите exchange(left, right) и выведите left и right через пробел. Используйте собственную функцию обмена.

Ввод 25 80 → 80 25

Дополнительная проверка: 50 50 → 50 50.

```cpp
// in: 25 80
// in: 50 50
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
```

```output
=== Ввод: 25 80 ===
Enter left right: 25 80
80 25

=== Ввод: 50 50 ===
Enter left right: 50 50
50 50
```

4. Две величины за один вызов

На складе есть запас коробок. Их укладывают на поддоны одинаковой вместимости.
Нужно вычислить количество полных поддонов и остаток коробок за один вызов
функции.

1) Считайте boxes (0–1000) и capacity (1–100). Создайте переменные full и rest со
значением 0.

2) В split запишите в full результат целочисленного деления boxes / capacity, а в rest
остаток boxes % capacity.

3) В main вызовите split(boxes, capacity, full, rest). Выведите full и rest через пробел.

Проверка: 47 6 → 7 5; 24 6 → 4 0; 0 6 → 0 0.

```cpp
// in: 47 6
// in: 24 6
// in: 0 6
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

```

```output
=== Ввод: 47 6 ===
Enter boxes capacity: 47 6
7 5

=== Ввод: 24 6 ===
Enter boxes capacity: 24 6
4 0

=== Ввод: 0 6 ===
Enter boxes capacity: 0 6
0 0
```


> какие параметры функции split получают копии значений?

boxes и capacity передаются по значению т.е. копии.

> Какие параметры изменяют переменные из main?

full и rest передаются по ссылке т.е. изменяться и в main.


### 5. Калибровка датчиков

Выполняйте, если уже изучали одномерные массивы. Пять датчиков требуют
одинаковой поправки. Измените элементы через ссылки в цикле for.

1) Заполните массив пятью целыми числами от -100 до 100. Затем считайте delta (от -20
до 20).

2) Используйте for (auto& x : readings) и прибавьте delta к x.

3) Через for (const auto& x : readings) выведите изменённые значения и подсчитайте
их сумму. Выведите сумму на второй строке.

Проверка: 2 4 6 8 10 3 → 5 7 9 11 13 45

Проверьте также отрицательную поправку: 1 1 1 1 1 -2 → пять чисел -1, сумма -5.

```cpp
// in: 2 4 6 8 10 3
// in: 1 1 1 1 1 -2
#include <iostream>

int main() 
{
    int readings[5]{};
    for (auto& x : readings) {
        std::cin >> x;
    }

    int delta;
    std::cin >> delta;

    for (auto& x : readings) {
        x += delta;
    }

    int sum{0};
    for (const auto& x : readings) {
        sum += x;
        std::cout << x << " ";
    }
    std::cout << "\n" << sum << "\n";
}
```

```output
=== Ввод: 2 4 6 8 10 3 ===
2 4 6 8 10 3
5 7 9 11 13 
45

=== Ввод: 1 1 1 1 1 -2 ===
1 1 1 1 1 -2
-1 -1 -1 -1 -1 
-5
```

## 6. Исправьте тип параметра

Программа должна увеличить значение double на 0.5. В исходнике допущена ошибка
компиляции. Исправьте тип ссылочного параметра, сохраните вызов функции и
изменение value.

```
#include <iostream>

void adjust(int& x) {
    x += 0.5;
}

int main() {
    double value = 2.5;
    adjust(value);
    std::cout << value << '\n';
}
```

```cpp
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
```

```output
3
```

> Ожидаемый вывод: 3. Объясните, почему ссылка int& не может связаться с переменной double в данном вызове.

В C++ есть неявные преобразования типов и double может превратится в int если параметр передается по значению, но если по ссылке происходит ошибка потому что в памяти лежит именно double а ссылка указывает на int

Такой механизм (использование ссылок) может использоваться как защита от логических ошибок потому что не будут работать неявные преобразования типов.
