#version 330 core

out vec4 frag_color;

float ambient_strength = 1.0;

uniform vec3 object_color;
uniform vec3 light_color;

void main() {
  vec3 ambient;
  vec3 result;

  ambient = ambient_strength * light_color;

  result = ambient * object_color;
  frag_color = vec4(result, 1.0);
}
