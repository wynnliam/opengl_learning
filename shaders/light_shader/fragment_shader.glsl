#version 330 core

in vec3 normal;
in vec3 frag_pos;

out vec4 frag_color;

uniform vec3 object_color;
uniform vec3 light_color;
uniform vec3 light_pos;
// An optimization: specify the view pos in view space. It makes the
// calculations a little less intuitive. But the tradeoff: you dont
// need this since the view_pos becomes (0, 0, 0).
uniform vec3 view_pos;

float ambient_strength = 0.3;
float specular_strength = 0.5;

void main() {
  vec3 ambient;
  vec3 diffuse;
  float diff_amt;
  vec3 light_dir;
  vec3 n_norm;
  vec3 reflect_dir;
  vec3 result;
  vec3 specular;
  float spec_amt;
  vec3 view_dir;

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

  //
  // Calculate the specular lighting.
  //

  view_dir = normalize(view_pos - frag_pos);
  reflect_dir = reflect(-light_dir, n_norm);
  spec_amt = pow(max(dot(view_dir, reflect_dir), 0.0), 32);
  specular = specular_strength * spec_amt * light_color;

  result = (ambient + diffuse + specular) * object_color;
  frag_color = vec4(result, 1.0);
}
