/*
  Implements a basic texture type.
*/

#pragma once

#include "stdafx.h"
#include "stb_image.h"

struct texturedef {
  // The ID of the texture as supplied by OpenGL
  unsigned int id;
};

// Loads a texture from file. We put the result in tex. Returns true on success
// and false on failure.
bool load_texture(const char* texpath, texturedef& tex);
