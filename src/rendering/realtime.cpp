#include "rendering/realtime.h"

#include <QMouseEvent>
#include <QKeyEvent>
#include <QOpenGLContext>
#include <algorithm>
#include <iostream>
#include <map>
#include <random>
#include "settings.h"
#include "rendering/shaderloader.h"
#include "rendering/shadersetter.h"
#include "plants/lsystemoperation.h"
#include "plants/lsystems.h"
#include "utils/meshloader.h"
#include "utils/resourcepaths.h"

// height of an l system at scale 1 (was 1.0, now 50% bigger)
static const float PLANT_HEIGHT = 1.5f;

// each instance is scaled by a random amount within +/- this fraction
static const float SIZE_VARIATION = 0.2f;

/**
 * @brief scale one instance by a random amount, keeping the pivot point where it was
 * @param ctm placement of the instance
 * @param rng seeded, so the same scene always gets the same sizes
 * @param pivot local point that stays fixed (the base, so plants and mushrooms stay on the floor)
 */
static glm::mat4 varySize(const glm::mat4 &ctm, std::mt19937 &rng, glm::vec3 pivot) {
    std::uniform_real_distribution<float> dist(1.f - SIZE_VARIATION, 1.f + SIZE_VARIATION);
    float k = dist(rng);

    glm::mat4 out = ctm;
    out[0] *= k;
    out[1] *= k;
    out[2] *= k;
    out[3] += (1.f - k) * (ctm * glm::vec4(pivot, 0.f));
    return out;
}

Realtime::Realtime(QWidget *parent)
    : QOpenGLWidget(parent)
{
    m_prev_mouse_pos = glm::vec2(size().width()/2, size().height()/2);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);

    m_keyMap[Qt::Key_W]       = false;
    m_keyMap[Qt::Key_A]       = false;
    m_keyMap[Qt::Key_S]       = false;
    m_keyMap[Qt::Key_D]       = false;
    m_keyMap[Qt::Key_Control] = false;
    m_keyMap[Qt::Key_Space]   = false;
}

void Realtime::finish() {
    killTimer(m_timer);
    this->makeCurrent();

    m_meshes.finish();
    clearPlants();

    for (auto &o : m_objInstances) { o.mesh.finish(); o.inst.finish(); }
    m_objInstances.clear();

    glDeleteProgram(m_shader);
    glDeleteProgram(m_instancedShader);
    m_post.finish();

    m_particles.finish();
    glDeleteProgram(m_particleShader);

    this->doneCurrent();
}

void Realtime::initializeGL() {
    auto *currentContext = QOpenGLContext::currentContext();
    if (!currentContext || currentContext != context()) {
        throw std::runtime_error("initializeGL requires the widget's current OpenGL context");
    }
    const auto format = currentContext->format();
    if (format.profile() != QSurfaceFormat::CoreProfile || format.version() < std::pair{4, 1}) {
        throw std::runtime_error("initializeGL requires an OpenGL 4.1 or newer core profile");
    }

    // set scenefile path
    settings.sceneFilePath = (sceneDirectory() + "/mushroom_forest_instanced.json").toStdString();

    m_devicePixelRatio = this->devicePixelRatio();
    int newW = int(size().width()  * m_devicePixelRatio);
    int newH = int(size().height() * m_devicePixelRatio);

    m_timer = startTimer(1000/60);
    m_elapsedTimer.start();

    glewExperimental = GL_TRUE;
    GLenum err = glewInit();
    if (err != GLEW_OK) {
        throw std::runtime_error(std::string("GLEW initialization failed: ") +
                                 reinterpret_cast<const char *>(glewGetErrorString(err)));
    }
    std::cout << "Initialized GL: Version " << glewGetString(GLEW_VERSION) << std::endl;

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glViewport(0, 0, newW, newH);

    m_shader = ShaderLoader::createShaderProgram(":/shaders/default.vert", ":/shaders/default.frag");
    m_instancedShader = ShaderLoader::createShaderProgram(":/shaders/phong_instanced.vert", ":/shaders/default.frag");
    m_meshes.initialize();
    m_meshes.updateParams(settings.shapeParameter1, settings.shapeParameter2);

    m_post.initialize(newW, newH, defaultFramebufferObject());

    m_particleShader = ShaderLoader::createShaderProgram(":/shaders/particle.vert",
                                                         ":/shaders/particle.frag");

    m_particles.initialize(5000);
    sceneChanged();
}

void Realtime::paintGL() {
    GLint prevFBO, viewport[4];
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFBO);
    glGetIntegerv(GL_VIEWPORT, viewport);
    glBindFramebuffer(GL_FRAMEBUFFER, m_post.getFBO());
    glViewport(0, 0, int(width() * m_devicePixelRatio), int(height() * m_devicePixelRatio));
    // default shader first

    // clear the screen here, using the scene's background color
    const glm::vec3 &bg = renderData.globalData.backgroundColor;
    glClearColor(bg.r, bg.g, bg.b, 1.f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(m_shader);

    // set in shadersetter
    ShaderSetter::setCamera(m_shader, camera.getViewMatrix(),
                            camera.getProjectionMatrix(), glm::vec3(camera.getPosition()));
    ShaderSetter::setGlobals(m_shader, renderData.globalData);
    glUniform1i(glGetUniformLocation(m_shader, "useHDRLighting"), renderData.globalData.useHDRLighting);
    glUniform1f(glGetUniformLocation(m_shader, "depthNear"), settings.depthNear);
    glUniform1f(glGetUniformLocation(m_shader, "depthFar"), settings.depthFar);
    glUniform1f(glGetUniformLocation(m_shader, "depthDim"), settings.depthDim);
    ShaderSetter::setLights(m_shader, renderData.lights);

    drawShapes(renderData.shapes);

    // plants are instanced, so use the instanced shader
    glUseProgram(m_instancedShader);
    ShaderSetter::setCamera(m_instancedShader, camera.getViewMatrix(),
                            camera.getProjectionMatrix(), glm::vec3(camera.getPosition()));
    ShaderSetter::setGlobals(m_instancedShader, renderData.globalData);
    glUniform1i(glGetUniformLocation(m_instancedShader, "useHDRLighting"), renderData.globalData.useHDRLighting);
    ShaderSetter::setLights(m_instancedShader, renderData.lights);
    glUniform1f(glGetUniformLocation(m_instancedShader, "depthNear"), settings.depthNear);
    glUniform1f(glGetUniformLocation(m_instancedShader, "depthFar"), settings.depthFar);
    glUniform1f(glGetUniformLocation(m_instancedShader, "depthDim"), settings.depthDim);

    for (const PlantRenderer &plant : m_plants) {
        plant.paint(m_instancedShader);
    }
    for (const ObjInstance &o : m_objInstances) {
        ShaderSetter::setObject(m_instancedShader, glm::mat4(1.f), o.mat);
        o.inst.paintInstances(o.mesh.vao(), o.mesh.vertexCount());
    }

    // particle shader
    glUseProgram(m_particleShader);
    ShaderSetter::setCamera(m_particleShader, camera.getViewMatrix(),
                            camera.getProjectionMatrix(), glm::vec3(camera.getPosition()));

    const GLboolean blendEnabled = glIsEnabled(GL_BLEND);
    GLint srcRGB, dstRGB, srcAlpha, dstAlpha;
    glGetIntegerv(GL_BLEND_SRC_RGB, &srcRGB);
    glGetIntegerv(GL_BLEND_DST_RGB, &dstRGB);
    glGetIntegerv(GL_BLEND_SRC_ALPHA, &srcAlpha);
    glGetIntegerv(GL_BLEND_DST_ALPHA, &dstAlpha);

    // blending shaders
    // generated with Claude (start)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);   // normal alpha blend so the color does not add onto what is behind
    glDepthMask(GL_FALSE);
    // generated with Claude (end)

    m_particles.paint(m_particleShader);

    glDepthMask(GL_TRUE);
    glBlendFuncSeparate(srcRGB, dstRGB, srcAlpha, dstAlpha);
    glDisable(GL_BLEND);

    glBindVertexArray(0);
    glUseProgram(0);

    glDisable(GL_DEPTH_TEST);
    const GLuint texture = m_post.applyPingPong(m_post.getTexture());
    glBindFramebuffer(GL_FRAMEBUFFER, prevFBO);
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
    m_post.paintTexture(texture, m_post.getPassthroughShader());
    glEnable(GL_DEPTH_TEST);
    if (blendEnabled) glEnable(GL_BLEND);
}

void Realtime::drawShapes(const std::vector<RenderShapeData> &shapes) {
    // for each shape in scene
    for (const RenderShapeData &obj : shapes) {
        // genertaed with Claude (start)
        PrimitiveType type = obj.primitive.type;

        if (type == PrimitiveType::PRIMITIVE_MESH) continue;   // drawn instanced in paintGL

        if (!m_meshes.has(type)) continue;
        // genertaed with Claude (end)

        ShaderSetter::setObject(m_shader, obj.ctm, obj.primitive.material);

        m_meshes.paint(type);
    }
}

void Realtime::resizeGL(int w, int h) {
    m_devicePixelRatio = this->devicePixelRatio();
    int newW = int(size().width()  * m_devicePixelRatio);
    int newH = int(size().height() * m_devicePixelRatio);

    glViewport(0, 0, newW, newH);
    camera.setDimensions(w, h);
    camera.setProjectionMatrix();
    m_post.resize(newW, newH, defaultFramebufferObject());
}

void Realtime::sceneChanged() {
    m_emitters.clear();
    // generated with Claude (start)
    if (!SceneParser::parse(settings.sceneFilePath, renderData)) {
        std::cerr << "Failed to load scene: " << settings.sceneFilePath << std::endl;
        return;
    }
    // generated with Claude (end)

    // particle emitters: every primitive marked "emitter": true
    for (const RenderShapeData &s : renderData.shapes) {
        if (s.primitive.type == PrimitiveType::PRIMITIVE_LSYSTEM) continue; // generated with Claude
        if (!s.primitive.isEmitter) continue;
        m_emitters.push_back({ s.primitive.type,
                              s.ctm,
                              glm::inverse(glm::transpose(glm::mat3(s.ctm))) });
    }

    makeCurrent();
    clearPlants();
    for (auto &o : m_objInstances) { o.mesh.finish(); o.inst.finish(); }
    m_objInstances.clear();

    // generated with Claude (start)
    // meshes: one instanced draw per material, at every placement of the file
    std::map<std::string, std::vector<glm::mat4>> meshPlacements;
    std::map<std::string, SceneMaterial> meshMaterial;
    std::mt19937 meshRng(11);
    for (const RenderShapeData &s : renderData.shapes) {
        if (s.primitive.type != PrimitiveType::PRIMITIVE_MESH) continue;
        meshPlacements[s.primitive.meshfile].push_back(s.ctm);
        meshMaterial.emplace(s.primitive.meshfile, s.primitive.material);
    }
    for (const auto &[file, placed] : meshPlacements) {
        std::vector<MeshPart> parts = loadMeshParts(file);

        // meshes are centered, so vary size around their lowest point to keep them on the floor
        float minY = 0.f;
        for (const MeshPart &mp : parts) {
            for (std::size_t i = 1; i < mp.data.size(); i += 6) minY = std::min(minY, mp.data[i]);
        }
        std::vector<glm::mat4> ctms;
        for (const glm::mat4 &ctm : placed) ctms.push_back(varySize(ctm, meshRng, glm::vec3(0.f, minY, 0.f)));

        for (MeshPart &mp : parts) {
            ObjInstance o;
            o.mesh.initialize();
            o.mesh.upload(mp.data);
            o.inst.initializeInstances(o.mesh.vao(), ctms);
            o.mat = meshMaterial.at(file);
            if (mp.hasKd) o.mat.cAmbient = o.mat.cDiffuse = glm::vec4(mp.kd, 1.f);
            if (mp.hasKs) o.mat.cSpecular = glm::vec4(mp.ks, 1.f);
            if (mp.hasNs) o.mat.shininess = mp.ns;
            m_objInstances.push_back(o);
        }
    }
    // generated with Claude (end)
    buildPlants();

    // set camera
    camera = Camera(renderData.cameraData, size().width(), size().height());

    update();
}

/**
 * @brief rebuild plants whenever plant setting changes
 */
void Realtime::buildPlants() {
    clearPlants();
    m_lastIterations = settings.iterations;
    // reset emitters to just scene emitters
    std::vector<ParticleEmitter> plantEmitters = m_emitters;

    // check for l systems, collecting where each type is placed in the scene
    std::map<LSystemType, std::vector<glm::mat4>> placements;
    std::mt19937 plantRng(7);
    for (const RenderShapeData &s : renderData.shapes) {
        if (s.primitive.type == PrimitiveType::PRIMITIVE_LSYSTEM) {

            LSystemType type;

            // check that l system exists
            if (!LSystems::fromName(s.primitive.lsystem, type)) {
                std::cerr << "Unknown L-system \"" << s.primitive.lsystem << "\"" << std::endl;
                continue;
            }

            placements[type].push_back(varySize(s.ctm, plantRng, glm::vec3(0.f)));
        }
    }

    // generate each type once, drawn at every placement
    for (const auto &[type, ctms] : placements) {

        // generate tree
        LSystemStateManager state;
        const LSystemPreset &preset = LSystems::get(type);
        state.setPreset(preset);

        int clampIterations = std::clamp(settings.iterations, 1, preset.maxIterations);
        state.setIterations(clampIterations);
        state.setPlacement(glm::vec3(0.f), PLANT_HEIGHT);
        state.update();

        // if any leaf emitters, add to list for every placement
        if (preset.leavesSpore) {
            for (const glm::mat4 &placement : ctms) {
                for (const RenderShapeData &leaf : state.getShapes()) {
                    if (leaf.primitive.type != PrimitiveType::PRIMITIVE_SPHERE) continue;
                    glm::mat4 ctm = placement * leaf.ctm;
                    plantEmitters.push_back({ PrimitiveType::PRIMITIVE_SPHERE, ctm,
                                             glm::inverse(glm::transpose(glm::mat3(ctm))) });
                }
            }
        }

        // bake tree once, instanced at each ctm
        m_plants.emplace_back();
        m_plants.back().initialize();
        m_plants.back().bake(state.getShapes(), ctms);
    }
    // set emitters combining scene and plant emitters
    m_particles.setEmitters(plantEmitters);
    std::cout << "particle emitters: " << m_emitters.size() << std::endl;   // temporary check

}

void Realtime::settingsChanged() {
    if (!isValid()) return; // called before initializeGL: GL objects don't exist yet
    camera.setProjectionMatrix();

    this->makeCurrent();
    // update mesh params
    m_meshes.updateParams(settings.shapeParameter1, settings.shapeParameter2);

    for (PostEffect &effect : m_post.m_effects) {
        if (effect.name == "Bloom") effect.enabled = settings.bloomEnabled;
        if (effect.name == "Tone Mapping") effect.enabled = settings.toneMappingEnabled;
        if (effect.name == "ASCII") effect.enabled = settings.asciiEnabled;
    }

    // update lsystem params, rebuild if changed
    if (settings.iterations != m_lastIterations) {
        buildPlants();
    }

    update();
}

void Realtime::clearPlants() {
    for (PlantRenderer &plant : m_plants) {
        plant.finish();     // delete each plant's VAO/VBOs
    }
    m_plants.clear();
}

void Realtime::keyPressEvent(QKeyEvent *event) {
    m_keyMap[Qt::Key(event->key())] = true;
}

void Realtime::keyReleaseEvent(QKeyEvent *event) {
    m_keyMap[Qt::Key(event->key())] = false;
}

void Realtime::mousePressEvent(QMouseEvent *event) {
    if (event->buttons().testFlag(Qt::LeftButton)) {
        m_mouseDown = true;
        m_prev_mouse_pos = glm::vec2(event->position().x(), event->position().y());
    }
}

void Realtime::mouseReleaseEvent(QMouseEvent *event) {
    if (!event->buttons().testFlag(Qt::LeftButton)) {
        m_mouseDown = false;
    }
}

void Realtime::mouseMoveEvent(QMouseEvent *event) {
    if (m_mouseDown) {
        int posX = event->position().x();
        int posY = event->position().y();
        int deltaX = posX - m_prev_mouse_pos.x;
        int deltaY = posY - m_prev_mouse_pos.y;
        m_prev_mouse_pos = glm::vec2(posX, posY);

        float sensitivity = 0.01f;

        glm::vec3 worldAxis = glm::vec3(0., 1., 0.);

        // mouseX
        camera.rotate(worldAxis, -deltaX * sensitivity);

        // mouseY
        glm::vec3 right = glm::normalize(glm::cross(camera.getLook(), camera.getUp()));
        camera.rotate(right, -deltaY * sensitivity);

        update();
    }
}

void Realtime::timerEvent(QTimerEvent *event) {
    int elapsedms   = m_elapsedTimer.elapsed();
    float deltaTime = elapsedms * 0.001f;
    m_elapsedTimer.restart();

    m_particles.update(deltaTime, settings.density, settings.life);

    float speed = 5.0f * deltaTime;

    glm::vec3 look = camera.getLook();
    glm::vec3 up = camera.getUp();
    glm::vec3 right = glm::normalize(glm::cross(look, up));
    glm::vec3 worldUp(0.f, 1.f, 0.f);

    glm::vec3 offset = glm::vec3(0.f);

    if (m_keyMap[Qt::Key_W]) {
        offset += look;
    }
    if (m_keyMap[Qt::Key_S]) {
        offset -= look;
    }
    if (m_keyMap[Qt::Key_A]) {
        offset -= right;
    }
    if (m_keyMap[Qt::Key_D]) {
        offset += right;
    }
    if (m_keyMap[Qt::Key_Space]) {
        offset += worldUp;
    }
    if (m_keyMap[Qt::Key_Control]) {
        offset -= worldUp;
    }

    // if soemthing moves/changes
    if (offset != glm::vec3(0.f)) {
        camera.translate(offset * speed);
    }

    update();
}
