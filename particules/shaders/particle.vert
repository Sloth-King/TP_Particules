#version 430

struct Particle {
    vec3 pos;
    float _pad1;
    vec3 speed;
    float _pad2;
    float age;
    float ageMax;
    vec2 _pad3; 
};

layout(std430, binding = 0) buffer ParticleBuffer{
    Particle particles[];
};

uniform mat4 mvp;

// Si utilisation du temps
uniform float time = 0;

out vec3 initialVertPos;

void main(void)
{

    uint id = gl_VertexID;

    vec3 position = particles[id].pos;

    // Position 3D gardée sur le GPU et envoyée au geometry shader
    initialVertPos = position + vec3(0, 0, -0.05) * time;
    
    // Position dans le viewport
    gl_Position = mvp * vec4(initialVertPos, 1.0);
}