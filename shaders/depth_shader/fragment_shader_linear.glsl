#version 330 core

out vec4 frag_color;

float near = 0.1;
float far = 100.0;

float linearize_depth(const float depth) {
  float z;

  z = depth * 2.0 - 1.0;

  return (2.0 * near * far) / (far + near - z * (far - near));
}

void main() {
  float depth;

  depth = linearize_depth(gl_FragCoord.z) / far);

  frag_color = vec4(vec3(depth), 1.0);
}

