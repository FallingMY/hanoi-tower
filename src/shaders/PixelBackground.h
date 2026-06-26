#ifndef PIXELBACKGROUND_H
#define PIXELBACKGROUND_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLBuffer>
#include <QOpenGLVertexArrayObject>
#include <QTimer>
#include <memory>

class PixelBackground : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    explicit PixelBackground(QWidget *parent = nullptr);
    ~PixelBackground();

    void setSpeed(float speed);
    void setPixelScale(int scale);
    void setPalette(int set);
    void triggerFlash(float durationMs);
    void setPulse(float value);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

private:
    void buildShaders();

    std::unique_ptr<QOpenGLShaderProgram> m_program;
    QOpenGLBuffer m_vbo;
    QOpenGLVertexArrayObject m_vao;

    float m_time = 0.0f;
    float m_speed = 1.0f;
    float m_pixelScale = 6.0f;
    int m_paletteSet = 0;
    float m_flashEnd = 0.0f;  // timestamp when flash ends
    float m_pulse = 0.0f;

    QTimer *m_timer = nullptr;
};

#endif // PIXELBACKGROUND_H
