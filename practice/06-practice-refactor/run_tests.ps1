$tests = @(
	"30 0",
	"30 1 2 2 4 3 4 0",
	"59 10 5000 1",
	"60 2 0",
	"84 4 0",
	"85 4 0",
	"-1 101",
	"abc",
	"40 abc",
	"40 9 -2 1 0",
	"40 1 1 1 1 1 1 1 1"
)

$appPath = Join-Path $PSScriptRoot "build\Debug\app.exe"
foreach ($test in $tests) {
    Write-Output "`n----- Входные данные: $test -----"
    $test | & $appPath
    Write-Output "`nExit code: $LASTEXITCODE"
    Write-Output "--------------------"
}
