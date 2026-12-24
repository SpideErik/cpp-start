## 1. Запишите три строки вывода. Объясните, почему меняется base, как find и substr выделяют имя файла и что проверяют == и ends_with().


```cpp
#include <iostream>
#include <string>
int main() {
    std::string name = "gift_12.txt";
    auto dot = name.find('.');
    std::string base = name.substr(0, dot);
    base.append("_ok");
    std::cout << base << '\n';
    std::cout << name.size() << ' ' << (base == name) << '\n';
    std::cout << name.ends_with(".txt") << '\n';
}
```

```output
gift_12_ok
11 0
1
```


* первый вывод имя файла до точки дополненное _ok
* второй вывод 11 (полная длина имени файла), после пробела выведется 0 (false).
* третий вывод 1 (true)

> почему меняется base

так в коде явно указано при инициализации взять подстроку, потом к ней добавить

> что проверяют == и ends_with().

== проверяет длину и все символы,  ends_with() только конец строки



## 2. Праздничная скидка
Вводится одна строка длиной до 80 символов в формате название=цена. Название — непустой
текст из латиницы и пробелов; цена — целое 10–9999. Если знак = присутствует, обе части
гарантированно корректны. Если его нет, выведите INVALID.

Дополните код: считайте строку целиком; найдите = через find и проверьте npos; извлеките цену
через substr и stoi; уменьшите цену на 10. Через replace замените прежнюю цену строкой,
полученной через to_string. Вставьте в начало "[SALE] " через insert. Выведите обновлённую
запись.

```cpp
// in: Snow globe=120
#include <iostream>
#include <string>
int main() {
    std::string text;
    std::getline(std::cin, text);
    // TODO: найти разделитель и проверить его наличие.
    size_t pos = text.find("=");
    if (pos == std::string::npos) {
        std::cout << "INVALID\n";
    } else {
        // TODO: извлечь цену, уменьшить её на 10.
        int price = std::stoi(text.substr(pos+1)) - 10;
        // TODO: заменить цену и добавить префикс.
        text.replace(pos+1, text.length(), std::to_string(price));
        text = "[SALE] " + text;
        std::cout << text << '\n';
    } 
}
```

```output
=== Ввод: Snow globe=120 ===
Snow globe=120
[SALE] Snow globe=110
```

## 3. Код подарка

Программа должна вывести часть строки после первого двоеточия. Если двоеточия нет, вывести
MISSING. Если часть после двоеточия пустая, вывести пустую строку. Вводится одна строка из
латиницы, цифр, пробелов, дефисов и двоеточий длиной до 80 символов.
В коде две ошибки: найдите и исправьте их до запуска. Сохраните возвращаемый тип
std::string_view, объясните обе ошибки в комментарии и обеспечьте действительность исходной
строки до вывода.

```cpp
// in: GIFT:AB-17
// in: GIFT

#include <iostream>
#include <string>
#include <string_view>

std::string_view getCode(std::string text) {
    std::string_view view = text;
    auto pos = view.find(':');
    // если подстрока не найдена, то возвращается индекс за пределами строки и нельзя делать substr будет исключение
    if (pos == std::string::npos) 
        // вернем пустой вид если нет :
        return {};
    return view.substr(pos + 1);
}
int main() {
    std::string line;
    std::getline(std::cin, line);
    // сразу вывести не получится, надо проверить на пустоту
    std::string_view s = getCode(line);
    if (s.empty()) {
        std::cout << "MISSING\n";
    } else {
        std::cout << s << '\n';
    }
}
```

```output
=== Ввод: GIFT:AB-17 ===
GIFT:AB-17
AB-17

=== Ввод: GIFT ===
GIFT
MISSING
```
