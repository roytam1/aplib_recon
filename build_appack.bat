@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\VC98\Bin\VCVARS32.BAT" >nul
cl /nologo /O2 /W3 /TC /DAP_STANDALONE appack.c aplib.c /Feappack.exe
if errorlevel 1 exit /b 1
if exist appack.obj del appack.obj
if exist aplib.obj del aplib.obj
