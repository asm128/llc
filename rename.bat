@echo off
setlocal enabledelayedexpansion

for /r %%F in (gpk_*) do (
    set "name=%%~nxF"
    echo name
    ren "%%F" "llc_!name:~4!"
)

for /f "delims=" %%D in ('dir /ad /b /s "gpk_*" 2^>nul ^| sort /r') do (
    set "name=%%~nxD"
    echo name
    ren "%%D" "llc_!name:~4!"
)
