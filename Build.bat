@echo off
setlocal
cd /d "%~dp0"
set COMMIT=3e5ee4fcf96593125339d0035e92be9280eb3acd
where git >nul 2>nul || (echo Git is missing. & exit /b 1)
where xmake >nul 2>nul || (echo xmake 3 is missing: https://xmake.io & exit /b 1)
if not exist lib\commonlibob64\xmake.lua git clone https://github.com/libxse/commonlibob64 lib\commonlibob64 || exit /b 1
git -C lib\commonlibob64 checkout -q %COMMIT% || exit /b 1
git -C lib\commonlibob64 submodule update --init --recursive || exit /b 1
xmake f -y -p windows -a x64 -m releasedbg || exit /b 1
xmake build -y RefProtected || exit /b 1
set OUT=dist\OblivionRemastered\Binaries\Win64\OBSE\Plugins
if exist dist rmdir /s /q dist
mkdir "%OUT%\RefProtected" || exit /b 1
copy /y build\windows\x64\releasedbg\RefProtected.dll "%OUT%\" || exit /b 1
echo.
echo Done. The files to install or zip are in the dist folder.
