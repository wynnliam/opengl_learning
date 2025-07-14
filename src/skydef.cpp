#include "skydef.h"

#include <iostream>

using namespace std;

bool load_skydef(const char* cubepath[6], skydef& sky) {
  unsigned int cube_id;
  unsigned char* data;
  GLenum data_format;
  unsigned int i;
  int num_channels;
  int tex_h;
  int tex_w;

  //
  // Generating and setting the texture data is much like we did with the
  // texturedef except we need to do it 6 times.
  //

  glGenTextures(1, &cube_id);
  glBindTexture(GL_TEXTURE_CUBE_MAP, cube_id);

  stbi_set_flip_vertically_on_load(false);

  //
  // Load the texture data, and set each target orientation.
  //

  for (i = 0; i < 6; i++) {
    data = stbi_load(
      cubepath[i],
      &tex_w,
      &tex_h,
      &num_channels,
      0
    );

    if (num_channels == 3) {
      data_format = GL_RGB;
    } else {
      data_format = GL_RGBA;
    }

    glTexImage2D(
      // Note how the target is a specific face of the cubemap.
      GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
      0,
      // Given this is for a skybox, we of course have no need for transparency
      GL_RGB,
      tex_w,
      tex_h,
      0,
      data_format,
      GL_UNSIGNED_BYTE,
      data
    );
  }

  //
  // A cubemap is like any other texture, so we still need to specify the
  // filtering methods.
  //

  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  // Note the new vector along Z, I think.
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

  sky.id = cube_id; 

  return true;
}
