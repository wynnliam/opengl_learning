#version 330 core

layout (location = 0) in vec2 pos;
layout (location = 1) in vec2 tex_coords;

out vec2 tex_coords_out;

// NOTE: This is not used in this program, but since it is near-universal to
// all the other programs, we require it.
layout (std140) uniform matrices {
  mat4 view;
  mat4 proj;
};

void main() {
  gl_Position = vec4(pos.x, pos.y, 0.0, 1.0);
  tex_coords_out = tex_coords;
}
