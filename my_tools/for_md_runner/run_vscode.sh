# Находим корень git-репозитория (если вне git — берем текущую папку)
repo_root=$(git rev-parse --show-toplevel 2>/dev/null || pwd)

# Экспортируем переменную, чтобы VS Code и его дочерние процессы её видели
export TOOLS_DIR="$repo_root/my_tools/for_md_runner"

# Скопируем настройки для Markdown Code Block Runner
mkdir -p .vscode && cp -n "$TOOLS_DIR/settings_linux.json" .vscode/settings.json

# setsid -f code "${@:-.}" >/dev/null 2>&1
code .
