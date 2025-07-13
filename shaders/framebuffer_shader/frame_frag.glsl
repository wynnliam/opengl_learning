#version 330 core

out vec4 frag_color;

// So lesson learned. Use explicitly matching names
in vec2 tex_coords_out;

uniform sampler2D screen_tex;

void main() {
  float avg;

  frag_color = texture(screen_tex, tex_coords_out);
  avg = 0.2126 * frag_color.r + 0.7152 * frag_color.g + 0.0722 * frag_color.b;
  frag_color = vec4(avg, avg, avg, 1.0);
}
