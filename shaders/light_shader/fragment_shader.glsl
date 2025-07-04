#version 330 core

in vec3 normal;
in vec3 frag_pos;

out vec4 frag_color;

uniform vec3 object_color;
uniform vec3 light_color;
uniform vec3 light_pos;

float ambient_strength = 1.0;

void main() {
  vec3 ambient;
  vec3 diffuse;
  float diff_amt;
  vec3 light_dir;
  vec3 n_norm;
  vec3 result;

  //
  // Calculate the ambient lighting.
  //

  ambient = ambient_strength * light_color;

  //
  // Calculate the diffuse lighting.
  //

  // Yucky names...
  n_norm = normalize(normal);
  light_dir = normalize(light_pos - frag_pos);
  diff_amt = max(dot(n_norm, light_dir), 0.0);
  diffuse = diff_amt * light_color;

  result = (ambient + diffuse) * object_color;
  frag_color = vec4(result, 1.0);
}
