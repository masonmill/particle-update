#include "particles.h"

#include <cmath>
#include <cstdio>

static int failed_check_count = 0;

static void check(bool condition, const char* description, size_t particle_count) {
    if (!condition) {
        std::printf("  FAIL: %s (particle count %zu)\n", description, particle_count);
        failed_check_count++;
    }
}

// The compiler may round x + v * dt once or twice, so compare with a small tolerance.
static bool nearly_equal(float actual, float expected) {
    return std::fabs(actual - expected) <= 1e-4f * (1.0f + std::fabs(expected));
}

static Particle make_particle(size_t particle_index) {
    float index_value = static_cast<float>(particle_index);
    Particle particle;
    particle.position_x = index_value * 0.5f;
    particle.position_y = index_value + 1.0f;
    particle.position_z = index_value + 2.0f;
    // Velocities include negative, zero and positive values.
    particle.velocity_x = static_cast<float>(particle_index % 7) - 3.0f;
    particle.velocity_y = index_value + 3.0f;
    particle.velocity_z = index_value + 4.0f;
    particle.mass = index_value + 5.0f;
    particle.radius = index_value + 6.0f;
    return particle;
}

static void test_update(size_t particle_count, float delta_time_seconds, int frame_count) {
    std::vector<Particle> array_of_structs;
    ParticleArrays struct_of_arrays;
    for (size_t particle_index = 0; particle_index < particle_count; particle_index++) {
        Particle particle = make_particle(particle_index);
        array_of_structs.push_back(particle);
        struct_of_arrays.position_x.push_back(particle.position_x);
        struct_of_arrays.position_y.push_back(particle.position_y);
        struct_of_arrays.position_z.push_back(particle.position_z);
        struct_of_arrays.velocity_x.push_back(particle.velocity_x);
        struct_of_arrays.velocity_y.push_back(particle.velocity_y);
        struct_of_arrays.velocity_z.push_back(particle.velocity_z);
        struct_of_arrays.mass.push_back(particle.mass);
        struct_of_arrays.radius.push_back(particle.radius);
    }

    for (int frame_index = 0; frame_index < frame_count; frame_index++) {
        update_array_of_structs(array_of_structs, delta_time_seconds);
        update_struct_of_arrays(struct_of_arrays, delta_time_seconds);
    }

    bool array_of_structs_moved_correctly = true;
    bool struct_of_arrays_moved_correctly = true;
    bool array_of_structs_kept_other_fields = true;
    bool struct_of_arrays_kept_other_fields = true;

    for (size_t particle_index = 0; particle_index < particle_count; particle_index++) {
        Particle original = make_particle(particle_index);
        float total_time_seconds = delta_time_seconds * static_cast<float>(frame_count);
        float expected_position_x = original.position_x + original.velocity_x * total_time_seconds;

        const Particle& updated = array_of_structs[particle_index];
        if (!nearly_equal(updated.position_x, expected_position_x)) {
            array_of_structs_moved_correctly = false;
        }
        if (!nearly_equal(struct_of_arrays.position_x[particle_index], expected_position_x)) {
            struct_of_arrays_moved_correctly = false;
        }

        if (updated.position_y != original.position_y || updated.position_z != original.position_z ||
            updated.velocity_x != original.velocity_x || updated.velocity_y != original.velocity_y ||
            updated.velocity_z != original.velocity_z || updated.mass != original.mass ||
            updated.radius != original.radius) {
            array_of_structs_kept_other_fields = false;
        }
        if (struct_of_arrays.position_y[particle_index] != original.position_y ||
            struct_of_arrays.position_z[particle_index] != original.position_z ||
            struct_of_arrays.velocity_x[particle_index] != original.velocity_x ||
            struct_of_arrays.velocity_y[particle_index] != original.velocity_y ||
            struct_of_arrays.velocity_z[particle_index] != original.velocity_z ||
            struct_of_arrays.mass[particle_index] != original.mass ||
            struct_of_arrays.radius[particle_index] != original.radius) {
            struct_of_arrays_kept_other_fields = false;
        }
    }

    check(array_of_structs_moved_correctly, "array of structs: wrong position_x", particle_count);
    check(struct_of_arrays_moved_correctly, "struct of arrays: wrong position_x", particle_count);
    check(array_of_structs_kept_other_fields, "array of structs: another field changed", particle_count);
    check(struct_of_arrays_kept_other_fields, "struct of arrays: another field changed", particle_count);
    check(array_of_structs.size() == particle_count, "array of structs: size changed", particle_count);
    check(struct_of_arrays.position_x.size() == particle_count, "struct of arrays: size changed", particle_count);
}

int main() {
    std::printf("Empty input\n");
    test_update(0, 0.5f, 1);

    std::printf("Every count from 1 to 67 (catches missed leftovers in SIMD loops)\n");
    for (size_t particle_count = 1; particle_count <= 67; particle_count++) {
        test_update(particle_count, 0.5f, 1);
    }

    std::printf("Zero time step\n");
    test_update(100, 0.0f, 1);

    std::printf("Negative time step\n");
    test_update(100, -0.25f, 1);

    std::printf("Many frames in a row\n");
    test_update(1003, 1.0f / 64.0f, 64);

    if (failed_check_count > 0) {
        std::printf("\n%d checks failed\n", failed_check_count);
        return 1;
    }
    std::printf("\nAll tests passed\n");
    return 0;
}
