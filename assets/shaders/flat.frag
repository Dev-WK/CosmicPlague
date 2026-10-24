#version 330 core

in float vViewDist;
out vec4 FragColor;

uniform vec3  uColor;
uniform vec3  uFogColor;   // kolor tła - dalekie linie "rozpuszczają się" w horyzoncie
uniform float uFogNear;
uniform float uFogFar;

void main()
{
    float fog = clamp((vViewDist - uFogNear) / (uFogFar - uFogNear), 0.0, 1.0);
    FragColor = vec4(mix(uColor, uFogColor, fog), 1.0);
}
