#pragma once

float quad_vertices[] = {
  // Position             // Texture  
  // Front Face
   0.5f,  0.5f,  0.0f,     1.0f, 1.0f,
   0.5f, -0.5f,  0.0f,     1.0f, 0.0f,
  -0.5f, -0.5f,  0.0f,     0.0f, 0.0f,
  -0.5f,  0.5f,  0.0f,     0.0f, 1.0f,
};

unsigned int quad_indices[] = {
  0, 1, 3,
  1, 2, 3,
};
