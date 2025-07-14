#version 330 core

layout (location = 0) in vec3 pos;

out vec3 tex_dir;

uniform mat4 projection;
uniform mat4 view;

void main() {
  tex_dir = pos;
  gl_Position = projection * view * vec4(pos, 1.0);
}

