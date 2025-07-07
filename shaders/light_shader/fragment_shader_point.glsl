#version 330 core

in vec3 normal;
in vec3 frag_pos;
in vec2 tex_coords;

out vec4 frag_color;

struct material {
  sampler2D diffuse;
  sampler2D specular;
  float shininess;
};

struct light {
  vec3 pos;
  // Light's respective intensity values.
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
  // Point light values.
  float constant;
  float linear;
  float quadratic;
};

uniform material obj_material;
uniform light the_light;

// An optimization: specify the view pos in view space. It makes the
// calculations a little less intuitive. But the tradeoff: you dont
// need this since the view_pos becomes (0, 0, 0).
uniform vec3 view_pos;

void main() {
  vec3 ambient;
  float attenuation;
  float atten_denom;
  float atten_linear;
  float atten_quadr;
  vec3 diffuse;
  float diff_amt;
  float dist;
  vec3 light_dir;
  vec3 n_norm;
  vec3 reflect_dir;
  vec3 result;
  vec3 specular;
  float spec_amt;
  vec3 view_dir;

  //
  // Calculate attenuation.
  //

  dist = length(the_light.pos - frag_pos);
  atten_linear = the_light.linear * dist;
  atten_quadr = the_light.quadratic * (dist * dist);
  atten_denom = the_light.constant + atten_linear + atten_quadr;
  attenuation = 1.0 / atten_denom;

  //
  // Calculate the ambient lighting.
  //

  ambient = vec3(texture(obj_material.diffuse, tex_coords)) * the_light.ambient;

  //
  // Calculate the diffuse lighting.
  //

  // Yucky names...
  n_norm = normalize(normal);
  light_dir = normalize(the_light.pos - frag_pos);
  diff_amt = max(dot(n_norm, light_dir), 0.0);
  diffuse = diff_amt * vec3(texture(obj_material.diffuse, tex_coords)) * the_light.diffuse;

  //
  // Calculate the specular lighting.
  //

  view_dir = normalize(view_pos - frag_pos);
  reflect_dir = reflect(-light_dir, n_norm);
  spec_amt = pow(max(dot(view_dir, reflect_dir), 0.0), obj_material.shininess);
  specular = spec_amt * vec3(texture(obj_material.specular, tex_coords)) * the_light.specular;

  //
  // Apply attenuation
  //

  ambient *= attenuation;
  diffuse *= attenuation;
  specular *= attenuation;

  result = ambient + diffuse + specular;
  frag_color = vec4(result, 1.0);
}
