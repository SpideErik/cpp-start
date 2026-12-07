#!/usr/bin/env bash

SRC_PATH="$1"
EXE_PATH="$2"

# На случай, если расширение передаст путь без .cpp
if [[ ! -f "$SRC_PATH" && -f "${SRC_PATH}.cpp" ]]; then
    SRC_PATH="${SRC_PATH}.cpp"
fi

# Гарантированное удаление временных файлов при любом выходе из скрипта (аналог finally)
cleanup() {
    rm -f "$EXE_PATH" "$SRC_PATH"
}
trap cleanup EXIT

# Собираем команду компиляции с принудительным включением cin_tee.hpp, если он есть
CXX_FLAGS=(-std=c++23 -Wall -Wextra)
if [[ -n "$TOOLS_DIR" && -f "$TOOLS_DIR/cin_tee.hpp" ]]; then
    CXX_FLAGS+=(-include "$TOOLS_DIR/cin_tee.hpp")
fi

# Компилируем через g++ (2>&1 объединяет ошибки в общий поток вывода)
if ! COMPILE_OUT=$(g++ "${CXX_FLAGS[@]}" "$SRC_PATH" -o "$EXE_PATH" 2>&1); then
    echo "=== ОШИБКА КОМПИЛЯЦИИ ==="
    # Заменяем длинный путь к временному файлу на аккуратное "temp.cpp"
    echo "${COMPILE_OUT//$SRC_PATH/temp.cpp}"
    exit 0
fi

# Ищем все строки вида "// in: ..."
mapfile -t TESTS < <(grep -E '^//[[:space:]]*in:[[:space:]]*' "$SRC_PATH")

if [[ ${#TESTS[@]} -gt 0 ]]; then
    for line in "${TESTS[@]}"; do
        # Отрезаем префикс "// in:" с пробелами
        input_data=$(echo "$line" | sed -E 's|^//[[:space:]]*in:[[:space:]]*||')
        echo "=== Ввод: $input_data ==="
        # printf '%b' разворачивает \n в реальные переносы строк
        printf '%b\n' "$input_data" | "$EXE_PATH"
        echo ""
    done
else
    # Если тестов // in: нет, запускаем программу один раз
    "$EXE_PATH"
fi
