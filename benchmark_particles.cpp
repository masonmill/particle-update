#include "particles.h"

#include <algorithm>
#include <chrono>
#include <cstdio>

static const size_t particle_count = 1000000;
static const int warmup_frame_count = 20;
static const int measured_frame_count = 500;
static const double frame_budget_milliseconds = 2.0;
static const float delta_time_seconds = 1.0f / 64.0f;

static double milliseconds_since(std::chrono::steady_clock::time_point start_time) {
    std::chrono::duration<double, std::milli> elapsed = std::chrono::steady_clock::now() - start_time;
    return elapsed.count();
}

static bool report(const char* layout_name, std::vector<double> frame_times, bool particles_moved) {
    if (!particles_moved) {
        std::printf("%-18s not implemented yet (particles did not move)\n", layout_name);
        return false;
    }

    int frames_over_budget = 0;
    for (double frame_time : frame_times) {
        if (frame_time >= frame_budget_milliseconds) {
            frames_over_budget++;
        }
    }

    std::sort(frame_times.begin(), frame_times.end());
    double median_frame_time = frame_times[frame_times.size() / 2];
    double worst_frame_time = frame_times.back();
    std::printf("%-18s median %.3f ms   worst %.3f ms   over budget %d of %d   %s\n", layout_name,
                median_frame_time, worst_frame_time, frames_over_budget, measured_frame_count,
                frames_over_budget == 0 ? "PASS" : "FAIL");
    return frames_over_budget == 0;
}

int main() {
    std::printf("%zu particles, %.1f ms budget per frame\n\n", particle_count, frame_budget_milliseconds);

    // Each layout runs in its own block so only one is in memory at a time.
    bool array_of_structs_passed = false;
    {
        Particle starting_particle = {0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
        std::vector<Particle> particles(particle_count, starting_particle);
        std::vector<double> frame_times;
        for (int frame_index = 0; frame_index < warmup_frame_count + measured_frame_count; frame_index++) {
            auto start_time = std::chrono::steady_clock::now();
            update_array_of_structs(particles, delta_time_seconds);
            double frame_time = milliseconds_since(start_time);
            if (frame_index >= warmup_frame_count) {
                frame_times.push_back(frame_time);
            }
        }
        bool particles_moved = particles.front().position_x > 0.0f && particles.back().position_x > 0.0f;
        array_of_structs_passed = report("array of structs", frame_times, particles_moved);
    }

    bool struct_of_arrays_passed = false;
    {
        ParticleArrays particles;
        particles.position_x.assign(particle_count, 0.0f);
        particles.position_y.assign(particle_count, 0.0f);
        particles.position_z.assign(particle_count, 0.0f);
        particles.velocity_x.assign(particle_count, 1.0f);
        particles.velocity_y.assign(particle_count, 1.0f);
        particles.velocity_z.assign(particle_count, 1.0f);
        particles.mass.assign(particle_count, 1.0f);
        particles.radius.assign(particle_count, 1.0f);
        std::vector<double> frame_times;
        for (int frame_index = 0; frame_index < warmup_frame_count + measured_frame_count; frame_index++) {
            auto start_time = std::chrono::steady_clock::now();
            update_struct_of_arrays(particles, delta_time_seconds);
            double frame_time = milliseconds_since(start_time);
            if (frame_index >= warmup_frame_count) {
                frame_times.push_back(frame_time);
            }
        }
        bool particles_moved = particles.position_x.front() > 0.0f && particles.position_x.back() > 0.0f;
        struct_of_arrays_passed = report("struct of arrays", frame_times, particles_moved);
    }

    return array_of_structs_passed && struct_of_arrays_passed ? 0 : 1;
}
