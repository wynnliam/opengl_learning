#version 330 core

in vec4 vertex_color;
in vec2 tex_coord;

out vec4 frag_color;

uniform sampler2D t1;
uniform sampler2D t2;

void main() {
  vec4 tex1_sample = texture(t1, tex_coord);
  vec4 tex2_sample = texture(t2, tex_coord);
  frag_color = mix(tex1_sample, tex2_sample, 0.2) * vertex_color;
}
