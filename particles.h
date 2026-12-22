#pragma once

#include <cstddef>
#include <vector>

// Array of structs: all the fields of one particle sit next to each other.
struct Particle {
    float position_x;
    float position_y;
    float position_z;
    float velocity_x;
    float velocity_y;
    float velocity_z;
    float mass;
    float radius;
};

static_assert(sizeof(Particle) == 32, "The cache line math assumes a 32-byte particle");

// Struct of arrays: each field has its own array. Index i is particle i in every array.
struct ParticleArrays {
    std::vector<float> position_x;
    std::vector<float> position_y;
    std::vector<float> position_z;
    std::vector<float> velocity_x;
    std::vector<float> velocity_y;
    std::vector<float> velocity_z;
    std::vector<float> mass;
    std::vector<float> radius;
};

// Both functions do position_x += velocity_x * delta_time_seconds for every particle.
// They must not change any other field.
void update_array_of_structs(std::vector<Particle>& particles, float delta_time_seconds);
void update_struct_of_arrays(ParticleArrays& particles, float delta_time_seconds);
