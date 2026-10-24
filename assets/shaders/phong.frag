#version 330 core

// Shader modeli 3D z oświetleniem Phonga (część fragmentowa).
// Kolor = ambient (światło tła) + diffuse (zależne od kąta padania) + specular (połysk).

in vec3  vWorldPos;
in vec3  vNormal;
in float vViewDist;

out vec4 FragColor;

uniform vec3  uColor;       // kolor materiału
uniform float uGlow;        // 0 = pełne oświetlenie, 1 = świeci własnym kolorem (np. pociski)
uniform vec3  uLightDir;    // kierunek DO źródła światła (światło kierunkowe)
uniform vec3  uViewPos;     // pozycja kamery

uniform vec3  uFogColor;
uniform float uFogNear;
uniform float uFogFar;

void main()
{
    vec3 N = normalize(vNormal);
    vec3 L = normalize(uLightDir);
    vec3 V = normalize(uViewPos - vWorldPos);
    vec3 R = reflect(-L, N);                       // kierunek odbitego promienia

    float ambient  = 0.25;
    float diffuse  = max(dot(N, L), 0.0);
    float specular = pow(max(dot(V, R), 0.0), 32.0);

    vec3 lit = uColor * (ambient + 0.75 * diffuse) + vec3(0.6) * specular;
    vec3 color = mix(lit, uColor, uGlow);

    float fog = clamp((vViewDist - uFogNear) / (uFogFar - uFogNear), 0.0, 1.0);
    FragColor = vec4(mix(color, uFogColor, fog), 1.0);
}
