#version 430

layout (location = 0) in vec2 quadPos;
layout (location = 1) in vec2 aUv;
layout (location = 2) in vec2 instancePos;

out vec2 uv;

uniform vec2 screenSize;
uniform vec2 size;

void main()
{
    vec2 scaledQuadPos = quadPos * (size / screenSize);
    vec2 instanceClipPos = (instancePos / screenSize) * 2.0 - 1.0;

    vec2 world = scaledQuadPos + instanceClipPos;

    gl_Position = vec4(world, 0.0, 1.0);
    uv = aUv;
}
