#include "shaderdef.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

using namespace std;

bool load_shader_program(
  const char* vertex_shader_path,
  const char* frag_shader_path,
  shaderdef& program
) {
  unsigned int fragment_shader;
  char* frag_shader_source;
  unsigned int matrices_block;
  bool result;
  unsigned int shader_program;
  unsigned int vertex_shader;
  char* vertex_shader_source;

  //
  // Load and compile the vertex shader object.
  //

  vertex_shader_source = shader_code_from_file(vertex_shader_path);

  vertex_shader =
    compile_shader_object(vertex_shader_source, GL_VERTEX_SHADER);

  if (vertex_shader == -1) {
    return false;
  }

  delete[] vertex_shader_source;
  vertex_shader_source = NULL;

  //
  // Load and compile the fragment shader object.
  //

  frag_shader_source = shader_code_from_file(frag_shader_path);

  fragment_shader =
    compile_shader_object(frag_shader_source, GL_FRAGMENT_SHADER);

  if (fragment_shader == -1) {
    return false;
  }

  delete[] frag_shader_source;
  frag_shader_source = NULL;

  //
  // Link the shader program together.
  //

  shader_program = link_shader_program(
    vertex_shader,
    fragment_shader
  );

  if (shader_program == -1) {
    return false;
  }

  program.id = shader_program;

  //
  // Now bind the matrices block to point zero for this program.
  //

  glUseProgram(program.id);
  matrices_block = glGetUniformBlockIndex(program.id, "matrices");
  if (matrices_block == GL_INVALID_INDEX) {
    return false;
  }
  // See here how we bind the specific matricies uniform block with
  // the global index 0. This is important when we set up our UBO.
  glUniformBlockBinding(program.id, matrices_block, 0);
  glUseProgram(0);
  program.matrices_block = matrices_block;

  return true;
}

char* shader_code_from_file(const char* file_path) {
  char* buffer;
  string content;
  ifstream file;
  filesystem::path path(file_path);
  size_t sz;

  //
  // Attempt to open the file.
  //

  if (!filesystem::exists(path)) {
    return NULL;
  }

  file.open(path);
  if (!file) {
    return NULL;
  }

  //
  // Now read the contents of the file into a string.
  //

  content.assign(
    istreambuf_iterator<char>(file),
    istreambuf_iterator<char>()
  );

  //
  // Now copy the contents of the string into buffer. Then return the buffer.
  //

  sz = content.size();
  buffer = new char[sz + 1];
  std::copy(content.begin(), content.end(), buffer);
  buffer[sz] = '\0';

  return buffer;
}

int compile_shader_object(
  const char* shader_src,
  const GLenum shader_type 
) {
  char info_log[512];
  int result;
  int shader_object_id;

  //
  // Note the format of the function calls is a little different than what we
  // see in glGenBuffers, etc. Nonetheless, it still follows the create, bind,
  // do operation, unbind pattern.
  //

  shader_object_id = glCreateShader(shader_type);
  glShaderSource(
    shader_object_id,
    1,
    &shader_src,
    NULL
  );
  glCompileShader(shader_object_id);

  glGetShaderiv(shader_object_id, GL_COMPILE_STATUS, &result);
  if (!result) {
    glGetShaderInfoLog(shader_object_id, 512, NULL, info_log);
    cout << "error compiling shader: " << info_log << endl;
    return -1;
  }

  return shader_object_id;
}

int link_shader_program(
  const int vertex_shader_id,
  const int fragment_shader_id
) {
  char info_log[512];
  int result;
  int shader_program;

  //
  // Take the vertex and fragment shader compiled objects, and link them into a
  // shader program. We can think of this as akin to how a program on a
  // computer is compiled: We compile the source code into objects, and then
  // link the objects into a full executable.
  //

  shader_program = glCreateProgram();
  glAttachShader(shader_program, vertex_shader_id);
  glAttachShader(shader_program, fragment_shader_id);
  glLinkProgram(shader_program);

  glGetProgramiv(shader_program, GL_LINK_STATUS, &result);
  if (!result) {
    glGetProgramInfoLog(shader_program, 512, NULL, info_log);
    cout << "error linking shader program: " << info_log << endl;
    return -1;
  }

  // After linking, we've no need for the individual shader objects.
  glDeleteShader(vertex_shader_id);
  glDeleteShader(fragment_shader_id);

  return shader_program;
}

void set_shader_vec3(
  const unsigned int program_id,
  const char* uniform_id,
  const float x,
  const float y,
  const float z
) {
  glm::vec3 val(x, y, z);

  glUniform3fv(
    glGetUniformLocation(program_id, uniform_id),
    1,
    glm::value_ptr(val)
  );
}

void set_shader_vec3(
  const unsigned int program_id,
  const char* uniform_id,
  const glm::vec3& val
) {
  glUniform3fv(
    glGetUniformLocation(program_id, uniform_id),
    1,
    glm::value_ptr(val)
  );
}

void set_shader_float(
  const unsigned int program_id,
  const char* uniform_id,
  const float val
) {
  glUniform1f(
    glGetUniformLocation(program_id, uniform_id),
    val
  );
}

void set_shader_uint(
  const unsigned int program_id,
  const char* uniform_id,
  const unsigned int val
) {
  glUniform1i(
    glGetUniformLocation(program_id, uniform_id),
    val
  );
}

void set_shader_mat4(
  const unsigned int program_id,
  const char* uniform_id,
  const glm::mat4& val
) {
  glUniformMatrix4fv(
    glGetUniformLocation(program_id, uniform_id),
    1,
    GL_FALSE,
    glm::value_ptr(val)
  );
}
