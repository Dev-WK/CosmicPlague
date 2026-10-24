#version 330 core

// Shader jednokolorowy - używany do rysowania siatki (linii).

layout (location = 0) in vec3 aPos;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out float vViewDist;   // odległość od kamery - potrzebna do mgły

void main()
{
    vec4 viewPos = uView * uModel * vec4(aPos, 1.0);
    vViewDist = length(viewPos.xyz);
    gl_Position = uProjection * viewPos;
}
