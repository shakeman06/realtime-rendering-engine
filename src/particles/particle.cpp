#include "particles/particle.h"

#include <cstdlib>


// generated with Claude (start)
static float randRange(float min, float max) {
    return min + (max - min) * (rand() / (float)RAND_MAX);
}
// generated with Claude (end)

void ParticleGenerator::initialize(unsigned int maxParticles) {
    m_particles.assign(maxParticles, Particle());   // all start dead (life = 0)

    // one quad = 2 triangles, corners from -0.5 to 0.5 (counter-clockwise)
    float quad[] = {
        -0.5f, -0.5f,   0.5f, -0.5f,   0.5f,  0.5f,
        -0.5f, -0.5f,   0.5f,  0.5f,  -0.5f,  0.5f
    };

    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

}

void ParticleGenerator::setEmitters(const std::vector<ParticleEmitter> &emitters) {
    m_emitters = emitters;
    for (Particle &p : m_particles) p.life = 0.f;   // start fresh for the new scene
    lastUsed = 0;
}

void ParticleGenerator::update(float dt, int newParticles, float life) {

    // check for emitters or no lifespan
    if (m_particles.empty() || life <= 0.f) return;

    // Spawn: reuse dead slots instead of growing the list.
    if (!m_emitters.empty()) {
        // add new particles
        for (int i = 0; i < newParticles; i++) {
            unsigned int unusedParticle = firstUnusedParticle();
            respawnParticle(m_particles[unusedParticle], life);
        }
    }

    // update all particles
    for (unsigned int i = 0; i < m_particles.size(); ++i)
    {
        Particle &p = m_particles[i];
        p.life -= dt; // reduce life
        if (p.life > 0.0f)
        {	// particle is alive, thus update
            p.position += p.velocity * dt;
            p.color.a -= dt * 2.5f / 3.f;
        }
    }
}

void ParticleGenerator::paint(GLuint shader) const {
    glUseProgram(shader);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);   // normal alpha blend so the color does not add onto what is behind
    GLint offsetLoc = glGetUniformLocation(shader, "offset");
    GLint colorLoc  = glGetUniformLocation(shader, "color");

    glBindVertexArray(m_vao);

    for (const Particle &p : m_particles)
    {
        if (p.life > 0.0f)
        {
            glUniform3fv(offsetLoc, 1, &p.position[0]);
            glUniform4fv(colorLoc,  1, &p.color[0]);
            glDrawArrays(GL_TRIANGLES, 0, 6);
        }
    }

    glBindVertexArray(0);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void ParticleGenerator::finish() {
    glDeleteBuffers(1, &m_vbo);
    glDeleteVertexArrays(1, &m_vao);
    m_vbo = 0;
    m_vao = 0;
}

// Finds the index of a dead particle, starting from the last one used.
// If every particle is alive, overwrites particle 0.
unsigned int ParticleGenerator::firstUnusedParticle() {
    // search from last used particle, this will usually return almost instantly
    for (unsigned int i = lastUsed; i < m_particles.size(); i++) {
        if (m_particles[i].life <= 0.f) {
            lastUsed = i;
            return i;
        }
    }

    // otherwise, do a linear search
    for (unsigned int i = 0; i < lastUsed; i++) {
        if (m_particles[i].life <= 0.f) {
            lastUsed = i;
            return i;
        }
    }

    // override first particle if all others are alive
    lastUsed = 0;
    return 0;
}

// Places a particle on the emitter sphere's surface with a fresh color, lifespan and velocity.
void ParticleGenerator::respawnParticle(Particle &p, float life) {
    const ParticleEmitter &e = m_emitters[rand() % m_emitters.size()];

    // generated with Claude (start)
    glm::vec3 localPoint, localNormal;
    sampleSurface(e.type, localPoint, localNormal);

    glm::vec3 worldPoint  = glm::vec3(e.ctm * glm::vec4(localPoint, 1.f));
    glm::vec3 worldNormal = glm::normalize(e.normalMatrix * localNormal);
    // generated with Claude (end)

    p.position = worldPoint + worldNormal * 0.02f;     // just outside the surface
    p.color = glm::vec4(0.94f, 0.88f, 0.19f, 1.0f);   // dandelion yellow (same for every particle)
    p.color.a = 1.0f;
    p.life = 3.f * life * randRange(0.7f, 1.0f);   // 3x longer

    // generated with Claude (start)
    p.velocity = worldNormal * randRange(0.2f, 0.5f)   // push away from the surface
                 + glm::vec3(randRange(-0.1f, 0.1f),
                             randRange( 0.3f, 0.7f),     // gentle upward drift
                             randRange(-0.1f, 0.1f));
    // generated with Claude (end)
}

// generated with Claude (start)
void ParticleGenerator::sampleSurface(PrimitiveType type, glm::vec3 &point, glm::vec3 &normal) {
    const float pi = 3.1415;

    switch (type) {
    case PrimitiveType::PRIMITIVE_CUBE: {
        // 6 faces of equal area: pick a face, then a random spot on it
        int face = rand() % 6;
        int axis = face / 2;                        // 0 = x, 1 = y, 2 = z
        float side = (face % 2 == 0) ? 0.5f : -0.5f;
        point = glm::vec3(randRange(-0.5f, 0.5f), randRange(-0.5f, 0.5f), randRange(-0.5f, 0.5f));
        point[axis] = side;
        normal = glm::vec3(0.f);
        normal[axis] = (side > 0.f) ? 1.f : -1.f;
        return;
    }
    case PrimitiveType::PRIMITIVE_CYLINDER: {
        // areas: side 2*pi*r*h = pi, each cap pi*r^2 = pi/4  ->  side 2/3, caps 1/6 each
        float theta = randRange(0.f, 2.f * pi);
        float pick = randRange(0.f, 1.f);
        if (pick < 2.f / 3.f) {
            point = glm::vec3(0.5f * std::cos(theta), randRange(-0.5f, 0.5f), 0.5f * std::sin(theta));
            normal = glm::vec3(std::cos(theta), 0.f, std::sin(theta));
        } else {
            float r = 0.5f * std::sqrt(randRange(0.f, 1.f));    // sqrt spreads points evenly on a disk
            float y = (pick < 5.f / 6.f) ? 0.5f : -0.5f;
            point = glm::vec3(r * std::cos(theta), y, r * std::sin(theta));
            normal = glm::vec3(0.f, (y > 0.f) ? 1.f : -1.f, 0.f);
        }
        return;
    }
    case PrimitiveType::PRIMITIVE_CONE: {
        // areas: slope pi*r*slant ~ 1.756, base pi/4 ~ 0.785  ->  slope ~ 69%
        float theta = randRange(0.f, 2.f * pi);
        float slopeArea = pi * 0.5f * std::sqrt(1.25f);
        float baseArea = pi * 0.25f;
        if (randRange(0.f, slopeArea + baseArea) < slopeArea) {
            float t = std::sqrt(randRange(0.f, 1.f));          // 0 = tip, 1 = base (even by area)
            float r = 0.5f * t;
            point = glm::vec3(r * std::cos(theta), 0.5f - t, r * std::sin(theta));
            normal = glm::normalize(glm::vec3(std::cos(theta), 0.5f, std::sin(theta)));
        } else {
            float r = 0.5f * std::sqrt(randRange(0.f, 1.f));
            point = glm::vec3(r * std::cos(theta), -0.5f, r * std::sin(theta));
            normal = glm::vec3(0.f, -1.f, 0.f);
        }
        return;
    }
    case PrimitiveType::PRIMITIVE_SPHERE:
    default: {
        // random direction (retry if it lands too close to the center to normalize)
        glm::vec3 dir;
        do {
            dir = glm::vec3(randRange(-1.f, 1.f), randRange(-1.f, 1.f), randRange(-1.f, 1.f));
        } while (glm::length(dir) < 0.01f || glm::length(dir) > 1.f);
        normal = glm::normalize(dir);
        point = 0.5f * normal;
        return;
    }
    }
}
// generated with Claude (end)