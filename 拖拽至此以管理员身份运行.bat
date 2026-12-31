@echo off
chcp 65001 >nul
fltmc filters >nul 2>&1 || goto GetAdmin
:: 管理员执行区域
cd /d "%~dp0"
echo ====== 管理员模式 ======
if "%~1"=="" (
    echo 使用方法：拖拽文件到此bat上
    pause >nul
    exit
)
:loop
if not "%~1"=="" (
    echo √成功！
    echo 启动："%~1"
    start "" "%~1"
    shift
    goto loop
)
echo 全部启动完成，按任意键退出
exit
:GetAdmin
:: 提权，执行完直接退出原窗口，仅保留管理员窗口
mshta vbscript:CreateObject("Shell.Application").ShellExecute("cmd.exe","/c ""%~s0"" %*","","runas",1)(window.close)
echo 正在申请管理员权限，窗口即将关闭...
timeout /t 0 /nobreak >nul