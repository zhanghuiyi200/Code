@echo off
title 终端
set /p choice=请选择模式（cmd或powershell）（defalt=cmd）：
if "%choice%"=="cmd" goto 1
if "%choice%"=="powershell" goto 2
:1
cls
cmd
:2
cls
powershell