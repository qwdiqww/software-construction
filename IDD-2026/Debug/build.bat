@echo off
chcp 1251 >nul
setlocal EnableExtensions
set "COMPILER=IDD-2026.exe"
set "STDLIB=staticLib.lib"
if "%~1"=="" (
    echo Необходмо указать входной файл
    pause
    exit /b 1
)
set "IN_FILE="
set "OUT_ASM="
set "EXTRA_ARGS="
:parse_args
if "%~1"=="" goto args_done
set "ARG=%~1"

if /I "%ARG:~0,4%"=="-in:" (
    set "IN_FILE=%ARG:~4%"
    shift
    goto parse_args
)

if /I "%ARG:~0,4%"=="-out:" (
    set "OUT_ASM=%ARG:~4%"
    shift
    goto parse_args
)
set "EXTRA_ARGS=%EXTRA_ARGS% %ARG%"
shift
goto parse_args
:args_done
if "%IN_FILE%"=="" (
    echo [ERROR] Не указан входной файл.
    pause
    exit /b 1
)
if "%OUT_ASM%"=="" (
    set "OUT_ASM=%IN_FILE%.asm"
)
for %%A in ("%OUT_ASM%") do (
    set "OBJ_FILE=%%~dpnA.obj"
    set "EXE_FILE=%%~dpnA.exe"
)
echo [1/4] Запуск компилятора...
"%COMPILER%" -in:"%IN_FILE%" -out:"%OUT_ASM%" %EXTRA_ARGS%
if errorlevel 1 (
    echo [ERROR] Ошибка компиляции!
    pause
    exit /b 1
)
if not exist "%OUT_ASM%" (
    echo [ERROR] Ассемблерный файл не создан!
    pause
    exit /b 1
)
echo.
echo [2/4] Ассемблирование MASM...
ml.exe /c /coff /Fo"%OBJ_FILE%" "%OUT_ASM%"
if errorlevel 1 (
    echo [ERROR] Ошибка MASM!
    pause
    exit /b 1
)
echo.
echo [3/4] Линковка...
if not exist "%STDLIB%" (
    echo [ERROR] Не найдена стандартная библиотека:
    echo   %STDLIB%
    pause
    exit /b 1
)
link.exe /SUBSYSTEM:CONSOLE /MACHINE:X86 /OUT:"%EXE_FILE%" "%OBJ_FILE%" "%STDLIB%" kernel32.lib ucrt.lib legacy_stdio_definitions.lib
if errorlevel 1 (
    echo [ERROR] Ошибка линковки!
    pause
    exit /b 1
)
if not exist "%EXE_FILE%" (
    echo [ERROR] Исполняемый файл не создан!
    pause
    exit /b 1
)
echo.
echo [4/4] Запуск программы...
echo ------------------------------------------
"%EXE_FILE%"
set "RESULT=%ERRORLEVEL%"
pause
exit /b %RESULT%