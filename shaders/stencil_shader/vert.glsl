#version 330 core

layout (location = 0) in vec3 pos;
// These aren't used, but we keep so we needn't fuss with the model data.
layout (location = 1) in vec3 col;
layout (location = 2) in vec2 tex;
layout (location = 3) in vec3 nrm;

layout (std140) uniform matrices {
  mat4 view;
  mat4 proj;
};

uniform mat4 model;

void main() {
  gl_Position = proj * view * model * vec4(pos, 1.0);
}

