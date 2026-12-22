#include "particles.h"

// Array of structures
//
// 1 million particles per frame, each of size 32 bytes
// 32 B * 1,000,000 = 32 MB per frame
//
// M2: 32 MB / 128 B per cache line = 250,000 cache lines per frame
// x86: 32 MB / 64 B per cache line = 500,000 cache lines per frame
//
// Entire cache line must be written back
// M2: 250,000 cache lines written per frame
// x86: 500,000 cache lines written per frame

void update_array_of_structs(std::vector<Particle>& particles,
                             float delta_time_seconds) {
  for (Particle& particle : particles) {
    particle.position_x += particle.velocity_x * delta_time_seconds;
  }
}

// Structure of arrays
//
// Updating position_x using velocity_x only
//
// Separate position and velocity float arrays for x
// 1 million entries each
// 2 * (4B * 1 million) = 8 MB per frame
//
// M2: 8 MB / 128 B per cache line = 62,500 cache lines per frame
// x86: 8 MB / 64 B per cache line = 125,000 cache lines per frame
//
// Only position_x lines written back
// M2: 31,250 cache lines written per frame
// x86: 62,500 cache lines written per frame

void update_struct_of_arrays(ParticleArrays& particles,
                             float delta_time_seconds) {
  const size_t num_particles = particles.position_x.size();

  for (size_t i = 0; i < num_particles; i++) {
    particles.position_x[i] += particles.velocity_x[i] * delta_time_seconds;
  }
}

// SoA speedup
//
// M2
// AoS: 250,000 lines read + 250,000 lines written = 500,000 lines = 64 MB
// SoA: 62,500 lines read + 31,250 lines written = 93,750 lines = 12 MB
//
// Should run 64 MB / 12 MB ~= 5.33x faster (same ratio for x86)