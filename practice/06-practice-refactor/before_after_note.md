# Отчет о refactoring

## Что было в refactoring

| Запах кода | Где находился в greenhouse\_legacy.cp p | Как устранён | Чем доказано сохранение поведения |
| --- | --- | --- | --- |
| Скрытое состояние | В начале файла</BR>int g_moisture{0};</BR>bool g_valveOpen{false};</BR>int g_operations{0};</BR>int g_waterUsed{0}; | Локальные переменные функции </BR>runController | Полная проверка тестами и сравнение результатов вывода |
| Дублирование вывода | Для каждой команды был свой вывод | Вывод через функции</BR>printActionError, printActionResult, printTelemetry | Сравнение stdout до и после |
| Длинная main | 98 строк | Выделены функции</BR>isValidMoisture, isKnownAction, validateAction, nextValveState, nextMoisture, nextWaterUsed, printActionError, printActionResult, printTelemetry, runController | Сборка без предупреждений + тесты |
| Магические числа | 0, 100, 60, 85, 20, 5, 8, 0, 1, 2, 3, 4 | enum class Action, enum class ValveState, enum class ActionError, enum class ExitCode, namespace limits | Прямые граничные тесты |

## Новый исзодный код

[greenhouse_legacy.cpp](task1/greenhouse_legacy.cpp)

## Тестирование

Скриптом: [run_tests.ps1](run_tests.ps1)

Все сценарии из задания 

Плюс Прямые проверки чистых функций при помощи assert

Вывод исходной программы

```

----- Входные данные: 30 0 -----
Moisture: Action 0/1/2/3/4: Operations: 0
Total water: 0 L

Exit code: 0
--------------------

----- Входные данные: 30 1 2 2 4 3 4 0 -----
Moisture: Action 0/1/2/3/4: Status
Valve open: false
Moisture: 30%
Water used: 0 L
Action 0/1/2/3/4: Valve opened
Valve open: true
Moisture: 30%
Water used: 0 L
Action 0/1/2/3/4: Open denied
Action 0/1/2/3/4: Pulse denied
Action 0/1/2/3/4: Valve closed
Valve open: false
Moisture: 30%
Water used: 0 L
Action 0/1/2/3/4: Pulse completed
Valve open: false
Moisture: 50%
Water used: 5 L
Action 0/1/2/3/4: Operations: 4
Total water: 5 L

Exit code: 0
--------------------

----- Входные данные: 59 10 5000 1 -----
Moisture: Action 0/1/2/3/4: Unknown action
Action 0/1/2/3/4: Unknown action
Action 0/1/2/3/4: Status
Valve open: false
Moisture: 59%
Water used: 0 L
Action 0/1/2/3/4: Input error

Exit code: 1
--------------------

----- Входные данные: 60 2 0 -----
Moisture: Action 0/1/2/3/4: Open denied
Action 0/1/2/3/4: Operations: 0
Total water: 0 L

Exit code: 0
--------------------

----- Входные данные: 84 4 0 -----
Moisture: Action 0/1/2/3/4: Pulse completed
Valve open: false
Moisture: 100%
Water used: 5 L
Action 0/1/2/3/4: Operations: 1
Total water: 5 L

Exit code: 0
--------------------

----- Входные данные: 85 4 0 -----
Moisture: Action 0/1/2/3/4: Pulse denied
Action 0/1/2/3/4: Operations: 0
Total water: 0 L

Exit code: 0
--------------------

----- Входные данные: -1 101 -----
Moisture: Invalid moisture

Exit code: 2
--------------------

----- Входные данные: abc -----
Moisture: Input error

Exit code: 1
--------------------

----- Входные данные: 40 abc -----
Moisture: Action 0/1/2/3/4: Input error

Exit code: 1
--------------------

----- Входные данные: 40 9 -2 1 0 -----
Moisture: Action 0/1/2/3/4: Unknown action
Action 0/1/2/3/4: Unknown action
Action 0/1/2/3/4: Status
Valve open: false
Moisture: 40%
Water used: 0 L
Action 0/1/2/3/4: Operations: 1
Total water: 0 L

Exit code: 0
--------------------

----- Входные данные: 40 1 1 1 1 1 1 1 1 -----
Moisture: Action 0/1/2/3/4: Status
Valve open: false
Moisture: 40%
Water used: 0 L
Action 0/1/2/3/4: Status
Valve open: false
Moisture: 40%
Water used: 0 L
Action 0/1/2/3/4: Status
Valve open: false
Moisture: 40%
Water used: 0 L
Action 0/1/2/3/4: Status
Valve open: false
Moisture: 40%
Water used: 0 L
Action 0/1/2/3/4: Status
Valve open: false
Moisture: 40%
Water used: 0 L
Action 0/1/2/3/4: Status
Valve open: false
Moisture: 40%
Water used: 0 L
Action 0/1/2/3/4: Status
Valve open: false
Moisture: 40%
Water used: 0 L
Action 0/1/2/3/4: Status
Valve open: false
Moisture: 40%
Water used: 0 L
Operations: 8
Total water: 0 L

Exit code: 0
--------------------
```

Проверялся перед каждым комитом, все совпало полностью

