::[Bat To Exe Converter]
::
::YAwzoRdxOk+EWAnk
::fBw5plQjdG8=
::YAwzuBVtJxjWCl3EqQJgSA==
::ZR4luwNxJguZRRnk
::Yhs/ulQjdF+5
::cxAkpRVqdFKZSzk=
::cBs/ulQjdF+5
::ZR41oxFsdFKZSDk=
::eBoioBt6dFKZSDk=
::cRo6pxp7LAbNWATEpCI=
::egkzugNsPRvcWATEpCI=
::dAsiuh18IRvcCxnZtBJQ
::cRYluBh/LU+EWAnk
::YxY4rhs+aU+JeA==
::cxY6rQJ7JhzQF1fEqQJQ
::ZQ05rAF9IBncCkqN+0xwdVs0
::ZQ05rAF9IAHYFVzEqQJQ
::eg0/rx1wNQPfEVWB+kM9LVsJDGQ=
::fBEirQZwNQPfEVWB+kM9LVsJDGQ=
::cRolqwZ3JBvQF1fEqQJQ
::dhA7uBVwLU+EWDk=
::YQ03rBFzNR3SWATElA==
::dhAmsQZ3MwfNWATElA==
::ZQ0/vhVqMQ3MEVWAtB9wSA==
::Zg8zqx1/OA3MEVWAtB9wSA==
::dhA7pRFwIByZRRnk
::Zh4grVQjdCyDJGyX8VAjFClNQQWMAE+/Fb4I5/jHw+uSpUUUWuV/S5vU2b/OB+kH1knlYJEl33Rdi98DDxBkWxaiegAmlU1Qs2WRMuOwn0HkUk3p
::YB416Ek+ZG8=
::
::
::978f952a14a936cc963da21a135fa983

set FileName=%1

set PF=%ProgramFiles%

set InitEnv="%PF%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

set Include=..\Dependancies\include

set FlInc=..\Editor\FLDependancies\inc

set FlLib=.\FLDependancies

set CompileData=.\CompileData

set ScriptFolder=Data\Scripts

set rand=%RANDOM%

del "%ScriptFolder%\dll\%FileName%.dll"

call %InitEnv%

if not exist ".\%ScriptFolder%\dll\%FileName%\" mkdir ".\%ScriptFolder%\dll\%FileName%\"

cl /c /I"%FlInc%" /I"%Include%" /I"%Include%\Wwise" /I"%Include%\Wwise\AK" /I"%Include%\Wwise\AK\samples\Win32" /ZI /JMC /nologo /W0 /wd4251 /WX- /diagnostics:column /sdl /Od /D _DEBUG /D _CONSOLE /D _WINDLL /D _UNICODE /D UNICODE /Gm- /EHsc /RTC1 /MDd /GS /fp:precise /Zc:wchar_t /Zc:forScope /Zc:inline /std:c++20 /permissive- /Fo".\CompileData\\" /Fd".\CompileData\\VC143.PDB" /external:W3 /Gd /TP /FC "%ScriptFolder%\%FileName%.CPP"  > %ScriptFolder%\dll\%FileName%\%FileName%Compile.txt

link /OUT:"%ScriptFolder%\dll\%FileName%.DLL" /INCREMENTAL /ILK:"%CompileData%\%FileName%.ILK" /NOLOGO %Libs% "%FlLib%\FLINTLOCKENGINE.LIB" /MANIFEST /MANIFESTUAC:"level='asInvoker' uiAccess='false'" /manifest:embed /DEBUG /PDB:"%ScriptFolder%\dll\%FileName%\%FileName%%rand%.PDB" /SUBSYSTEM:CONSOLE /TLBID:1 /DYNAMICBASE /NXCOMPAT /IMPLIB:"%ScriptFolder%\dll\%FileName%\%FileName%.LIB" /MACHINE:X64 /DLL "%CompileData%\%FileName%.OBJ" > %ScriptFolder%\dll\%FileName%\%FileName%Link.txt

echo %FileName%%rand%.PDB > ./Data/Scripts/dll/%FileName%/%FileName%.txt 