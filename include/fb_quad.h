#pragma once

float fb_vertices[] = {
  // Position   // Texture  
   1.0f,  1.0f,  1.0f, 1.0f,
   1.0f, -1.0f,  1.0f, 0.0f,
  -1.0f, -1.0f,  0.0f, 0.0f,
  -1.0f,  1.0f,  0.0f, 1.0f,
};

unsigned int fb_indices[] = {
  3, 1, 0,
  3, 2, 1,
};


