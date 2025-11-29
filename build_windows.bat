@echo off
REM Windows专用编译脚本 - 用于编译光线追踪AI优化器的C++扩展

echo 正在检测可用的编译器...

REM 尝试使用Visual Studio编译器
if defined VCINSTALLDIR (
    echo 使用Visual Studio编译器
    cl /LD ray_tracing_cost_windows.cpp /Fe:libraycost.dll /link
    if %ERRORLEVEL% neq 0 (
        echo Visual Studio编译失败
        pause
        exit /b 1
    )
    echo 成功编译Windows版本的DLL
    goto :test
)

REM 检查是否有g++编译器 (MinGW/MSYS2)
where g++ >nul 2>nul
if %ERRORLEVEL% equ 0 (
    echo 使用g++编译器
    g++ -O2 -shared -fPIC -o libraycost.so ray_tracing_cost.cpp
    if %ERRORLEVEL% neq 0 (
        echo g++编译失败
        pause
        exit /b 1
    )
    g++ -O2 -shared -fPIC -o libraycost_extended.so ray_tracing_cost_extended.cpp
    if %ERRORLEVEL% neq 0 (
        echo 扩展版本g++编译失败
        pause
        exit /b 1
    )
    echo 成功编译Linux兼容版本的SO库 (可使用WSL)
    goto :test
)

echo 错误: 未找到支持的编译器 (Visual Studio, g++)
echo 请安装Visual Studio Build Tools或MinGW-w64
pause
exit /b 1

:test
echo.
echo 开始测试Python优化器...
python -c "import sys; sys.path.append('.'); from ray_tracing_ai_optimizer import UnrealRayTracingOptimizer; opt = UnrealRayTracingOptimizer(); opt.train_from_assets('assets/extended_training_data.json'); from ray_tracing_ai_optimizer import SceneComplexity; scene = SceneComplexity(triangles=150000, dynamic_objects=5, light_sources=8, reflective_surfaces=0.5, refractive_surfaces=0.3, emissive_surfaces=0.3); result = opt.optimize(scene, iterations=10); print(f'优化完成: 样本数={result[0]}, 误差={result[1]:.4f}')"
if %ERRORLEVEL% neq 0 (
    echo Python测试失败，但编译成功
) else (
    echo 所有测试通过！
)

echo.
echo 编译完成！
echo.
echo 您现在可以在Unreal Engine中使用此AI优化器:
echo 1. 使用Python脚本直接运行优化
echo 2. 或集成到UE的Python插件中
echo 3. 参考ue_ray_tracing_optimizer.py中的UE接口
echo.
pause