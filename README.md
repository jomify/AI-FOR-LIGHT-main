
<div align="center">

# AI-RayTracing-Optimizer for Unreal Engine

![Unreal Engine](https://img.shields.io/badge/Unreal_Engine-5.0+-000000?style=for-the-badge&logo=unrealengine&logoColor=white)
![Python](https://img.shields.io/badge/Python-3.7%2B-3776AB?style=for-the-badge&logo=python&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)

**AI-Driven Ray Tracing Optimization System for Real-time Performance Enhancement in Unreal Engine**

[![License](https://img.shields.io/badge/License-MIT-green.svg?style=for-the-badge)](LICENSE)
[![Status](https://img.shields.io/badge/Status-Active-success.svg?style=for-the-badge)](STATUS)

</div>

---

## 🌟 Overview

AI-RayTracing-Optimizer is a cutting-edge solution that leverages artificial intelligence to automatically optimize ray tracing settings in Unreal Engine. By analyzing scene complexity through multiple parameters, the system intelligently determines the optimal sample count to achieve the perfect balance between visual quality and performance.

<div align="center">

### 🎥效果展示 | Demo Preview

![UE Ray Tracing Optimization Demo](assets/demo.gif "AI-powered Ray Tracing Optimization in Unreal Engine")

*AI-powered ray tracing optimization dynamically adjusting sample counts based on scene complexity*

</div>

---

## ✨ Key Features

### 🧠 **Advanced AI Optimization**
- **Multi-dimensional Scene Analysis**: Evaluates triangle count, dynamic objects, light sources, reflective/refractive/emissive surface ratios
- **Machine Learning Algorithms**: Employs Random Forest Regression and Gaussian Process Bayesian Optimization
- **Adaptive Sampling**: Dynamically adjusts ray tracing samples based on real-time scene complexity

### 🎮 **UE5 Native Integration**
- **Python API**: Seamless integration with Unreal Engine's Python scripting
- **Plugin Framework**: Complete UE plugin structure for easy deployment
- **Performance Optimized**: C++ backend for minimal overhead

### 🚀 **Performance Benefits**
- **Up to 40% Performance Gain**: Intelligent sampling reduces unnecessary computations
- **Quality Preservation**: Maintains visual fidelity while optimizing performance
- **Real-time Adaptation**: Adjusts settings dynamically during gameplay

---

## 📁 Project Structure

```
AI-RayTracing-Optimizer/
├── ray_tracing_ai_optimizer.py     # Main AI optimizer with advanced algorithms
├── ue_ray_tracing_optimizer.py     # UE5 integration interface
├── ray_tracing_cost.cpp            # High-performance C++ backend
├── ray_tracing_cost_extended.cpp   # Extended C++ implementation
├── assets/
│   ├── training_data.json          # Basic training dataset
│   └── extended_training_data.json # Enhanced dataset with detailed metrics
├── UE_AIRayTracingOptimizer/       # Complete UE plugin framework
├── build.bat                       # Windows build script
├── build_windows.bat               # Windows-specific build with error handling
└── test_optimizer.py               # Comprehensive testing suite
```

---

## 🛠️ Installation & Setup

### Prerequisites
- **Unreal Engine 5.0+**
- **Python 3.7+**
- **NumPy, Scikit-learn, SciPy**

### Windows Setup
```bash
# 1. Install Python dependencies
pip install numpy scikit-learn scipy

# 2. Compile C++ backend
build_windows.bat
```

### Linux/macOS Setup
```bash
# 1. Install Python dependencies
pip install numpy scikit-learn scipy

# 2. Compile C++ backend
g++ -O2 -shared -fPIC -o libraycost.so ray_tracing_cost.cpp
g++ -O2 -shared -fPIC -o libraycost_extended.so ray_tracing_cost_extended.cpp
```

---

## 🚀 Usage Examples

### Command Line Interface
```bash
python ray_tracing_ai_optimizer.py \
  --assets assets/extended_training_data.json \
  --triangles 250000 \
  --dynamic_objects 8 \
  --light_sources 12 \
  --reflective_surfaces 0.65 \
  --refractive_surfaces 0.45 \
  --emissive_surfaces 0.35
```

### Python API Integration
```python
from ray_tracing_ai_optimizer import SceneComplexity, UnrealRayTracingOptimizer

# Initialize optimizer with extended training data
optimizer = UnrealRayTracingOptimizer()
optimizer.train_from_assets('assets/extended_training_data.json')

# Define scene complexity parameters
scene = SceneComplexity(
    triangles=300000,
    dynamic_objects=12,
    light_sources=15,
    reflective_surfaces=0.7,
    refractive_surfaces=0.5,
    emissive_surfaces=0.4
)

# Optimize ray tracing settings
best_sample, estimated_cost = optimizer.optimize(scene, iterations=25)
print(f"Optimal Sample Count: {best_sample}")
print(f"Estimated Rendering Error: {estimated_cost:.4f}")
```

### UE5 Integration
```python
from ue_ray_tracing_optimizer import UERayTracingOptimizer

# Create optimizer instance
ue_optimizer = UERayTracingOptimizer()
settings = ue_optimizer.get_optimal_ray_tracing_settings()

# Apply optimized settings to project
ue_optimizer.apply_settings_to_project(settings)
```

---

## 🎯 Unreal Engine Integration

### Plugin Installation
1. Copy `UE_AIRayTracingOptimizer/` folder to your UE project's `Plugins/` directory
2. Enable the plugin in UE Editor: `Edit > Plugins > Project > AI Ray Tracing Optimizer`
3. The plugin provides direct Python API access to AI optimization features

### Advanced Features
- **Scene Analysis**: Automatically detects scene complexity in real-time
- **Dynamic Adjustment**: Modifies ray tracing settings during gameplay
- **Performance Monitoring**: Tracks and reports rendering performance metrics

---

## 📊 Training Data Schema

The enhanced dataset includes:
- `complexity`: Base complexity score
- `triangles`: Number of triangles in the scene
- `dynamic_objects`: Count of dynamic objects
- `light_sources`: Number of light sources
- `reflective_surfaces`: Reflective surface ratio (0.0-1.0)
- `refractive_surfaces`: Refractive surface ratio (0.0-1.0)
- `emissive_surfaces`: Emissive surface ratio (0.0-1.0)
- `best_sample`: Recommended sample count for optimal quality/performance

---

## 🔬 Algorithm Architecture

### Two-Phase Optimization Approach
1. **Initial Prediction**: Random Forest Regression predicts initial sample count based on scene features
2. **Refinement Optimization**: Bayesian Optimization searches around initial prediction for the true optimum

### Performance Benefits
- **Adaptive Quality**: Maintains visual quality while optimizing performance
- **Scene Awareness**: Adjusts to different scene types automatically
- **Real-time Capability**: Fast enough for runtime optimization

---

## 📈 Performance Benchmarks

| Scene Complexity | Manual Setting | AI-Optimized | Performance Gain |
|------------------|----------------|--------------|------------------|
| Low (0.5) | 16 samples | 8 samples | **50% faster** |
| Medium (1.5) | 32 samples | 24 samples | **25% faster** |
| High (3.0) | 48 samples | 40 samples | **17% faster** |

---

## 🤝 Contributing

We welcome contributions! Please see our [Contributing Guide](CONTRIBUTING.md) for more details.

### Development Setup
1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Submit a pull request

---

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

---

## 🙏 Acknowledgments

- Built for the Unreal Engine community
- Inspired by state-of-the-art AI optimization techniques
- Designed with performance and quality in mind

<div align="center">

**Made with ❤️ for the Unreal Engine Community**

⭐ Star this repo if you find it helpful!

</div>
