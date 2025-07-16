#version 330 core

layout (location = 0) in vec3 pos;
layout (location = 1) in vec2 tex;

out VS_OUT {
  vec2 tex_coord;
} vs_out;

uniform mat4 model;
uniform mat4 view;
uniform mat4 proj;

void main() {
 gl_Position = proj * view * model * vec4(pos, 1.0);
 vs_out.tex_coord = tex;
}

