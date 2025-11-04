#include "systemwindow.h"
#include <QMatrix4x4>
#include <QOpenGLShader>
#include <QScreen>
#include <QtMath>
#include <QDebug>
#include <QMouseEvent>
#include <QOpenGLFunctions>
#include <QOpenGLFunctions_4_3_Core>
#include <QDateTime>
#include <QElapsedTimer>
#include <iostream>


void ParticleSystemWindow::initialize() {

    timer = new QElapsedTimer();
    timer->start();

    m_context = new QOpenGLContext(this);
    m_context->create();

    //Switch to OpenGL context
    m_context->makeCurrent(this);
    gl43 = QOpenGLContext::currentContext()->versionFunctions<QOpenGLFunctions_4_3_Core>();
    if (!gl43) {
        qFatal("Impossible to initialize OpenGLFunction 4.3 Core.");
    }
    gl43->initializeOpenGLFunctions();
    srand(static_cast<unsigned int>(QDateTime::currentMSecsSinceEpoch() & 0xFFFFFFFF));

    particles.resize(numParticles);
    for (auto& p : particles) p.init();

    vbo.create();
    /*vbo.bind();
    vbo.allocate(numParticles * 3 * sizeof(GLfloat));
*/
    m_camera.setAspectRatio(width() / float(height()));

    program = new QOpenGLShaderProgram(this);
    program->addShaderFromSourceFile(QOpenGLShader::Vertex, "../shaders/particle.vert");
    program->addShaderFromSourceFile(QOpenGLShader::Geometry, "../shaders/particle.geom");
    program->addShaderFromSourceFile(QOpenGLShader::Fragment, "../shaders/particle.frag");
    program->link();
    program->bind();

    matrixUniform = program->uniformLocation("mvp");

    texture = new QOpenGLTexture(QImage("../data/smoke.png")); // Maybe flipped() idk
    textureUniform = program->uniformLocation("smokeTex");

    texture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
    texture->setMagnificationFilter(QOpenGLTexture::Linear);
    
    computeProgram = new QOpenGLShaderProgram(this);
    computeProgram->addShaderFromSourceFile(QOpenGLShader::Compute, "../shaders/particle.comp");
    computeProgram->link();

    gl43->glGenBuffers(1, &sbo);
    gl43->glBindBuffer(GL_SHADER_STORAGE_BUFFER, sbo);
    gl43->glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(Particle) * numParticles, particles.data(), GL_STATIC_DRAW); 
    gl43->glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, sbo);

    texture->bind(0);
    program->setUniformValue(textureUniform, 0);
    
    glEnable(GL_PROGRAM_POINT_SIZE);
    glPointSize(5.0f);
}

void ParticleSystemWindow::render() {

    float delta = (timer->restart())/1000.0f;
    // std::cout << delta << std::endl;

    const qreal retinaScale = devicePixelRatio();
    glViewport(0, 0, width() * retinaScale, height() * retinaScale);
    glEnable(GL_DEPTH_TEST);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(1.f, 1.0f, 1.0f, 1.0f);


    // For CPU particles only 

    // particlePositions.clear();
    // particlePositions.reserve(numParticles * 3);
    // for (auto& p : particles) {
    //     p.animate(delta);
    //     particlePositions.push_back(p.pos.x());
    //     particlePositions.push_back(p.pos.y());
    //     particlePositions.push_back(p.pos.z());
    // }


    // vbo.bind();
    // vbo.allocate(particlePositions.data(), particlePositions.size() * sizeof(GLfloat) * 3);
    // glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
    // glEnableVertexAttribArray(0);

    texture->bind();

    // 
    computeProgram->bind();
    computeProgram->setUniformValue("deltaTime" , delta);
    gl43->glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, sbo);
    GLuint numGroups = (numParticles + 255) / 256;
    gl43 -> glDispatchCompute(numGroups, 1, 1);

    // Wait for everything to compute so it doesnt explode   
    gl43->glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);
    computeProgram->release();

    program->bind();
    
    QMatrix4x4 mvp = m_camera.projectionMatrix() * m_camera.viewMatrix();
    program->setUniformValue(matrixUniform, mvp);

    glDrawArrays(GL_POINTS, 0, numParticles);

    program->release();

}


