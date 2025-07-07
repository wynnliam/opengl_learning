#version 330 core

/*
  Demonstrates a light source that is purely directional. This is great
  for modeling something like the sun.
*/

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
  vec3 direction;
  // Light's respective intensity values.
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
};

uniform material obj_material;
uniform light the_light;

// An optimization: specify the view pos in view space. It makes the
// calculations a little less intuitive. But the tradeoff: you dont
// need this since the view_pos becomes (0, 0, 0).
uniform vec3 view_pos;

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

  ambient = vec3(texture(obj_material.diffuse, tex_coords)) * the_light.ambient;

  //
  // Calculate the diffuse lighting.
  //

  // Yucky names...
  n_norm = normalize(normal);
  // Now we remove position factors in calculating light_dir. The calculation
  // normally needs the light direction going from the fragment to the
  // direction. Users would rather specify as a direction from the light
  // source, so we negate to make everyone happy.
  light_dir = normalize(-the_light.direction);
  diff_amt = max(dot(n_norm, light_dir), 0.0);
  diffuse = diff_amt * vec3(texture(obj_material.diffuse, tex_coords)) * the_light.diffuse;

  //
  // Calculate the specular lighting.
  //

  view_dir = normalize(view_pos - frag_pos);
  reflect_dir = reflect(-light_dir, n_norm);
  spec_amt = pow(max(dot(view_dir, reflect_dir), 0.0), obj_material.shininess);
  specular = spec_amt * vec3(texture(obj_material.specular, tex_coords)) * the_light.specular;

  result = ambient + diffuse + specular;
  frag_color = vec4(result, 1.0);
}
