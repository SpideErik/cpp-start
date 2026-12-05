call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" > nul

:: Находим корень Git-репозитория (если запущено вне git-папки, берем текущую директорию)
for /f "delims=" %%i in ('git rev-parse --show-toplevel 2^>nul') do set "REPO_ROOT=%%i"
if not defined REPO_ROOT set "REPO_ROOT=%CD%"

set "TOOLS_DIR=%REPO_ROOT%\my_tools\for_md_runner"

:: Скопируем настройки для Markdown Code Block Runner
if not exist ".vscode" mkdir ".vscode"
if not exist ".vscode\settings.json" copy "%TOOLS_DIR%\settings.json" ".vscode\settings.json"

:: Устанавливаем флаги компиляции по умолчанию для всех вызовов cl.exe
set CL=/nologo /EHsc /std:c++latest /utf-8 /W4 /FI"%TOOLS_DIR%\cin_tee.hpp"

:: Запускаем VS Code в фоне без привязки к окну консоли 
start "" code .
