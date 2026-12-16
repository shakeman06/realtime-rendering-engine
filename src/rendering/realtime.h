#pragma once

#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#endif
#include <GL/glew.h>
#include <glm/glm.hpp>
#include "rendering/meshrenderer.h"

#include <unordered_map>
#include <QElapsedTimer>
#include <QOpenGLWidget>
#include "rendering/camera.h"
#include "rendering/instancing.h"
#include "rendering/shapemesh.h"
#include "postprocessing/postprocessing.h"
#include "particles/particle.h"
#include "plants/plantrenderer.h"


class Realtime : public QOpenGLWidget
{
public:
    Realtime(QWidget *parent = nullptr);
    void finish();
    void sceneChanged();
    void settingsChanged();

protected:
    void initializeGL() override;
    void paintGL() override;
    void resizeGL(int width, int height) override;

private:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void timerEvent(QTimerEvent *event) override;

    int m_timer;
    QElapsedTimer m_elapsedTimer;

    bool m_mouseDown = false;
    glm::vec2 m_prev_mouse_pos;
    std::unordered_map<Qt::Key, bool> m_keyMap;

    double m_devicePixelRatio;

    // mesh list/map
    Shapemesh m_meshes;
    struct ObjInstance { MeshRenderer mesh; Instancing inst; SceneMaterial mat; };
    std::vector<ObjInstance> m_objInstances;
    GLuint m_particleShader = 0;
    ParticleGenerator m_particles;
    std::vector<ParticleEmitter> m_emitters;

    PostProcessing m_post;
    Camera camera;
    RenderData renderData;

    GLuint m_shader;
    GLuint m_instancedShader = 0;   // same lighting as m_shader, but takes a matrix per instance

    // lsystems
    std::vector<PlantRenderer> m_plants;
    void clearPlants();
    void buildPlants();
    int m_lastIterations = 0;

    void drawShapes(const std::vector<RenderShapeData> &shapes);
};
