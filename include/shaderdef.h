/*
  A simple manager for loading, compiling, and handling shaders.
*/

#pragma once

#include "stdafx.h"

struct shaderdef {
  // The shader program ID, as given by OpenGL.
  unsigned int id;
  // Used to bind View/Proj UBO to this program. The View/Proj UBO is
  // near-universal
  unsigned int matrices_block;
};

// Compiles and links a shader program. This requires the path to a vertex
// shader and a fragment shader. On success, return true. Otherwise, return
// false.
bool load_shader_program(
  const char* vertex_shader_path,
  const char* frag_shader_path,
  shaderdef& program
);

// Loads the source code of a given shader file into memory and returns a
// pointer to it. On any fail, return NULL. It will be your responsibility to
// free the pointer returned from this function.
char* shader_code_from_file(const char* file_path);

// Given a shader's source code, compile into an unlinked object, and return
// the object id. You can use this to compile several shader objects, and then
// link them into a final shader program. Return -1 on any errors.
int compile_shader_object(
  const char* shader_src,
  const GLenum shader_type 
);

// Links the vertex and fragment shader objects into a full shader program. We
// return the id of the shader program on success, and -1 on fail. Note that
// the vertex and fragment shader programs ARE DELETED in this!
int link_shader_program(
  const int vertex_shader_id,
  const int fragment_shader_id
);

void set_shader_vec3(
  const unsigned int program_id,
  const char* uniform_id,
  const float x,
  const float y,
  const float z
);

void set_shader_vec3(
  const unsigned int program_id,
  const char* uniform_id,
  const glm::vec3& val
);

void set_shader_float(
  const unsigned int program_id,
  const char* uniform_id,
  const float val
);

void set_shader_uint(
  const unsigned int program_id,
  const char* uniform_id,
  const unsigned int val
);

void set_shader_mat4(
  const unsigned int program_id,
  const char* uniform_id,
  const glm::mat4& val
); 
