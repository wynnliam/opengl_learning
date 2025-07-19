#version 330 core

layout (location = 0) in vec3 pos;
// Note that these two aren't used in this shader program (for now),
// but are still defined since our model contains them.
layout (location = 1) in vec3 col;
layout (location = 2) in vec2 tex;
// Normal vector used for diffuse lighting calculation
layout (location = 3) in vec3 nrm;

out vec3 normal;
// World space location of the fragment. Needed to compute diffuse lighting.
out vec3 frag_pos;
out vec2 tex_coords;

uniform mat4 model;

layout (std140) uniform matrices {
  mat4 view;
  mat4 proj;
};

void main() {
  gl_Position = proj * view * model * vec4(pos, 1.0);
  frag_pos = vec3(model * vec4(pos, 1.0));
  // Inversion is very costly, and should be done on CPU probably.
  normal = mat3(transpose(inverse(model))) * nrm;
  tex_coords = tex;
}
