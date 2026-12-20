#version 330 core
layout (location=0) in vec4 vertexAttributes;
uniform vec4 PosScale;
uniform vec4 sectors;
uniform int stage;
out vec2 uv;

void main ()
{
gl_Position.xyzw = vec4 ((vertexAttributes.x+PosScale.x)*PosScale.z, 
						(vertexAttributes.y+PosScale.y)*PosScale.w, 
						0,1);
uv.xy = vertexAttributes.zw;
uv.x/=sectors.x;
uv.y/=sectors.y;
uv.x+=sectors.z;
uv.t+=sectors.w;

}