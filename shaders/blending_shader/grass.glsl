#version 330 core

in vec2 tex_coord;

out vec4 frag_color;

uniform sampler2D grass;

void main() {
  vec4 tex_val = texture(grass, tex_coord);

  // Omitting this with enabling blend funcs still works.
  //if (tex_val.a < 0.1) {
  //  discard;
  //}

  frag_color = tex_val;
}

