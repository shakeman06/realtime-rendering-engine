#ifndef PARTICLE_H
#define PARTICLE_H

#include <glm/glm.hpp>
#include <vector>
#include <GL/glew.h>
#include "utils/scenedata.h"

struct Particle {
    glm::vec3 position, velocity;
    glm::vec4 color;
    float life = 3.0f;

    Particle()
        : position(0.0f), velocity(0.0f), color(1.0f), life(0.0f) { }
};

// A scene shape that particles are emitted from: its primitive type and where it is in the world.
struct ParticleEmitter {
    PrimitiveType type;
    glm::mat4 ctm;            // object -> world
    glm::mat3 normalMatrix;   // inverse-transpose of ctm, for surface normals
};

class ParticleGenerator {
public:
    void initialize(unsigned int maxParticles);
    void setEmitters(const std::vector<ParticleEmitter> &emitters);
    void update(float dt, int newParticles, float lifespan);
    void paint(GLuint shader) const;
    void finish();

private:
    unsigned int firstUnusedParticle();
    void respawnParticle(Particle &p, float life);
    void sampleSurface(PrimitiveType type, glm::vec3 &point, glm::vec3 &normal);

    std::vector<Particle> m_particles;
    std::vector<ParticleEmitter> m_emitters;

    unsigned int lastUsed = 0;
    GLuint m_vao = 0;
    GLuint m_vbo = 0;

};

#endif // PARTICLE_H
