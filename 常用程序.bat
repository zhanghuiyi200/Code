@echo off
:start
title 常用程序
cls
echo 常用程序：
echo 1.关机
echo 2.建一个文件夹
echo 3.检索文件
echo 4.取消关机
echo 效果：
echo 5.彩屏
set /p choice=请选择1或2或3或4或5: 
if "%choice%"=="1" goto end1
if "%choice%"=="一" goto end1
if "%choice%"=="①" goto end1
if "%choice%"=="关机" goto end1
if "%choice%"=="shutdown" goto end1
if "%choice%"=="关闭电脑" goto end1

if "%choice%"=="2" goto end2
if "%choice%"=="二" goto end2
if "%choice%"=="②" goto end2
if "%choice%"=="new filebag" goto end2
if "%choice%"=="新建文件夹" goto end2
if "%choice%"=="新建一个文件夹" goto end2

if "%choice%"=="3" goto end3
if "%choice%"=="三" goto end3
if "%choice%"=="③" goto end3
if "%choice%"=="检索文件" goto end3

if "%choice%"=="4" goto end4
if "%choice%"=="四" goto end4
if "%choice%"=="取消关机" goto end4
if "%choice%"=="cancel shutdown" goto end4

if "%choice%"=="5" goto end5
if "%choice%"=="rainbow screen" goto end5
echo 输入错误，请重新输入！
goto start
:end1
title 关机......
shutdown /s /t 0
goto start
pause
:end2
title 新建文件夹
md 新建文件夹
goto start
pause
:end3
title 检索文件
dir *.* /s> 检索报告.txt
goto start
pause
:end4
title 取消关机
shutdown /a
goto start
pause
:end5
title 彩屏
color 1a
color 2a
color 3a
color 4a
color 5a
color 1b
color 2b
color 3b
color 4b
color 5b
color 1c
color 2c
color 3c
color 4c
color 5c
color 70
goto start
pause
