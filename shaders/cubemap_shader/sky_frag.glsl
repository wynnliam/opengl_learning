#version 330 core

in vec3 tex_dir;

out vec4 frag_color;

uniform samplerCube cubemap;

void main() {
  frag_color = texture(cubemap, tex_dir); 
}

