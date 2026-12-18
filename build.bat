@echo off
setlocal

if not exist build mkdir build

where cl >nul 2>nul
if not errorlevel 1 (
    cl /nologo /W4 /WX /O2 /I native tests\test_handle.c native\mem_handle.c native\mem_sys.c /Fe:build\test_handle.exe
    if errorlevel 1 exit /b 1
    build\test_handle.exe
    if errorlevel 1 exit /b 1
    cl /nologo /W4 /WX /O2 /I native tests\test_sys.c native\mem_sys.c /Fe:build\test_sys.exe
    if errorlevel 1 exit /b 1
    build\test_sys.exe
    if errorlevel 1 exit /b 1
    goto bend_tests
)

where gcc >nul 2>nul
if not errorlevel 1 (
    gcc -std=c11 -Wall -Wextra -Werror -O2 -I native tests\test_handle.c native\mem_handle.c native\mem_sys.c -o build\test_handle.exe
    if errorlevel 1 exit /b 1
    build\test_handle.exe
    if errorlevel 1 exit /b 1
    gcc -std=c11 -Wall -Wextra -Werror -O2 -I native tests\test_sys.c native\mem_sys.c -o build\test_sys.exe
    if errorlevel 1 exit /b 1
    build\test_sys.exe
    if errorlevel 1 exit /b 1
    goto bend_tests
)

where clang >nul 2>nul
if not errorlevel 1 (
    clang -std=c11 -Wall -Wextra -Werror -O2 -I native tests\test_handle.c native\mem_handle.c native\mem_sys.c -o build\test_handle.exe
    if errorlevel 1 exit /b 1
    build\test_handle.exe
    if errorlevel 1 exit /b 1
    clang -std=c11 -Wall -Wextra -Werror -O2 -I native tests\test_sys.c native\mem_sys.c -o build\test_sys.exe
    if errorlevel 1 exit /b 1
    build\test_sys.exe
    if errorlevel 1 exit /b 1
    goto bend_tests
)

exit /b 1

:bend_tests
where wsl >nul 2>nul
if errorlevel 1 exit /b 1

set "WSL_ROOT="
for /f "delims=" %%I in ('wsl wslpath -u "%CD%"') do set "WSL_ROOT=%%I"
if not defined WSL_ROOT exit /b 1

wsl bash -lc "set -e; cd '%WSL_ROOT%'; bend version; bend tests/test_math.bend; mkdir -p build; CC=$(command -v clang || command -v gcc); test -n \"$CC\"; for name in test_mem test_arena test_pool test_buffer; do bend tests/$name.bend -o build/$name.c; $CC -std=c11 -O2 -I native build/$name.c native/mem_handle.c native/mem_sys.c -lpthread -lm -o build/$name; ./build/$name; done"
exit /b %errorlevel%
