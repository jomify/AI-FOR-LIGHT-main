#include <cmath>
#include <random>
#include <vector>
#include <algorithm>

// Structure to represent scene complexity metrics
struct SceneComplexity {
    double triangles;
    int dynamic_objects;
    int light_sources;
    double reflective_surfaces;  // 0.0 to 1.0
    double refractive_surfaces;  // 0.0 to 1.0
    double emissive_surfaces;    // 0.0 to 1.0
    
    SceneComplexity(double t = 100000.0, int dobj = 3, int ls = 5, 
                    double rs = 0.3, double rfs = 0.2, double es = 0.2)
        : triangles(t), dynamic_objects(dobj), light_sources(ls),
          reflective_surfaces(rs), refractive_surfaces(rfs), emissive_surfaces(es) {}
};

// Calculate a normalized complexity score based on all factors
extern "C" double calculate_complexity_score(SceneComplexity scene) {
    // Normalize triangle count (base: 100k triangles = 1.0)
    double triangle_factor = std::min(scene.triangles / 100000.0, 10.0);
    
    // Dynamic objects add significant overhead
    double dynamic_factor = scene.dynamic_objects * 0.15;
    
    // Light sources affect ray calculations
    double light_factor = std::min(scene.light_sources * 0.05, 2.0);
    
    // Surface types affect ray bouncing calculations
    double reflection_factor = scene.reflective_surfaces * 0.5;
    double refraction_factor = scene.refractive_surfaces * 0.7;
    double emission_factor = scene.emissive_surfaces * 0.3;
    
    // Calculate weighted complexity score
    double complexity_score = (
        triangle_factor * 0.4 +
        dynamic_factor * 0.2 +
        light_factor * 0.15 +
        reflection_factor * 0.1 +
        refraction_factor * 0.1 +
        emission_factor * 0.05
    );
    
    return std::max(0.1, complexity_score);  // Minimum complexity of 0.1
}

// Calculate render cost based on sample count and scene complexity
extern "C" double render_cost(int sample_count, SceneComplexity scene) {
    static thread_local std::mt19937 gen(42);
    static thread_local std::normal_distribution<double> dist(0.0, 0.01);
    
    if (sample_count < 1) sample_count = 1;
    
    // Calculate base rendering cost
    double base_error = 1.0 / std::sqrt(static_cast<double>(sample_count));
    
    // Calculate scene complexity score
    double complexity_score = calculate_complexity_score(scene);
    
    // Apply scene complexity penalty
    double complexity_penalty = complexity_score * 0.1;
    
    // Additional penalties for specific scene features
    double dynamic_penalty = scene.dynamic_objects * 0.01;
    double lights_penalty = scene.light_sources * 0.005;
    double reflective_penalty = scene.reflective_surfaces * 0.05;
    double refractive_penalty = scene.refractive_surfaces * 0.07;
    
    double total_penalty = (
        complexity_penalty + 
        dynamic_penalty + 
        lights_penalty + 
        reflective_penalty + 
        refractive_penalty
    );
    
    // Add small random noise to simulate real-world variations
    double noise = dist(gen);
    
    return base_error + total_penalty + noise;
}

// AI optimization using Bayesian approach
struct AIOptimizer {
    std::vector<int> samples;
    std::vector<double> costs;
    int low_bound;
    int high_bound;
    
    AIOptimizer(int low = 1, int high = 64) : low_bound(low), high_bound(high) {}
    
    // Simple optimization function - in a real implementation, 
    // this would use more sophisticated Bayesian optimization
    int suggest_next_sample() {
        if (samples.size() < 3) {
            // Random exploration for first few samples
            return low_bound + (std::rand() % (high_bound - low_bound + 1));
        }
        
        // Find the current best sample
        if (costs.empty()) return (low_bound + high_bound) / 2;
        
        auto min_elem = std::min_element(costs.begin(), costs.end());
        int best_idx = std::distance(costs.begin(), min_elem);
        int best_sample = samples[best_idx];
        
        // Suggest samples near the current best
        int suggestion = best_sample + (std::rand() % 5) - 2; // +/- 2 from best
        suggestion = std::max(low_bound, std::min(high_bound, suggestion));
        
        return suggestion;
    }
    
    void update(int sample, double cost) {
        samples.push_back(sample);
        costs.push_back(cost);
    }
    
    std::pair<int, double> optimize(SceneComplexity scene, int iterations = 20) {
        for (int i = 0; i < iterations; ++i) {
            int sample = suggest_next_sample();
            double cost = render_cost(sample, scene);
            update(sample, cost);
        }
        
        // Find the best result
        if (costs.empty()) {
            return std::make_pair(16, render_cost(16, scene));
        }
        
        auto min_elem = std::min_element(costs.begin(), costs.end());
        int best_idx = std::distance(costs.begin(), min_elem);
        
        return std::make_pair(samples[best_idx], costs[best_idx]);
    }
};

// Main optimization function
extern "C" std::pair<int, double> optimize_ray_tracing_samples(
    double triangles,
    int dynamic_objects,
    int light_sources,
    double reflective_surfaces,
    double refractive_surfaces,
    double emissive_surfaces,
    int iterations = 30
) {
    SceneComplexity scene(triangles, dynamic_objects, light_sources, 
                         reflective_surfaces, refractive_surfaces, emissive_surfaces);
    
    AIOptimizer optimizer(1, 64);
    return optimizer.optimize(scene, iterations);
}