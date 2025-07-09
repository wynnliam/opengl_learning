#version 330 core

#define NUM_POINT_LIGHTS  4

in vec3 normal;
in vec3 frag_pos;
in vec2 tex_coords;

out vec4 frag_color;

struct material {
  sampler2D diffuse;
  sampler2D specular;
  float shininess;
};

struct directional_light {
  vec3 direction;
  // Light's respective intensity values.
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
};

struct point_light {
  vec3 pos;
  // Point light values.
  float constant;
  float linear;
  float quadratic;
  // Light's respective intensity values.
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
};

struct spot_light {
  vec3 pos;
  vec3 dir;
  float cutoff;
  float outer_cutoff;
  // Point light values.
  float constant;
  float linear;
  float quadratic;
  // Light's respective intensity values.
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
};

// An optimization: specify the view pos in view space. It makes the
// calculations a little less intuitive. But the tradeoff: you dont
// need this since the view_pos becomes (0, 0, 0).
uniform vec3 view_pos;

uniform material obj_material;

uniform directional_light dir_light;
uniform point_light point_lights[NUM_POINT_LIGHTS];
uniform spot_light flashlight;

vec3 calc_dir_light(directional_light d, vec3 norm, vec3 view_dir) {
  vec3 ambient;
  float diff;
  vec3 diffuse;
  vec3 reflect_dir;
  float spec;
  vec3 specular;

  vec3 light_dir = normalize(-d.direction);

  diff = max(dot(norm, light_dir), 0.0);
  reflect_dir = reflect(-light_dir, norm);
  spec = pow(max(dot(view_dir, reflect_dir), 0.0), obj_material.shininess);

  ambient = d.ambient * vec3(texture(obj_material.diffuse, tex_coords));
  diffuse = d.diffuse * diff * vec3(texture(obj_material.diffuse, tex_coords));
  specular = d.specular * spec * vec3(texture(obj_material.specular, tex_coords));

  return ambient + diffuse + specular;
}

vec3 calc_point_light(point_light p, vec3 norm, vec3 frag_pos, vec3 view_dir) {
  vec3 ambient;
  float attenuation;
  float at_denom;
  float at_lin;
  float at_qdr;
  float diff;
  vec3 diffuse;
  float distance;
  vec3 light_dir;
  vec3 reflect_dir;
  float spec;
  vec3 specular;

  light_dir = normalize(p.pos - frag_pos);

  diff = max(dot(norm, light_dir), 0.0);
  reflect_dir = reflect(-light_dir, norm);
  spec = pow(max(dot(view_dir, reflect_dir), 0.0), obj_material.shininess);

  distance = length(p.pos - frag_pos);
  at_lin = p.linear * distance;
  at_qdr = p.quadratic * (distance * distance);
  at_denom = p.constant + at_lin + at_qdr;
  attenuation = 1.0 / at_denom;

  ambient = p.ambient * vec3(texture(obj_material.diffuse, tex_coords));
  diffuse = p.diffuse * diff * vec3(texture(obj_material.diffuse, tex_coords));
  specular = p.specular * spec * vec3(texture(obj_material.specular, tex_coords));

  ambient *= attenuation;
  diffuse *= attenuation;
  specular *= attenuation;

  return ambient + diffuse + specular;
}

vec3 calc_spot_light(spot_light s, vec3 norm, vec3 frag_pos, vec3 view_dir) {
  vec3 ambient;
  float atten_denom;
  float atten_linear;
  float atten_quadr;
  float attenuation;
  float diff_amt;
  vec3 diffuse;
  float dist;
  float epsilon;
  float intensity;
  vec3 light_dir;
  vec3 reflect_dir;
  float spec_amt;
  vec3 specular;
  float theta;

  //
  // Calculate spotlight theta.
  //

  light_dir = normalize(s.pos - frag_pos);
  theta = dot(light_dir, normalize(-s.dir));
  epsilon = s.cutoff - s.outer_cutoff;
  intensity = clamp((theta - s.outer_cutoff) / epsilon, 0.0, 1.0);

  //
  // Calculate attenuation.
  //

  dist = length(s.pos - frag_pos);
  atten_linear = s.linear * dist;
  atten_quadr = s.quadratic * (dist * dist);
  atten_denom = s.constant + atten_linear + atten_quadr;
  attenuation = 1.0 / atten_denom;

  //
  // Calculate the ambient lighting.
  //

  ambient = vec3(texture(obj_material.diffuse, tex_coords)) * s.ambient;

  //
  // Calculate the diffuse lighting.
  //

  diff_amt = max(dot(norm, light_dir), 0.0);
  diffuse = diff_amt * vec3(texture(obj_material.diffuse, tex_coords)) * s.diffuse;

  //
  // Calculate the specular lighting.
  //

  reflect_dir = reflect(-light_dir, norm);
  spec_amt = pow(max(dot(view_dir, reflect_dir), 0.0), obj_material.shininess);
  specular = spec_amt * vec3(texture(obj_material.specular, tex_coords)) * s.specular;

  //
  // Apply spotlight intensity.
  //

  diffuse *= intensity;
  specular *= intensity;

  //
  // Apply attenuation
  //

  ambient *= attenuation;
  diffuse *= attenuation;
  specular *= attenuation;

  return ambient + diffuse + specular;
}

void main() {
  int i;
  vec3 norm;
  vec3 result;
  vec3 view_dir;

  norm = normalize(normal);
  view_dir = normalize(view_pos - frag_pos);

  result = calc_dir_light(dir_light, norm, view_dir);
  for (i = 0; i < NUM_POINT_LIGHTS; i++) {
    result += calc_point_light(point_lights[i], norm, frag_pos, view_dir);
  } 

  result += calc_spot_light(flashlight, norm, frag_pos, view_dir);

  frag_color = vec4(result, 1.0);
}
