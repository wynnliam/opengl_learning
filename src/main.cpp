#include "cube.h"
#include "fb_quad.h"
#include "quad.h"
#include "skydef.h"
#include "stdafx.h"
#include "shaderdef.h"
#include "texturedef.h"

#include <cmath>
#include <iostream>
#include <map>
#include <random>

using namespace std;

const int NUM_ASTEROIDS = 1000;

struct cameradef {
  glm::vec3 pos;
  glm::vec3 forward;
  glm::vec3 up;
  glm::vec3 right;
};

cameradef camera;

float delta_time = 0.0f;
float last_time = 0.0f;
float last_mouse_x = 400.0f;
float last_mouse_y = 300.0f;
float cam_yaw = 0.0f;
float cam_pitch = 0.0f;
bool first_mouse = true;
float fov = 45.0f;

float skybox_verts[] = {
    // positions          
    -1.0f,  1.0f, -1.0f,
    -1.0f, -1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,

    -1.0f, -1.0f,  1.0f,
    -1.0f, -1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f,  1.0f,
    -1.0f, -1.0f,  1.0f,

     1.0f, -1.0f, -1.0f,
     1.0f, -1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,

    -1.0f, -1.0f,  1.0f,
    -1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f, -1.0f,  1.0f,
    -1.0f, -1.0f,  1.0f,

    -1.0f,  1.0f, -1.0f,
     1.0f,  1.0f, -1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
    -1.0f,  1.0f,  1.0f,
    -1.0f,  1.0f, -1.0f,

    -1.0f, -1.0f, -1.0f,
    -1.0f, -1.0f,  1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,
    -1.0f, -1.0f,  1.0f,
     1.0f, -1.0f,  1.0f
};

glm::vec3 cube_positions[] = {
  glm::vec3( 0.0f,  0.0f,  0.0f),
  glm::vec3( 2.0f,  5.0f, -15.0f),
  glm::vec3(-1.5f, -2.2f, -2.5f),
  glm::vec3(-3.8f, -2.0f, -12.3f),
  glm::vec3( 2.4f, -0.4f, -3.5f),
  glm::vec3(-1.7f,  3.0f, -7.5f),
  glm::vec3( 1.3f, -2.0f, -2.5f),
  glm::vec3( 1.5f,  2.0f, -2.5f),
  glm::vec3( 1.5f,  0.2f, -1.5f),
  glm::vec3(-1.3f,  1.0f, -1.5f)
};

glm::vec3 point_light_positions[] = {
  glm::vec3(0.7f, 0.2f, 2.0f),
  glm::vec3(2.3f, -3.3f, 4.0f),
  glm::vec3(-4.0f, -2.0f, -12.0f),
  glm::vec3(0.0f, 0.0f, -3.0f),
};

glm::vec3 vegetation_positions[] = {
  glm::vec3(-1.5f,  0.0f, -0.48f),
  glm::vec3( 1.5f,  0.0f,  0.51f),
  glm::vec3( 0.0f,  0.0f,  0.7f),
  glm::vec3(-0.3f,  0.0f, -2.3f),
  glm::vec3( 0.5f,  0.0f, -0.6f),
};

const char* sky_box_texure_paths[6] = {
  "./skybox/right.png",
  "./skybox/left.png",
  "./skybox/top.png",
  "./skybox/bottom.png",
  "./skybox/front.png",
  "./skybox/back.png",
};

// When the user resizes the window, we invoke this callback to reset the
// viewport.
void framebuffer_size_callback(
  GLFWwindow* window,
  int width,
  int height
);

// A simple handler for any GLFW input events.
void process_input(GLFWwindow* window);

void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double offsetx, double offsety);

// A tiny playground for vectors and matrices.
void glm_demo();

void create_astroid_mats(vector<glm::mat4>& asteroid_model_mats);

int main() {
  unsigned int asteroid_ebo;
  unsigned int asteroid_inst_vbo;
  vector<glm::mat4> asteroid_model_mats;
  texturedef asteroid_texture;
  unsigned int asteroid_vao;
  unsigned int asteroid_vbo;
  shaderdef border_shader;
  float curr_time;
  unsigned int ebo;
  unsigned int frame_buffer_object;
  unsigned int frame_buffer_rbo;
  unsigned int frame_buffer_texture;
  unsigned int frame_buffer_vao;
  unsigned int frame_buffer_vbo;
  unsigned int frame_buffer_ebo;
  shaderdef grass_shader;
  texturedef grass_tex;
  unsigned int i;
  shaderdef instanced_shader;
  // TODO: Clean up light vars. We're experimenting with different light types
  // for the moment.
  glm::vec3 light_ambient;
  glm::vec3 light_color;
  glm::vec3 light_dir;
  glm::vec3 light_diffuse;
  glm::vec3 light_source;
  shaderdef light_source_shader;
  glm::vec3 light_specular;
  float light_point_constant;
  float light_point_linear;
  float light_point_quadratic;
  bool loaded_shader_program;
  glm::mat4 mat_model;
  glm::mat4 mat_proj;
  glm::mat4 mat_view;
  glm::mat4 mat_view_sky;
  float next_grass_dist;
  int num_supported_vert_attribs;
  glm::vec3 object_position;
  shaderdef post_process_shader;
  int result;
  unsigned int vao;
  unsigned int vbo;
  unsigned int quad_ebo;
  unsigned int quad_vao;
  unsigned int quad_vbo; 
  const float radius = 10.0f;
  shaderdef shader;
  skydef sky;
  unsigned int sky_vao;
  unsigned int sky_vbo;
  shaderdef sky_shader;
  map<float, glm::vec3> sorted_grass_positions;
  texturedef spec_tex;
  texturedef tex;
  unsigned int ubo_matrices;
  GLFWwindow* window;

  glm_demo();

  //
  // Initialize GLFW, and create an OpenGL context + Window.
  //

  glfwInit();
  // Note the OpenGL style. Here we want OpenGL 3.3, since this is what the
  // tutorial uses.
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  // Specifies Core-profile, which GLAD only has that
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  window = glfwCreateWindow(800, 600, "Hello OpenGL", NULL, NULL);
  if (window == NULL) {
    cout << "Failed to create GLFW window" << endl;
    glfwTerminate();
    return -1;
  }

  // The tutorial doesn't explain, but this must be where we make the OpenGL
  // context.
  glfwMakeContextCurrent(window);

  // This forces the mouse to stay in the center of the window (unless
  // we lose focus).
  glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
  // On mouse event use this call back
  glfwSetCursorPosCallback(window, mouse_callback);
  // Set scroll event
  glfwSetScrollCallback(window, scroll_callback);

  //
  // Now set up GLAD. This function loads all the OpenGL function pointers so
  // we can actually use OpenGL. However, it can't magically get OS and driver
  // sepcific functions for you. So we give it glfwGetProcAddress, which
  // resolves specific function names in a platform-agnostic way.
  //

  result = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
  if (!result) {
    cout << "Failed to initialize GLAD" << endl;
    return -1;
  }

  //
  // Now we do OpenGL-specific initialization needed to start drawing.
  //

  // Set the viewport size and location. The first two arguments are the
  // coordinates of the lower-left corner. The last two arguments are the width
  // and height of the window. So in our case, the viewport (where we render
  // to) is the whole window, but this needn't always be the case.
  //
  // OpenGL deals in what are called "Normalized Device Coordinates". They are
  // values where x is from -1 (left) to 1 (right), and y is -1 (bottom) to 1
  // (top), and z is from -1 (near) to 1 (far). We translate these coordinates
  // of 0 to 800 along X, and 0 to 600 along Y. What would (-0.5, 0.5) map to?
  // that would be (200, 450)
  glViewport(0, 0, 800, 600);

  // On user resizing of window, invoke this function.
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

  //
  // Tells us how many vertex attributes are supported by the hardware. OpenGL
  // supports at least 16.
  //

  glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &num_supported_vert_attribs);
  cout << "max num vertex attributes: " << num_supported_vert_attribs << endl;

  //
  // Create the frame buffer object. Like other OpenGL objects, we follow the
  // create - bind - operation - unbind pattern.
  //

  glGenFramebuffers(1, &frame_buffer_object);
  glBindFramebuffer(GL_FRAMEBUFFER, frame_buffer_object);

  //
  // Create a framebuffer texture attachment. I could easily add this code to
  // the texturedef api. But for the purpose of this tutorial, let's do it
  // here.
  //

  glGenTextures(1, &frame_buffer_texture);
  glBindTexture(GL_TEXTURE_2D, frame_buffer_texture);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

  // Note: If you want to rener your whole screen to a texture of a smaller or
  // larger size, you need to call glViewport again (before rendering to your
  // framebuffer) with the new dimensions of your texture. Otherwise, render
  // commands will only fill part of the texture.
  glTexImage2D(
    GL_TEXTURE_2D,
    0,
    GL_RGBA,
    800,
    600,
    0,
    GL_RGBA,
    GL_UNSIGNED_BYTE,
    NULL
  );

  // Now that we created the texture, the last thing we need to do is actually
  // attach it to the framebuffer
  glFramebufferTexture2D(
    // Type of framebuffer: draw, read, or both
    GL_FRAMEBUFFER,
    // The attachment,
    GL_COLOR_ATTACHMENT0,
    // The type of texture we are attaching,
    GL_TEXTURE_2D,
    // The actual texture id
    frame_buffer_texture,
    // Mipmap level.
    0
  );

  //
  // Now set up our renderbuffer object.
  //

  glGenRenderbuffers(1, &frame_buffer_rbo);
  glBindRenderbuffer(GL_RENDERBUFFER, frame_buffer_rbo);
  glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, 800, 600);
  glFramebufferRenderbuffer(
    GL_FRAMEBUFFER,
    GL_DEPTH_STENCIL_ATTACHMENT,
    GL_RENDERBUFFER,
    frame_buffer_rbo
  );

  // We check if our framebuffer is incomplete like so. It might be wise
  // to check the actual value returned by glCheckFramebufferStatus to see what
  // specifically might be the problem.
  if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
    cout << "framebuffer incomplete" << endl;
    return -1;
  }

  // Without this call, rendering is targeting our frame_buffer_object. This
  // will cause off-screen rendering. Good for post-processing, but not for
  // actual rendering.
  glBindFramebuffer(GL_FRAMEBUFFER, 0);

  //
  // Load the skybox cubemap.
  //

  if (!load_skydef(sky_box_texure_paths, sky)) {
    cout << "failed to load skybox" << endl;
    return -1;
  }

  //
  // Load the asteroid texture.
  //

  if (!load_texture("./vision.png", asteroid_texture)) {
    cout << "failed to load asteroid texture" << endl;
    return -1;
  }

  //
  // Load the texture
  //

  if (!load_texture("./transparent_window.png", grass_tex)) {
    cout << "failed to load grass texture" << endl;
    return -1;
  }

  if (!load_texture("./container.png", tex)) {
    cout << "failed to load texture" << endl;
    return -1;
  }

  if (!load_texture("./container_specular.png", spec_tex)) {
    cout << "failed to load specular texture" << endl;
    return -1;
  }

  //
  // Load the instanced shader.
  //

  loaded_shader_program = load_shader_program(
    "./shaders/instanced_shader/vert.glsl",
    "./shaders/instanced_shader/frag.glsl",
    instanced_shader
  );

  if (!loaded_shader_program) {
    cout << "failed to load instanced shader program" << endl;
    return -1;
  }

  glUseProgram(instanced_shader.id);
  set_shader_uint(instanced_shader.id, "tex_sampler", 0);

  //
  // Load the skybox shader.
  //

  loaded_shader_program = load_shader_program(
    "./shaders/cubemap_shader/sky_vert.glsl",
    "./shaders/cubemap_shader/sky_frag.glsl",
    sky_shader
  );

  if (!loaded_shader_program) {
    cout << "failed to load skybox shader program" << endl;
    return -1;
  }

  glUseProgram(sky_shader.id);
  set_shader_uint(sky_shader.id, "cubemap", 0);

  //
  // Load the framebuffer post process shader program
  //

  loaded_shader_program = load_shader_program(
    "./shaders/framebuffer_shader/frame_vert.glsl",
    "./shaders/framebuffer_shader/frame_frag.glsl",
    post_process_shader
  );

  if (!loaded_shader_program) {
    cout << "failed to load post-process shader program" << endl;
    return -1;
  }

  glUseProgram(post_process_shader.id);
  set_shader_uint(post_process_shader.id, "screen_tex", 0);

  //
  // Load the grass shader program.
  //

  loaded_shader_program = load_shader_program(
    "./shaders/blending_shader/vert.glsl",
    "./shaders/blending_shader/grass.glsl",
    grass_shader
  );

  if (!loaded_shader_program) {
    cout << "failed to load grass shader program" << endl;
    return -1;
  }

  glUseProgram(grass_shader.id);
  set_shader_uint(grass_shader.id, "grass", 0);

  //
  // Load the border shader program.
  //

  loaded_shader_program = load_shader_program(
    "./shaders/stencil_shader/vert.glsl",
    "./shaders/stencil_shader/border.glsl",
    border_shader
  );

  if (!loaded_shader_program) {
    cout << "failed to load border shader program" << endl;
    return -1;
  }

  //
  // Load the light source shader program
  //

  loaded_shader_program = load_shader_program(
    "./shaders/light_shader/vertex_shader.glsl",
    "./shaders/light_shader/light_source.glsl",
    light_source_shader
  );

  if (!loaded_shader_program) {
    cout << "failed to load light source shader program" << endl;
    return -1;
  }

  glUseProgram(light_source_shader.id);
  set_shader_vec3(light_source_shader.id, "light_color", 1.0f, 1.0f, 0.0f);

  //
  // Load the shader program.
  //

  loaded_shader_program = load_shader_program(
    "./shaders/light_shader/vertex_shader.glsl",
    "./shaders/light_shader/fragment_shader_total.glsl",
    shader
  );

  if (!loaded_shader_program) {
    cout << "failed to build shader program" << endl;
    return -1;
  }

  glUseProgram(shader.id);

  set_shader_vec3(shader.id, "dir_light.direction", -0.2f, -1.0f, -0.3f);
  set_shader_vec3(shader.id, "dir_light.ambient", 0.05f, 0.05f, 0.05f);
  set_shader_vec3(shader.id, "dir_light.diffuse", 0.4f, 0.4f, 0.4f);
  set_shader_vec3(shader.id, "dir_light.specular", 0.5f, 0.5f, 0.5f);

  set_shader_float(shader.id, "point_lights[0].constant", 1.0f);
  set_shader_float(shader.id, "point_lights[0].linear", 0.09f);
  set_shader_float(shader.id, "point_lights[0].quadratic", 0.032f);
  set_shader_vec3(shader.id, "point_lights[0].pos", 0.7f, 0.2f, 2.0f);
  set_shader_vec3(shader.id, "point_lights[0].ambient", 0.05f, 0.05f, 0.05f);
  set_shader_vec3(shader.id, "point_lights[0].diffuse", 0.8f, 0.8f, 0.8f);
  set_shader_vec3(shader.id, "point_lights[0].specular", 1.0f, 1.0f, 1.0f);

  set_shader_float(shader.id, "point_lights[1].constant", 1.0f);
  set_shader_float(shader.id, "point_lights[1].linear", 0.09f);
  set_shader_float(shader.id, "point_lights[1].quadratic", 0.032f);
  set_shader_vec3(shader.id, "point_lights[1].pos", 2.3f, -3.3f, 4.0f);
  set_shader_vec3(shader.id, "point_lights[1].ambient", 0.05f, 0.05f, 0.05f);
  set_shader_vec3(shader.id, "point_lights[1].diffuse", 0.8f, 0.8f, 0.8f);
  set_shader_vec3(shader.id, "point_lights[1].specular", 1.0f, 1.0f, 1.0f);

  set_shader_float(shader.id, "point_lights[2].constant", 1.0f);
  set_shader_float(shader.id, "point_lights[2].linear", 0.09f);
  set_shader_float(shader.id, "point_lights[2].quadratic", 0.032f);
  set_shader_vec3(shader.id, "point_lights[2].pos", -4.0f, -2.0f, -12.0f);
  set_shader_vec3(shader.id, "point_lights[2].ambient", 0.05f, 0.05f, 0.05f);
  set_shader_vec3(shader.id, "point_lights[2].diffuse", 0.8f, 0.8f, 0.8f);
  set_shader_vec3(shader.id, "point_lights[2].specular", 1.0f, 1.0f, 1.0f);

  set_shader_float(shader.id, "point_lights[3].constant", 1.0f);
  set_shader_float(shader.id, "point_lights[3].linear", 0.09f);
  set_shader_float(shader.id, "point_lights[3].quadratic", 0.032f);
  set_shader_vec3(shader.id, "point_lights[3].pos", 0.0f, 0.0f, -3.0f);
  set_shader_vec3(shader.id, "point_lights[3].ambient", 0.05f, 0.05f, 0.05f);
  set_shader_vec3(shader.id, "point_lights[3].diffuse", 0.8f, 0.8f, 0.8f);
  set_shader_vec3(shader.id, "point_lights[3].specular", 1.0f, 1.0f, 1.0f);

  // Note we probably want to set these in the loop. Realistically you wouldm
  // but our goal here isn't to make the most efficient rendering engine. It
  // is to learn OpenGL.

  // Set the material diffuse, specular, and shininess
  set_shader_uint(shader.id, "obj_material.diffuse", 0);
  set_shader_uint(shader.id, "obj_material.specular", 1);
  set_shader_float(shader.id, "obj_material.shininess", 32.0f);

  //
  // Now set up our view/proj UBO.
  //

  glGenBuffers(1, &ubo_matrices);
  glBindBuffer(GL_UNIFORM_BUFFER, ubo_matrices);
  glBufferData(
    GL_UNIFORM_BUFFER,
    2 * sizeof(glm::mat4),
    NULL,
    GL_STATIC_DRAW
  );
  glBindBuffer(GL_UNIFORM_BUFFER, 0);
  // Here we now associate ubo_matrices with binding point 0.
  glBindBufferRange(
    GL_UNIFORM_BUFFER,
    0,
    ubo_matrices,
    0,
    2 * sizeof(glm::mat4)
  );

  //
  // Set up our model, view, and projection matrices and add them to the
  // shader.
  //

  mat_model = glm::mat4(1.0f);
  mat_model = glm::rotate(
    mat_model,
    glm::radians(0.0f), glm::vec3(1.0f, 0.0f, 0.0f)
  );

  mat_view = glm::mat4(1.0f);
  // Note that we are translating the scene in the reverse direction of where
  // we want to move.
  mat_view = glm::translate(mat_view, glm::vec3(0.0f, 0.0f, -3.0f));

  mat_proj = glm::perspective(
    glm::radians(45.0f),
    800.0f / 600.0f,
    0.1f,
    100.0f
  );

  // Note: I've decided to keep these here for now, but realistically all three
  // of these would be set each update.
  set_shader_mat4(shader.id, "model", mat_model);

  //
  // Create the skybox cube.
  //

  glGenVertexArrays(1, &sky_vao);
  glBindVertexArray(sky_vao);

  glGenBuffers(1, &sky_vbo);
  glBindBuffer(GL_ARRAY_BUFFER, sky_vbo);
  glBufferData(
    GL_ARRAY_BUFFER,
    sizeof(skybox_verts),
    skybox_verts,
    GL_STATIC_DRAW
  );
  glVertexAttribPointer(
    0,
    3,
    GL_FLOAT,
    GL_FALSE,
    3 * sizeof(float),
    (void*)0
  );
  glEnableVertexAttribArray(0);

  //
  // Create the post-process quad.
  //

  glGenVertexArrays(1, &frame_buffer_vao);
  glBindVertexArray(frame_buffer_vao);

  glGenBuffers(1, &frame_buffer_vbo);
  glGenBuffers(1, &frame_buffer_ebo);
  glBindBuffer(GL_ARRAY_BUFFER, frame_buffer_vbo);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, frame_buffer_ebo);

  glBufferData(
    GL_ARRAY_BUFFER,
    sizeof(fb_vertices),
    fb_vertices,
    GL_STATIC_DRAW
  );

  glBufferData(
    GL_ELEMENT_ARRAY_BUFFER,
    sizeof(fb_indices),
    fb_indices,
    GL_STATIC_DRAW
  );

  glVertexAttribPointer(
    0,
    2,
    GL_FLOAT,
    GL_FALSE,
    4 * sizeof(float),
    (void*)0
  );

  glVertexAttribPointer(
    1,
    2,
    GL_FLOAT,
    GL_FALSE,
    4 * sizeof(float),
    (void*)(2 * sizeof(float))
  );

  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);

  //glBindBuffer(GL_ARRAY_BUFFER, 0);
  //glBindVertexArray(0);
  //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

  //
  // Create the triangle's VAO. When bound while doing below VBO work, the VBO
  // + attribute data is associated with the VAO. Then, all we need to do is
  // the VAO and do our call.
  //

  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);

  //
  // Create the triangle's VBO and EBO. Note this object pattern is universal
  // across all of OpenGL.
  //

  glGenBuffers(1, &vbo);
  glGenBuffers(1, &ebo);

  // GL_ARRAY_BUFFER: buffer type of a vertex buffer object.
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

  // Copies the vertex data into the buffer's memory.
  // For the last arg:
  // * GL_STREAM_DRAW: Data is set once and used by the GPU a few times at most
  // * GL_STATIC_DRAW: Data is set once and used many times
  // * GL_DYNAMIC_DRAW: The data is changed a lot and used many times.
  glBufferData(
    GL_ARRAY_BUFFER,
    sizeof(vertices),
    vertices,
    GL_STATIC_DRAW
  );

  glBufferData(
    GL_ELEMENT_ARRAY_BUFFER,
    sizeof(indices),
    indices,
    GL_STATIC_DRAW
  );

  // Specifies to OpenGL how to parse the vertices position data for each
  // vertex.
  glVertexAttribPointer(
    // The attribute for which this applies.
    0,
    // The number of components per vertex
    3,
    // The type the data is.
    GL_FLOAT,
    // Whether the data should be normalized or not. I don't really know what
    // this means.
    GL_FALSE,
    // The size in bytes we move from one piece of vertex data to the next.
    11 * sizeof(float),
    // An offset applied to the starting index. When I have texture data or
    // other things in my shader, I would use this to index those particular
    // params. So offset 0 is for the position, then offset 2 might be for
    // a texture coordinate, and so on.
    (void*)0
  );

  // Do the same for the color data
  glVertexAttribPointer(
    1,
    3,
    GL_FLOAT,
    GL_FALSE,
    11 * sizeof(float),
    // We start at index 3 for the RGB data. Note this index is in bytes
    (void*)(3 * sizeof(float))
  );

  // Do the same for the texture data.
  glVertexAttribPointer(
    2,
    2,
    GL_FLOAT,
    GL_FALSE,
    11 * sizeof(float),
    (void*)(6 * sizeof(float))
  );

  // Do the same for the normal data.
  glVertexAttribPointer(
    3,
    3,
    GL_FLOAT,
    GL_FALSE,
    11 * sizeof(float),
    (void*)(8 * sizeof(float))
  );

  // Takes the atribute location as an argument. This enables the specific
  // attribute in the shader at location 0. I do not know why OpenGL disables
  // attributes
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(2);
  glEnableVertexAttribArray(3);

  // You an unbind the array buffer, but not the element buffer. You can only
  // do that after unbinding the VAO. This is because the bound element buffer
  // object is stored in the VAO. So keep EBO bound until VAO is unbound.
  //glBindBuffer(GL_ARRAY_BUFFER, 0);
  ////glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

  //glBindVertexArray(0);
  //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

  //
  // Now set up the quad object. It will be just like we did above.
  //

  glGenVertexArrays(1, &quad_vao);
  glBindVertexArray(quad_vao);

  glGenBuffers(1, &quad_vbo);
  glGenBuffers(1, &quad_ebo);

  glBindBuffer(GL_ARRAY_BUFFER, quad_vbo);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, quad_ebo);

  glBufferData(
    GL_ARRAY_BUFFER,
    sizeof(quad_vertices),
    quad_vertices,
    GL_STATIC_DRAW
  );

  glBufferData(
    GL_ELEMENT_ARRAY_BUFFER,
    sizeof(quad_indices),
    quad_indices,
    GL_STATIC_DRAW
  );

  glVertexAttribPointer(
    0,
    3,
    GL_FLOAT,
    GL_FALSE,
    5 * sizeof(float),
    (void*)0
  );

  glVertexAttribPointer(
    1,
    2,
    GL_FLOAT,
    GL_FALSE,
    5 * sizeof(float),
    (void*)(3 * sizeof(float))
  );

  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);

  //
  // Now set up our asteroids. Note the similarities and differences from the
  // steps above
  //

  //unsigned int asteroid_ebo;
  //unsigned int asteroid_vao;
  //unsigned int asteroid_vbo;

  glGenVertexArrays(1, &asteroid_vao);
  glBindVertexArray(asteroid_vao);
  glGenBuffers(1, &asteroid_vbo);
  glGenBuffers(1, &asteroid_ebo);

  glBindBuffer(GL_ARRAY_BUFFER, asteroid_vbo);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, asteroid_ebo);

  glBufferData(
    GL_ARRAY_BUFFER,
    sizeof(vertices),
    vertices,
    GL_STATIC_DRAW
  );

  glBufferData(
    GL_ELEMENT_ARRAY_BUFFER,
    sizeof(indices),
    indices,
    GL_STATIC_DRAW
  );

  glVertexAttribPointer(
    0,
    3,
    GL_FLOAT,
    GL_FALSE,
    11 * sizeof(float),
    (void*)0
  );

  glVertexAttribPointer(
    1,
    3,
    GL_FLOAT,
    GL_FALSE,
    11 * sizeof(float),
    (void*)(3 * sizeof(float))
  );

  glVertexAttribPointer(
    2,
    2,
    GL_FLOAT,
    GL_FALSE,
    11 * sizeof(float),
    (void*)(6 * sizeof(float))
  );

  glVertexAttribPointer(
    3,
    3,
    GL_FLOAT,
    GL_FALSE,
    11 * sizeof(float),
    (void*)(8 * sizeof(float))
  );

  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
  glEnableVertexAttribArray(2);

  create_astroid_mats(asteroid_model_mats);

  glGenBuffers(1, &asteroid_inst_vbo);
  glBindBuffer(GL_ARRAY_BUFFER, asteroid_inst_vbo);
  glBufferData(
    GL_ARRAY_BUFFER,
    sizeof(glm::mat4) * NUM_ASTEROIDS,
    asteroid_model_mats.data(),
    GL_STATIC_DRAW
  );
  glEnableVertexAttribArray(4);
  glVertexAttribPointer(
    4,
    4,
    GL_FLOAT,
    GL_FALSE,
    sizeof(glm::mat4),
    (void*)0
  );
  glEnableVertexAttribArray(5);
  glVertexAttribPointer(
    5,
    4,
    GL_FLOAT,
    GL_FALSE,
    sizeof(glm::mat4),
    (void*)(sizeof(glm::vec4))
  );
  glEnableVertexAttribArray(6);
  glVertexAttribPointer(
    6,
    4,
    GL_FLOAT,
    GL_FALSE,
    sizeof(glm::mat4),
    (void*)(2 * sizeof(glm::vec4))
  );
  glEnableVertexAttribArray(7);
  glVertexAttribPointer(
    7,
    4,
    GL_FLOAT,
    GL_FALSE,
    sizeof(glm::mat4),
    (void*)(3 * sizeof(glm::vec4))
  );

  glVertexAttribDivisor(4, 1);
  glVertexAttribDivisor(5, 1);
  glVertexAttribDivisor(6, 1);
  glVertexAttribDivisor(7, 1);

  glBindBuffer(GL_ARRAY_BUFFER, 0);

  //
  // Initialize the camera.
  //

  camera.pos = glm::vec3(0.0f, 0.0f, 3.0f);
  camera.forward = glm::vec3(0.0f, 0.0f, -1.0f);
  camera.up = glm::vec3(0.0f, 1.0f, 0.0f);
  camera.right = glm::normalize(
    glm::cross(camera.forward, camera.up)
  );

  //
  // At this point, we can start the render loop.
  //

  while (!glfwWindowShouldClose(window)) {
    // Update the time vals
    curr_time = glfwGetTime();
    delta_time = curr_time - last_time;
    last_time = curr_time;

    // This is where we process inputs and handle callbacks accordingly.
    glfwPollEvents();
    // Once we poll events, we can check specific keys and inputs.
    process_input(window);

    // Update view matrix using camera.
    mat_view = glm::lookAt(
      camera.pos,
      camera.pos + camera.forward,
      camera.up
    );

    // Update the view matrix using the fov
    mat_proj = glm::perspective(
      glm::radians(fov),
      800.0f / 600.0f,
      0.1f,
      100.0f
    );

    // Set up our UBO for the view and proj matrices.
    glBindBuffer(GL_UNIFORM_BUFFER, ubo_matrices);
    // View
    glBufferSubData(
      GL_UNIFORM_BUFFER,
      0,
      sizeof(glm::mat4),
      glm::value_ptr(mat_view)
    );
    // Proj
    glBufferSubData(
      GL_UNIFORM_BUFFER,
      sizeof(glm::mat4),
      sizeof(glm::mat4),
      glm::value_ptr(mat_proj)
    );
    glBindBuffer(GL_UNIFORM_BUFFER, 0);

    // FIRST RENDER PASS
    glBindFramebuffer(GL_FRAMEBUFFER, frame_buffer_object);

    // You could set these once (except stencil test given our use of it), but
    // sometimes you actually want to disable it. My suggestion is to set it
    // per-shader. Or try to group shaders by if you need it or not.
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_STENCIL_TEST);
    glEnable(GL_BLEND);
    glEnable(GL_CULL_FACE);
    glDisable(GL_FRAMEBUFFER_SRGB);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Set the clear color and then clear the window.
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

    // Render the skybox. Needs to happen first since we draw everything else
    // on top of it.
    glDepthMask(GL_FALSE);
    glStencilMask(0x00);
    glDisable(GL_CULL_FACE);
    glUseProgram(sky_shader.id);
    // Essentially removes translation, scale, rotation from view
    mat_view_sky = glm::mat4(glm::mat3(mat_view));
    set_shader_mat4(sky_shader.id, "sky_view", mat_view_sky);
    glBindVertexArray(sky_vao);
    // TODO: Do I need active texture?
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, sky.id);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glStencilMask(0xFF);
    glDepthMask(GL_TRUE);

    // Draw the asteroids
    glUseProgram(instanced_shader.id);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, asteroid_texture.id);
    glBindVertexArray(asteroid_vao);
    glDrawElementsInstanced(
      GL_TRIANGLES,
      36,
      GL_UNSIGNED_INT,
      0,
      NUM_ASTEROIDS
    );

    // For the boxes, we simply keep the currently stored values if any test fails,
    // Stencil or Depth. But if we succeed, we want to replace the stored stencil
    // value with the reference value.
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    // All fragments should pass the stencil test.
    glStencilFunc(GL_ALWAYS, 1, 0xFF);
    // Enable writing to the stencil buffer.
    glStencilMask(0xFF);

    // Draw the objects.
    glUseProgram(shader.id);
    set_shader_vec3(shader.id, "view_pos", camera.pos);
    // Flashlight.
    set_shader_vec3(shader.id, "flashlight.pos", camera.pos);
    set_shader_vec3(shader.id, "flashlight.dir", camera.forward);
    set_shader_vec3(shader.id, "flashlight.ambient", 0.0f, 0.0f, 0.0f);
    set_shader_vec3(shader.id, "flashlight.diffuse", 1.0f, 1.0f, 1.0f);
    set_shader_vec3(shader.id, "flashlight.specular", 1.0f, 1.0f, 1.0f);
    set_shader_float(shader.id, "flashlight.cutoff", glm::cos(glm::radians(12.5f)));
    set_shader_float(shader.id, "flashlight.outer_cutoff", glm::cos(glm::radians(15.0f)));
    set_shader_float(shader.id, "flashlight.constant", 1.0f);
    set_shader_float(shader.id, "flashlight.linear", 0.09f);
    set_shader_float(shader.id, "flashlight.quadratic", 0.032f);

    for (i = 0; i < 10; i++) {
      mat_model = glm::mat4(1.0f);
      mat_model = glm::translate(mat_model, cube_positions[i]);
      set_shader_mat4(shader.id, "model", mat_model);

      glActiveTexture(GL_TEXTURE0);
      glBindTexture(GL_TEXTURE_2D, tex.id);

      glActiveTexture(GL_TEXTURE1);
      glBindTexture(GL_TEXTURE_2D, spec_tex.id);

      glBindVertexArray(vao);
      glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    }

    // Now update the stencil buffer
    glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
    // Disable writing to the stencil buffer.
    glStencilMask(0x00);
    glDisable(GL_DEPTH_TEST);

    glUseProgram(border_shader.id);

    for (i = 0; i < 10; i++) {
      mat_model = glm::mat4(1.0f);
      mat_model = glm::translate(mat_model, cube_positions[i]);
      mat_model = glm::scale(mat_model, glm::vec3(1.1f));
      set_shader_mat4(border_shader.id, "model", mat_model);

      glBindVertexArray(vao);
      glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    }

    // Now reenable the stencil buffer.
    glStencilMask(0xFF);
    glStencilFunc(GL_ALWAYS, 1, 0xFF);
    glEnable(GL_DEPTH_TEST);

    // Now draw the light source.
    glUseProgram(light_source_shader.id);

    for (i = 0; i < 4; i++) {
      mat_model = glm::mat4(1.0f);
      mat_model = glm::translate(mat_model, point_light_positions[i]);
      mat_model = glm::scale(mat_model, glm::vec3(0.2f));
      set_shader_mat4(light_source_shader.id, "model", mat_model);

      glBindVertexArray(vao);
      glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    }

    // Sort the grass. Note using a distance key isn't the best, but honestly
    // for this program it's good enough. Further, it doesn't account for
    // rotation, scaling, etc.
    sorted_grass_positions.clear();
    for (i = 0; i < 5; i++) {
      next_grass_dist = glm::length(camera.pos - vegetation_positions[i]);
      sorted_grass_positions[next_grass_dist] = vegetation_positions[i];
    }

    // Draw the grass
    glDisable(GL_CULL_FACE);
    glUseProgram(grass_shader.id);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, grass_tex.id);

    for (
      auto it = sorted_grass_positions.rbegin();
      it != sorted_grass_positions.rend();
      it++
    ) {
      mat_model = glm::mat4(1.0f);
      mat_model = glm::translate(mat_model, it->second);
      set_shader_mat4(grass_shader.id, "model", mat_model);

      glBindVertexArray(quad_vao);
      glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }

    glEnable(GL_CULL_FACE);

    // END OF FIRST RENDER PASS

    // SECOND RENDER PASS
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_BLEND);
    glDisable(GL_CULL_FACE);

    glClearColor(1.0f, 1.0f, 1.0, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(post_process_shader.id);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, frame_buffer_texture);
    glBindVertexArray(frame_buffer_vao);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);


    // END OF SECOND RENDER PASS

    // This swaps the color buffer. Having done Vulkan, it's crazy how much
    // work OpenGL/GLFW do for us here. In our case, we do simple double
    // buffering.
    glfwSwapBuffers(window);
  }

  //
  // Perform cleanup.
  //

  // TODO: Clean up all other objects.
  glDeleteFramebuffers(1, &frame_buffer_object);

  glfwTerminate();
  
  return 0;
}

void framebuffer_size_callback(
  GLFWwindow* window,
  int width,
  int height
) {
  glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
  glm::vec3 cam_direction;
  const float sensitivity = 0.1f;
  float xoffset;
  float yoffset;

  //
  // Handles first mouse event where we first enter the window. This prevents
  // big jumps
  //

  if (first_mouse) {
    last_mouse_x = xpos;
    last_mouse_y = ypos;
    first_mouse = false;
  }

  xoffset = xpos - last_mouse_x;
  yoffset = last_mouse_y - ypos;

  last_mouse_x = xpos;
  last_mouse_y = ypos;

  xoffset *= sensitivity;
  yoffset *= sensitivity;

  cam_yaw += xoffset;
  cam_pitch += yoffset;

  if (cam_pitch > 89.0f) {
    cam_pitch = 89.0f;
  }

  if (cam_pitch < -89.0f) {
    cam_pitch = -89.0f;
  }

  cam_direction = glm::vec3(
    cos(glm::radians(cam_yaw)) * cos(glm::radians(cam_pitch)),
    sin(glm::radians(cam_pitch)),
    sin(glm::radians(cam_yaw)) * cos(glm::radians(cam_pitch))
  );

  camera.forward = glm::normalize(cam_direction);
  camera.right = glm::normalize(
    glm::cross(camera.forward, camera.up)
  );
}

void process_input(GLFWwindow* window) {
  const float camera_speed = 2.5f * delta_time;

  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, true);
  }

  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
    camera.pos += camera_speed * camera.forward;
  }

  if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
    camera.pos -= camera_speed * camera.forward;
  }

  if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
    camera.pos += camera_speed * camera.right;
  }

  if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
    camera.pos -= camera_speed * camera.right;
  }
}

void scroll_callback(GLFWwindow* window, double offsetx, double offsety) {
  fov -= (float)offsety;

  if (fov < 1.0f) {
    fov = 1.0f;
  }

  if (fov > 45.0f) {
    fov = 45.0f;
  }
}

void glm_demo() {
  glm::vec4 my_vec(1.0f, 0.0f, 0.0f, 1.0f);
  glm::mat4 trans = glm::mat4(1.0f);

  cout << "Before translate:" << endl;
  cout << my_vec.x << ", " << my_vec.y << ", " << my_vec.z << endl;

  trans = glm::translate(trans, glm::vec3(1.0f, 1.0f, 0.0f));
  my_vec = trans * my_vec;

  cout << "After translate:" << endl;
  cout << my_vec.x << ", " << my_vec.y << ", " << my_vec.z << endl;
}

void create_astroid_mats(vector<glm::mat4>& asteroid_model_mats) {
  const int scalar = 50;

  uniform_int_distribution<> dist(-scalar, scalar);
  int i;
  glm::mat4 next_mat;
  glm::vec3 next_pos;
  mt19937 rd_generator_engine(1234567890);

  for (i = 0; i < NUM_ASTEROIDS; i++) {
    next_pos.x = (float)dist(rd_generator_engine);
    next_pos.y = (float)dist(rd_generator_engine);
    next_pos.z = (float)dist(rd_generator_engine);

    next_mat = glm::mat4(1.0f);
    next_mat = glm::translate(next_mat, next_pos);
    asteroid_model_mats.push_back(next_mat);
  }
}
