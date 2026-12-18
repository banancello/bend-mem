@echo off
setlocal

if not exist build mkdir build

where cl >nul 2>nul
if %errorlevel% == 0 (
    cl /nologo /W4 /WX /O2 /c /Fo:build\mem_sys.obj native\mem_sys.c
    exit /b %errorlevel%
)

where gcc >nul 2>nul
if %errorlevel% == 0 (
    gcc -std=c11 -Wall -Wextra -Werror -O2 -c -o build\mem_sys.o native\mem_sys.c
    exit /b %errorlevel%
)

exit /b 1
