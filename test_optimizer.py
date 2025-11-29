import sys
import os
sys.path.append(os.path.dirname(os.path.abspath(__file__)))

from ray_tracing_ai_optimizer import UnrealRayTracingOptimizer, SceneComplexity

def test_optimizer():
    print("正在测试AI光线追踪优化器...")
    
    # 创建优化器实例
    opt = UnrealRayTracingOptimizer()
    
    # 训练模型
    print("正在加载训练数据...")
    opt.train_from_assets('assets/extended_training_data.json')
    print("训练完成")
    
    # 创建一个复杂的场景
    scene = SceneComplexity(
        triangles=150000, 
        dynamic_objects=5, 
        light_sources=8, 
        reflective_surfaces=0.5, 
        refractive_surfaces=0.3, 
        emissive_surfaces=0.3
    )
    
    print(f"场景复杂度: {scene.calculate_complexity_score():.2f}")
    print(f"三角面数: {scene.triangles:,}")
    print(f"动态对象数: {scene.dynamic_objects}")
    print(f"光源数量: {scene.light_sources}")
    
    # 运行优化
    print("正在运行优化...")
    result = opt.optimize(scene, iterations=10)
    
    print(f'优化完成: 样本数={result[0]}, 误差={result[1]:.4f}')
    
    # 测试不同复杂度的场景
    print("\n测试不同复杂度场景:")
    
    simple_scene = SceneComplexity(
        triangles=50000, 
        dynamic_objects=1, 
        light_sources=3, 
        reflective_surfaces=0.1, 
        refractive_surfaces=0.05, 
        emissive_surfaces=0.1
    )
    
    simple_result = opt.optimize(simple_scene, iterations=10)
    print(f'简单场景 - 样本数={simple_result[0]}, 误差={simple_result[1]:.4f}')
    
    complex_scene = SceneComplexity(
        triangles=800000, 
        dynamic_objects=25, 
        light_sources=30, 
        reflective_surfaces=0.9, 
        refractive_surfaces=0.7, 
        emissive_surfaces=0.7
    )
    
    complex_result = opt.optimize(complex_scene, iterations=10)
    print(f'复杂场景 - 样本数={complex_result[0]}, 误差={complex_result[1]:.4f}')
    
    print("\n测试完成！")

if __name__ == "__main__":
    test_optimizer()