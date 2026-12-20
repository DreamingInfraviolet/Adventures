#version 330 core
#extension GL_ARB_texture_rectangle : enable
out vec4 color;
in vec2 uv;
uniform sampler2DRect tex;

void main ()
{
color = texture2DRect (tex, uv);
}