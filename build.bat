@echo off
setlocal

if not exist build mkdir build

where bend >nul 2>nul
if errorlevel 1 exit /b 1

where clang >nul 2>nul
if not errorlevel 1 (
    set "CC=clang"
    goto compiler_ready
)

where gcc >nul 2>nul
if not errorlevel 1 (
    set "CC=gcc"
    goto compiler_ready
)

exit /b 1

:compiler_ready
%CC% -std=c11 -Wall -Wextra -Werror -O2 -I native -c native\mem_sys.c -o build\mem_sys.o
if errorlevel 1 exit /b 1

%CC% -std=c11 -Wall -Wextra -Werror -O2 -I native -c native\mem_handle.c -o build\mem_handle.o
if errorlevel 1 exit /b 1

%CC% -std=c11 -Wall -Wextra -Werror -O2 -I native tests\test_handle.c build\mem_handle.o build\mem_sys.o -o build\test_handle.exe
if errorlevel 1 exit /b 1
build\test_handle.exe
if errorlevel 1 exit /b 1

%CC% -std=c11 -Wall -Wextra -Werror -O2 -I native tests\test_sys.c build\mem_sys.o -o build\test_sys.exe
if errorlevel 1 exit /b 1
build\test_sys.exe
if errorlevel 1 exit /b 1

bend tests\test_math.bend
if errorlevel 1 exit /b 1

call :run_bend_test test_mem
if errorlevel 1 exit /b 1
call :run_bend_test test_arena
if errorlevel 1 exit /b 1
call :run_bend_test test_pool
if errorlevel 1 exit /b 1
call :run_bend_test test_buffer
if errorlevel 1 exit /b 1

exit /b 0

:run_bend_test
bend tests\%1.bend -o build\%1.c
if errorlevel 1 exit /b 1
%CC% -std=c11 -O2 -I native build\%1.c native\mem_handle.c native\mem_sys.c -lpthread -lm -o build\%1.exe
if errorlevel 1 exit /b 1
build\%1.exe
if errorlevel 1 exit /b 1
exit /b 0
