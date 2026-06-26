#include "PixelBackground.h"

#include <QOpenGLShader>
#include <QResource>
#include <QFile>
#include <QCoreApplication>
#include <cmath>

PixelBackground::PixelBackground(QWidget *parent)
    : QOpenGLWidget(parent)
{
    // Continuous rendering at 60fps
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, [this]() {
        update();
    });
    m_timer->start(16); // ~60fps
}

PixelBackground::~PixelBackground()
{
    makeCurrent();
    m_vbo.destroy();
    m_vao.destroy();
    doneCurrent();
}

void PixelBackground::setSpeed(float speed)
{
    m_speed = speed;
}

void PixelBackground::setPixelScale(int scale)
{
    m_pixelScale = static_cast<float>(scale);
}

void PixelBackground::setPalette(int set)
{
    m_paletteSet = set;
}

void PixelBackground::triggerFlash(float durationMs)
{
    m_flashEnd = m_time + durationMs / 1000.0f;
}

void PixelBackground::setPulse(float value)
{
    m_pulse = value;
}

void PixelBackground::initializeGL()
{
    initializeOpenGLFunctions();

    // Fullscreen quad vertices (NDC)
    float vertices[] = {
        -1.0f, -1.0f,
         1.0f, -1.0f,
        -1.0f,  1.0f,
         1.0f,  1.0f
    };

    m_vao.create();
    m_vao.bind();

    m_vbo.create();
    m_vbo.bind();
    m_vbo.allocate(vertices, sizeof(vertices));

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);

    m_vbo.release();
    m_vao.release();

    buildShaders();
}

void PixelBackground::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}

void PixelBackground::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT);

    if (!m_program || !m_program->isLinked())
        return;

    m_program->bind();
    m_vao.bind();

    // Time — increment by frame delta
    m_time += 0.016f;  // approximate 60fps frame time

    m_program->setUniformValue("uTime", m_time);
    m_program->setUniformValue("uResolution", QVector2D(width(), height()));
    m_program->setUniformValue("uSpeed", m_speed);

    // Calculate pixel scale so the virtual resolution is ~160x90
    float ps = std::max(2.0f, std::min(width(), height()) / 90.0f);
    m_program->setUniformValue("uPixelScale", ps);
    m_program->setUniformValue("uPaletteSet", m_paletteSet);

    // Flash effect: if flash is active, modulate with a pulse
    float flash = 0.0f;
    if (m_flashEnd > m_time) {
        float t = (m_flashEnd - m_time) / 1.5f; // typical flash duration 1.5s
        flash = t * 0.3f;  // max 0.3 overlay
    }

    // We don't have a flash uniform in the shader currently — skip for now
    // (Can be added as uAccent uniform later)

    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    m_vao.release();
    m_program->release();
}

void PixelBackground::buildShaders()
{
    // Load shader source from resource files
    auto loadShader = [](const QString &path) -> QString {
        QFile file(path);
        if (file.open(QIODevice::ReadOnly))
            return file.readAll();
        return QString();
    };

    // Try resource path first, then filesystem
    QString vertSrc = loadShader(":/shaders/background.vert");
    QString fragSrc = loadShader(":/shaders/background.frag");

    // Fallback: load from filesystem relative to app dir
    if (vertSrc.isEmpty())
        vertSrc = loadShader(QCoreApplication::applicationDirPath() + "/../resources/shaders/background.vert");
    if (fragSrc.isEmpty())
        fragSrc = loadShader(QCoreApplication::applicationDirPath() + "/../resources/shaders/background.frag");

    // Another fallback for build directory
    if (vertSrc.isEmpty())
        vertSrc = loadShader(QCoreApplication::applicationDirPath() + "/../../resources/shaders/background.vert");
    if (fragSrc.isEmpty())
        fragSrc = loadShader(QCoreApplication::applicationDirPath() + "/../../resources/shaders/background.frag");

    if (vertSrc.isEmpty() || fragSrc.isEmpty())
        return;

    m_program = std::make_unique<QOpenGLShaderProgram>();

    QOpenGLShader *vert = new QOpenGLShader(QOpenGLShader::Vertex, m_program.get());
    vert->compileSourceCode(vertSrc);

    QOpenGLShader *frag = new QOpenGLShader(QOpenGLShader::Fragment, m_program.get());
    frag->compileSourceCode(fragSrc);

    m_program->addShader(vert);
    m_program->addShader(frag);

    // Bind attribute location for GLSL 120 compatibility
    m_program->bindAttributeLocation("position", 0);
    m_program->link();
}
