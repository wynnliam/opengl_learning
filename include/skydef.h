/*
  Implements a basic cubemap type. This is how we'd do a skybox for example.
*/

#pragma once

#include "stdafx.h"
#include "stb_image.h"

struct skydef {
  unsigned int id;
};

// This is exceedingly unprincipled, but the order the textures are
// loaded is according to the following comment:
//
// 0 - Right
// 1 - Left
// 2 - Top
// 3 - Bottom
// 4 - Front
// 5 - Back
//
// I could make enums or pass in a struct with the right members but the truth
// is I am a bum.
bool load_skydef(const char* cubepath[6], skydef& sky);
