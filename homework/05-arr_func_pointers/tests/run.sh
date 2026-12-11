#!/usr/bin/env bash

cd "$(dirname "${BASH_SOURCE[0]}")" || exit 1

CXX_FLAGS=(-std=c++23 -Wall -Wextra)
EXE_PATH="./main"

echo "=== КОМПИЛЯЦИЯ ==="

# Компилируем через g++ (2>&1 объединяет ошибки в общий поток вывода)
if ! COMPILE_OUT=$(g++ "${CXX_FLAGS[@]}" "../src/main.cpp" -o "$EXE_PATH" 2>&1); then
    echo "=== ОШИБКА КОМПИЛЯЦИИ ==="
    echo $COMPILE_OUT
    exit 0
fi

for in_file in test*_in.txt; do
    # Если файлов по шаблону нет, шаблон не превратится в пустоту — прерываем цикл
    [[ -e "$in_file" ]] || break

    # Отрезаем '_int.txt' с конца и получаем 'testXX'
    base="${in_file%_in.txt}"
    out_file="${base}_out.txt"

    echo "=== ${base} ==="
    # Запускаем программу, перенаправляя потоки
    "$EXE_PATH" < "$in_file" > "$out_file"
    
    # Сразу сохраняем код возврата
    rc=$?
    # Дописываем код в конец файла
    echo "Exit code: $rc" >> "$out_file"

done
