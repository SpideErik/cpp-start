param(
    [string]$SrcPath,
    [string]$ExePath
)

# Настраиваем UTF-8 для корректного вывода кириллицы в .md
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
[Console]::InputEncoding  = [System.Text.Encoding]::UTF8

# На случай, если расширение передаст путь без .cpp
if (-not (Test-Path $SrcPath) -and (Test-Path "$SrcPath.cpp")) {
    $SrcPath = "$SrcPath.cpp"
}

$ObjPath = [System.IO.Path]::ChangeExtension($ExePath, ".obj")

try {
    # Компилируем через cl.exe
    $compileOut = & cl.exe "$SrcPath" /Fe:"$ExePath" /Fo:"$ObjPath" 2>&1

    if ($LASTEXITCODE -ne 0) {
        Write-Host "=== ОШИБКА КОМПИЛЯЦИИ ===" -ForegroundColor Red
        $escapedPath = [regex]::Escape($SrcPath)
        $compileOut | ForEach-Object {
            $_.ToString() -replace $escapedPath, "Строка"
        }
        return
    }

    # Запускаем тесты, если скомпилировалось
    # Ищем все строки вида "// in: ..."
    $tests = Get-Content -Encoding UTF8 $SrcPath | Where-Object { $_ -match '^//\s*in:\s*(.*)' }

    if ($tests) {
        foreach ($line in $tests) {
            if ($line -match '^//\s*in:\s*(.*)') {
                $inputData = $matches[1]
                Write-Output "=== Ввод: $inputData ==="
                # Превращаем \n в реальные переносы строк и передаем в stdin программы
                ($inputData -replace '\\n', "`n") | & $ExePath
                Write-Output ""
            }
        }
    } else {
        # Если комментариев "// in:" нет, просто запускаем программу один раз
        & $ExePath
    }
}
finally {
    # Удаляем временные файлы (если они существуют)
    Remove-Item -Path $ExePath, $ObjPath, $SrcPath -Force -ErrorAction SilentlyContinue
}
