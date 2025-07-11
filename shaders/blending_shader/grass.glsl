#version 330 core

in vec2 tex_coord;

out vec4 frag_color;

uniform sampler2D grass;

void main() {
  frag_color = texture(grass, tex_coord);
}

