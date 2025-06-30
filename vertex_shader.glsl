#version 330 core

layout (location = 0) in vec3 pos;
layout (location = 1) in vec3 col;
layout (location = 2) in vec2 tex;

out vec2 tex_coord;
out vec4 vertex_color;

uniform mat4 transform;

void main() {
 gl_Position = transform * vec4(pos.x, pos.y, pos.z, 1.0);

 vertex_color = vec4(col.xyz, 1.0);
 tex_coord = tex;
}
