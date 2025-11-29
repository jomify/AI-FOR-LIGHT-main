@echo off
REM 编译光线追踪AI优化器的C++扩展

echo 正在编译光线追踪成本计算库...

REM 检查是否有g++编译器
where g++ >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo 错误: 未找到g++编译器。请安装MinGW-w64或类似工具。
    echo 或者您可以使用Visual Studio的cl编译器。
    pause
    exit /b 1
)

REM 编译基础版本
g++ -O2 -shared -fPIC -o libraycost.so ray_tracing_cost.cpp
if %ERRORLEVEL% neq 0 (
    echo 编译基础版本失败
    pause
    exit /b 1
)

REM 编译扩展版本
g++ -O2 -shared -fPIC -o libraycost_extended.so ray_tracing_cost_extended.cpp
if %ERRORLEVEL% neq 0 (
    echo 编译扩展版本失败
    pause
    exit /b 1
)

echo 编译成功完成！
echo.
echo 可用的库文件：
echo - libraycost.so: 基础版本
echo - libraycost_extended.so: 扩展版本（支持详细场景复杂度）
echo.
echo 现在您可以运行Python优化器：
echo python ray_tracing_ai_optimizer.py
echo.
pause