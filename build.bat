@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\VC98\Bin\VCVARS32.BAT" >nul
if not exist rebuilt mkdir rebuilt
cl /nologo /c /O2 /W3 /TC /Forebuilt\aplib.obj aplib.c
if errorlevel 1 exit /b 1
link /nologo /DLL /NODEFAULTLIB /ENTRY:DllEntryPoint@12 /DEF:aplib.def /OUT:rebuilt\aplib.dll rebuilt\aplib.obj
if errorlevel 1 exit /b 1
