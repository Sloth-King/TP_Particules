#ifndef PARTICLE_H
#define PARTICLE_H
#include <QVector3D>
#include <cmath>
#include <QTime>

struct Particle {
    QVector3D pos;
    float _pad1;
    QVector3D speed;
    float _pad2;
    float age = 0;
    float ageMax = 100;
    QVector2D _pad3;

    void init() {
        pos = QVector3D(0.0, 0.0, 0.0);
        float angle = 2.0 * M_PI * rand() / RAND_MAX;
        float norm = 0.04 * rand() / RAND_MAX;
        speed = QVector3D(norm * cos(angle), norm * sin(angle),
                   rand() / static_cast<float>(RAND_MAX));
        age = 0.0f;
        ageMax = 5.0f + (10.0f * rand() / float(RAND_MAX));
    }

    void animate(float delta) {
        QVector3D gravity = QVector3D(0.0f, 0.0f , 0.5f);
        speed -= gravity * delta;
        pos += speed * delta;

        if (pos[2] < 0.0) {
            speed[2] = -0.8 * speed[2];
            pos[2] = 0.0;
        }
        age += delta;
        if(age >= ageMax) init();
    }
};

#endif // PARTICLE_H
