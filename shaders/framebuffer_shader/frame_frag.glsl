#version 330 core

out vec4 frag_color;

// So lesson learned. Use explicitly matching names
in vec2 tex_coords_out;

uniform sampler2D screen_tex;

const float offset = 1.0 / 300.0;

void main() {
  frag_color = texture(screen_tex, tex_coords_out);

  // Below: using a basic kernel - I think to sharpen the output.

  /*vec2 offsets[9] = vec2[](
    vec2(-offset,  offset), // top-left
    vec2( 0.0f,    offset), // top-center
    vec2( offset,  offset), // top-right
    vec2(-offset,  0.0f),   // center-left
    vec2( 0.0f,    0.0f),   // center-center
    vec2( offset,  0.0f),   // center-right
    vec2(-offset, -offset), // bottom-left
    vec2( 0.0f,   -offset), // bottom-center
    vec2( offset, -offset)  // bottom-right 
  );

  float kernel[9] = float[](
    -1, -1, -1,
    -1,  9, -1,
    -1, -1, -1
  );

  vec3 samples[9];
  for (int i = 0; i < 9; i++) {
    samples[i] = vec3(texture(screen_tex, tex_coords_out.st + offsets[i]));
  }

  vec3 color = vec3(0.0);
  for (int i = 0; i < 9; i++) {
    color += samples[i] * kernel[i];
  }

  frag_color = vec4(color, 1.0);*/
}
