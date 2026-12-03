@echo off
setlocal
set "FBT_ROOT=%~dp0"
set "FBT_NOENV=1"
set "FBT_NO_SYNC=1"
set "FBT_TOOLCHAIN_PATH=%~dp0toolchain"
set "PYTHONHOME=%~dp0toolchain\python"
set "PYTHONNOUSERSITE=1"
set "PATH=%~dp0toolchain\bin;%~dp0toolchain\python;%PATH%"
call "%~dp0fbt.cmd" DEBUG=no --ignore-errors updater_package
exit /b %ERRORLEVEL%