#version 330 core

layout (location = 0) in vec3 pos;

out vec3 tex_dir;

uniform mat4 sky_view;

layout (std140) uniform matrices {
  // Note: the view doesn't actually get used here. But the benefit is we get
  // the UBO for all our programs.
  mat4 view;
  mat4 proj;
};

void main() {
  tex_dir = pos;
  gl_Position = proj * sky_view * vec4(pos, 1.0);
}

