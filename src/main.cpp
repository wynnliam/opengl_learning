#include "cube.h"
#include "stdafx.h"
#include "shaderdef.h"
#include "texturedef.h"

#include <cmath>
#include <iostream>

using namespace std;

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

int main() {
  float curr_time;
  unsigned int ebo;
  bool loaded_shader_program;
  bool loaded_texture;
  glm::mat4 mat_model;
  glm::mat4 mat_proj;
  glm::mat4 mat_view;
  int num_supported_vert_attribs;
  int result;
  unsigned int vao;
  unsigned int vbo;
  const float radius = 10.0f;
  shaderdef shader;
  texturedef texture_1;
  texturedef texture_2;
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
  // Load the shader program.
  //

  loaded_shader_program = load_shader_program(
    "./shaders/intro_shader/vertex_shader.glsl",
    "./shaders/intro_shader/fragment_shader.glsl",
    shader
  );

  if (!loaded_shader_program) {
    cout << "failed to build shader program" << endl;
    return false;
  }

  // When we first load our textures, we must tell OpenGL which uniform
  // belongs to which texture unit.
  glUseProgram(shader.id);
  glUniform1i(glGetUniformLocation(shader.id, "t1"), 0);
  glUniform1i(glGetUniformLocation(shader.id, "t2"), 1);

  //
  // Set up our model, view, and projection matrices and add them to the
  // shader.
  //

  mat_model = glm::mat4(1.0f);
  mat_model = glm::rotate(
    mat_model,
    glm::radians(-55.0f), glm::vec3(1.0f, 0.0f, 0.0f)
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

  // Just like above, we set the uniform for matrices like so. Note that if you
  // wanted to modify these in real time, you'd need to set this each tick.

  glUniformMatrix4fv(
    glGetUniformLocation(shader.id, "model"),
    1,
    GL_FALSE,
    glm::value_ptr(mat_model)
  );

  // NOTE: I've decided to keep this here. But when we do our actual camera, we'd
  // modify this each update.
  glUniformMatrix4fv(
    glGetUniformLocation(shader.id, "view"),
    1,
    GL_FALSE,
    glm::value_ptr(mat_view)
  );

  glUniformMatrix4fv(
    glGetUniformLocation(shader.id, "proj"),
    1,
    GL_FALSE,
    glm::value_ptr(mat_proj)
  );

  //
  // Load the texture.
  //

  loaded_texture = load_texture("./spaceman_front.png", texture_1);
  if (loaded_texture == false) {
    return -1;
  }

  loaded_texture = load_texture("./vision.png", texture_2);
  if (loaded_texture == false) {
    return -1;
  }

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
    8 * sizeof(float),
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
    8 * sizeof(float),
    // We start at index 3 for the RGB data. Note this index is in bytes
    (void*)(3 * sizeof(float))
  );

  // Do the same for the texture data.
  glVertexAttribPointer(
    2,
    2,
    GL_FLOAT,
    GL_FALSE,
    8 * sizeof(float),
    (void*)(6 * sizeof(float))
  );

  // Takes the atribute location as an argument. This enables the specific
  // attribute in the shader at location 0. I do not know why OpenGL disables
  // attributes
  glEnableVertexAttribArray(0);
  // Now enable the color data.
  glEnableVertexAttribArray(1);
  // Now enable the texture data.
  glEnableVertexAttribArray(2);

  // You an unbind the array buffer, but not the element buffer. You can only
  // do that after unbinding the VAO. This is because the bound element buffer
  // object is stored in the VAO. So keep EBO bound until VAO is unbound.
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

  glBindVertexArray(0);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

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

    glUniformMatrix4fv(
      glGetUniformLocation(shader.id, "view"),
      1,
      GL_FALSE,
      glm::value_ptr(mat_view)
    );

    // Update the view matrix using the fov
    mat_proj = glm::perspective(
      glm::radians(fov),
      800.0f / 600.0f,
      0.1f,
      100.0f
    );

    glUniformMatrix4fv(
      glGetUniformLocation(shader.id, "proj"),
      1,
      GL_FALSE,
      glm::value_ptr(mat_proj)
    );

    // You could set this once, but sometimes you actually want to disable it.
    // My suggestion is to set it per-shader. Or try to group shaders by if you
    // need it or not.
    glEnable(GL_DEPTH_TEST);

    // Set the clear color and then clear the window.
    glClearColor(0.3906f, 0.5820f, 0.9259f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(shader.id);
    // Should do this when binding to set the texture unit location.
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture_1.id);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, texture_2.id);

    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    // This is actually unneccessary, since we implicitly unbind it when we
    // bind another object.
    glBindVertexArray(vao);

    // This swaps the color buffer. Having done Vulkan, it's crazy how much
    // work OpenGL/GLFW do for us here. In our case, we do simple double
    // buffering.
    glfwSwapBuffers(window);
  }

  //
  // Perform cleanup.
  //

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
