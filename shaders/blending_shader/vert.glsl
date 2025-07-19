#version 330 core

layout (location = 0) in vec3 pos;
layout (location = 1) in vec2 tex;

out VS_OUT {
  vec2 tex_coord;
} vs_out;

layout (std140) uniform matrices {
  mat4 view;
  mat4 proj;
};

uniform mat4 model;

void main() {
 gl_Position = proj * view * model * vec4(pos, 1.0);
 vs_out.tex_coord = tex;
}

