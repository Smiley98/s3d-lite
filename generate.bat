cd /d "%~dp0build"
premake5.exe --file=premake5_generate.lua vs2026 --backend=rgfw --graphics=opengl43
pause