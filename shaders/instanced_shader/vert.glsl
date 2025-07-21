#version 330 core

/*
  In our demo, we will make a sort of "asteroid" field of cubes using
  GLSL as our demo of instancing. It will use the cube data as found
  in include/cube.h
*/

// The position of the next vertex.
layout (location = 0) in vec3 pos;
// The color of the next vertex.
layout (location = 1) in vec3 col;
// The texture coordinate of the next vertex.
layout (location = 2) in vec2 tex;
// The normal vector of the next vertex. Not used
// in this demo.
layout (location = 3) in vec3 nrm;
// The per-instnace (so every 36 vertices) model matrix to transform
// this "asteroid" into world space.
layout (location = 4) in mat4 model;

out vec2 f_tex_coords;
out vec3 f_color;

layout (std140) uniform matrices {
  mat4 view;
  mat4 proj;
};

void main() {
  gl_Position = proj * view * model * vec4(pos, 1.0);
  f_tex_coords = tex;
  f_color = col;
}
