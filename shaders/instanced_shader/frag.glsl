#version 330 core

in vec2 f_tex_coords;
in vec3 f_color;

out vec4 frag_color;

uniform sampler2D tex_sampler;

void main() {
  vec4 tex_sample = texture(tex_sampler, f_tex_coords);
  frag_color = tex_sample * vec4(f_color, 1.0);
}
