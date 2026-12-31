@echo off
setlocal EnableDelayedExpansion
title 猜数字游戏
color 0A

echo =================================
echo         欢迎来到猜数字游戏!
echo =================================
echo.
echo 游戏规则:
echo 我会随机选择一个1-100之间的数字，你需要猜出这个数字。
echo 我会告诉你猜的数字是大了还是小了，直到你猜对为止。
echo.

rem 生成1-100之间的随机数
set /a "number=%random% %% 100 + 1"
set /a "attempts=0"

:guess
set /p "guess=请输入你猜测的数字 (1-100，输入q退出): "

rem 检查是否退出游戏
if /i "%guess%"=="q" goto end

rem 验证输入是否为数字
set "isNumber=1"
for /f "tokens=1-2 delims=0123456789" %%a in ("%guess%") do if not "%%a"=="" set "isNumber=0"
if %isNumber%==0 (
    echo 请输入有效的数字!
    goto guess
)

rem 检查数字范围
if %guess% LSS 1 (
    echo 数字太小了!请输入1-100之间的数字。
    goto guess
)
if %guess% GTR 100 (
    echo 数字太大了!请输入1-100之间的数字。
    goto guess
)

rem 增加猜测次数
set /a "attempts+=1"

rem 检查猜测结果
if %guess% LSS %number% (
    echo 太小了!再试一次。
    goto guess
) else if %guess% GTR %number% (
    echo 太大了!再试一次。
    goto guess
) else (
    echo.
    echo =================================
    echo 恭喜你!猜对了!正确答案是 %number%
    echo 你一共用了 %attempts% 次尝试。
    echo =================================
    echo.
    goto end
)

:end
echo 感谢游玩!按任意键退出...
pause >nul