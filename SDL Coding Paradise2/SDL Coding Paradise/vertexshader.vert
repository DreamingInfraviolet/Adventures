#version 330 core
layout (location=0) in vec4 vertexAttributes;
uniform mat3 MVMatrix;
out vec2 uv;

void main ()
{
gl_Position.xyzw = vec4 ((vec3(vertexAttributes.xy,1)*MVMatrix).xy,0,1);
uv.xy = vertexAttributes.zw;
}