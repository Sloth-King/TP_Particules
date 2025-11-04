#ifndef SYSTEMWINDOW_H
#define SYSTEMWINDOW_H

#include "openglwindow.h"

#include <QOpenGLShaderProgram>
#include <QOpenGLBuffer>
#include <QOpenGLTexture>
#include <QElapsedTimer>

#include "particle.h"

class ParticleSystemWindow : public OpenGLWindow {
public:
    using OpenGLWindow::OpenGLWindow;

    void initialize() override;
    void render() override;
    ~ParticleSystemWindow()
    {
        delete program;
    }


private:
    std::vector<Particle> particles;
    std::vector<GLfloat> particlePositions;

    QOpenGLBuffer vbo;
    GLuint sbo;  

    QOpenGLShaderProgram* program = nullptr;

    QOpenGLShaderProgram* computeProgram = nullptr;

    GLint matrixUniform = -1;

    const int numParticles = 2000;

    GLint textureUniform = -1;
    QOpenGLTexture *texture = nullptr;

    QElapsedTimer *timer;

};


#endif // SYSTEMWINDOW_H
