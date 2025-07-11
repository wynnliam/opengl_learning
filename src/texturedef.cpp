#include "texturedef.h"

#include <iostream>

using namespace std;

bool load_texture(const char* texpath, texturedef& tex) {
  unsigned char* data;
  GLenum data_format;
  int num_channels;
  int tex_width;
  int tex_height;
  unsigned int texture;

  //
  // Like other operations in OpenGL, we generate, bind, do the op, and unbind.
  //

  glGenTextures(1, &texture);
  glBindTexture(GL_TEXTURE_2D, texture);

  //
  // Set the wrapping and filter operations.
  //

  // Note we used to have GL_REPEAT. That's good for opaque repeating textures.
  // but for transparency, we want GL_CLAMP_TO_EDGE.
  // Along the texture s-axis, repeat if over 1.0 or under 0.0.
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  // Along the texture t-axis, repeat if over 1.0 or under 0.0.
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  // When the textured object is far away, use linear mipmaping and sampling.
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  // When textured object is getting close, use linear filtering.
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  //
  // Load the texture data.
  //

  // Note: you must set this to true. Otherwise it will load the image flipped.
  stbi_set_flip_vertically_on_load(true);

  data = stbi_load(texpath, &tex_width, &tex_height, &num_channels, 0);
  if (!data) {
    cout << "failed to load texture" << endl;
    return false;
  }

  if (num_channels == 3) {
    data_format = GL_RGB;
  } else {
    data_format = GL_RGBA;
  }

  //
  // Copy the texture data to the OpenGL texture object.
  //

  glTexImage2D(
    // Do this op on the currently bound texture2d object.
    GL_TEXTURE_2D,
    // Specifies the mipmap level. We are just doing the base.
    0,
    // The format of the texture.
    GL_RGBA,
    // The width of the texture
    tex_width,
    // The height of the texture
    tex_height,
    // Some legacy stuff, always leave at 0.
    0,
    // Format of the source data.
    data_format,
    // The data type of the data.
    GL_UNSIGNED_BYTE,
    // The data itself.
    data
  );

  glGenerateMipmap(GL_TEXTURE_2D);

  //
  // Clean up the loaded data.
  //

  stbi_image_free(data);

  tex.id = texture;
  return true;
}
