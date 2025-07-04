#pragma once

// Defines our vertices. Note they are 36 vertices, each with an
// x, y, and z coordinate. Furthermore, they are in model space coordinates. A
// vertex shader might transform objects in another space to these, but all
// stages after the vertex stage, I believe expect normalized device
// coordinates.
//
// One thing to note: we only give data for four vertices. GPU
// will interopolate data between points (called fragment interpolation)
float vertices[] = {
  // Position           // Color            // Texture     // Normal
  // Front Face
   0.5f,  0.5f,  0.5f,   1.0f, 1.0f, 1.0f,   1.0f, 1.0f,    0.0f,  0.0f,  1.0f,
   0.5f, -0.5f,  0.5f,   1.0f, 1.0f, 1.0f,   1.0f, 0.0f,    0.0f,  0.0f,  1.0f,
  -0.5f, -0.5f,  0.5f,   1.0f, 1.0f, 1.0f,   0.0f, 0.0f,    0.0f,  0.0f,  1.0f,
  -0.5f,  0.5f,  0.5f,   1.0f, 1.0f, 1.0f,   0.0f, 1.0f,    0.0f,  0.0f,  1.0f,
  // Back Face
   0.5f,  0.5f, -0.5f,   1.0f, 1.0f, 1.0f,   0.0f, 1.0f,    0.0f,  0.0f, -1.0f,
   0.5f, -0.5f, -0.5f,   1.0f, 1.0f, 1.0f,   0.0f, 0.0f,    0.0f,  0.0f, -1.0f,
  -0.5f, -0.5f, -0.5f,   1.0f, 1.0f, 1.0f,   1.0f, 0.0f,    0.0f,  0.0f, -1.0f,
  -0.5f,  0.5f, -0.5f,   1.0f, 1.0f, 1.0f,   1.0f, 1.0f,    0.0f,  0.0f, -1.0f,
  // Right Face
   0.5f,  0.5f,  0.5f,   1.0f, 1.0f, 1.0f,   0.0f, 1.0f,    1.0f,  0.0f,  0.0f,
   0.5f, -0.5f,  0.5f,   1.0f, 1.0f, 1.0f,   0.0f, 0.0f,    1.0f,  0.0f,  0.0f,
   0.5f, -0.5f, -0.5f,   1.0f, 1.0f, 1.0f,   1.0f, 0.0f,    1.0f,  0.0f,  0.0f,
   0.5f,  0.5f, -0.5f,   1.0f, 1.0f, 1.0f,   1.0f, 1.0f,    1.0f,  0.0f,  0.0f,
  // Left Face
  -0.5f,  0.5f,  0.5f,   1.0f, 1.0f, 1.0f,   1.0f, 1.0f,   -1.0f,  0.0f,  0.0f,
  -0.5f, -0.5f,  0.5f,   1.0f, 1.0f, 1.0f,   1.0f, 0.0f,   -1.0f,  0.0f,  0.0f,
  -0.5f, -0.5f, -0.5f,   1.0f, 1.0f, 1.0f,   0.0f, 0.0f,   -1.0f,  0.0f,  0.0f,
  -0.5f,  0.5f, -0.5f,   1.0f, 1.0f, 1.0f,   0.0f, 1.0f,   -1.0f,  0.0f,  0.0f,
  // Top Face
   0.5f,  0.5f, -0.5f,   1.0f, 1.0f, 1.0f,   1.0f, 1.0f,    0.0f,  1.0f,  0.0f,
   0.5f,  0.5f,  0.5f,   1.0f, 1.0f, 1.0f,   1.0f, 0.0f,    0.0f,  1.0f,  0.0f,
  -0.5f,  0.5f, -0.5f,   1.0f, 1.0f, 1.0f,   0.0f, 1.0f,    0.0f,  1.0f,  0.0f,
  -0.5f,  0.5f,  0.5f,   1.0f, 1.0f, 1.0f,   0.0f, 0.0f,    0.0f,  1.0f,  0.0f,
  // Bottom Face
   0.5f, -0.5f,  0.5f,   1.0f, 1.0f, 1.0f,   1.0f, 1.0f,    0.0f, -1.0f,  0.0f,
   0.5f, -0.5f, -0.5f,   1.0f, 1.0f, 1.0f,   1.0f, 0.0f,    0.0f, -1.0f,  0.0f,
  -0.5f, -0.5f,  0.5f,   1.0f, 1.0f, 1.0f,   0.0f, 1.0f,    0.0f, -1.0f,  0.0f,
  -0.5f, -0.5f, -0.5f,   1.0f, 1.0f, 1.0f,   0.0f, 0.0f,    0.0f, -1.0f,  0.0f,
};

// To draw our triangles, we use indices to look up the particular vertices.
// This saves on space since we store all vertices exactly once, and give this
// to the GPU to look up the vertices and render them as triangles.
// Note that these indices aren't random. For each face, I want them in
// counter clockwise order, relative to you looking directly at the face.
unsigned int indices[] = {
  // Front face
  0, 1, 3,
  1, 2, 3,
  // Back face
  4, 7, 5,
  7, 6, 5,
  // Right face
  8, 9, 10,
  8, 10, 11,
  // Left face
  12, 13, 14,
  12, 14, 15,
  // Top face
  16, 17, 18,
  17, 18, 19,
  // Bottom face
  20, 21, 22,
  21, 22, 23
};
