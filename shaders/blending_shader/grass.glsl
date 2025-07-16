#version 330 core

out vec4 frag_color;

uniform sampler2D grass;

in VS_OUT {
  vec2 tex_coord;
} fs_in;

void main() {
  vec4 tex_val = texture(grass, fs_in.tex_coord);

  // Omitting this with enabling blend funcs still works.
  //if (tex_val.a < 0.1) {
  //  discard;
  //}

  frag_color = tex_val;
}

