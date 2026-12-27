@echo off
cd /d "%~dp0"
set FILES=
for %%f in (src\*.cpp) do call set FILES=%%FILES%% "%%f"
g++ -std=c++17 -Iinclude %FILES% -o QuanLyThuVien.exe || (pause & exit /b)
QuanLyThuVien.exe
pause
