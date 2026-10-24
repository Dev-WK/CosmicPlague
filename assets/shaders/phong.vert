#version 330 core

// Shader modeli 3D z oświetleniem Phonga (część wierzchołkowa).

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

uniform mat4 uModel;        // model -> świat
uniform mat4 uView;         // świat -> kamera
uniform mat4 uProjection;   // kamera -> ekran (perspektywa)

out vec3  vWorldPos;
out vec3  vNormal;
out float vViewDist;

void main()
{
    vec4 worldPos = uModel * vec4(aPos, 1.0);
    vWorldPos = worldPos.xyz;

    // Normalną trzeba przekształcić macierzą normalnych, żeby skalowanie modelu jej nie zepsuło.
    vNormal = mat3(transpose(inverse(uModel))) * aNormal;

    vec4 viewPos = uView * worldPos;
    vViewDist = length(viewPos.xyz);
    gl_Position = uProjection * viewPos;
}
