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
	glm::vec3( 0.7f,  0.2f,  2.0f),
	glm::vec3( 2.3f, -3.3f, -4.0f),
	glm::vec3(-4.0f,  2.0f, -12.0f),
	glm::vec3( 0.0f,  0.0f, -3.0f)
};

glm::vec3 dir_light_direction = glm::vec3(-0.2f, -1.0f, -0.3f);
glm::vec3 dir_light_ambient = glm::vec3(0.05f, 0.05f, 0.05f);
glm::vec3 dir_light_diffuse = glm::vec3(0.4f, 0.4f, 0.4f);
glm::vec3 dir_light_specular = glm::vec3(0.5f, 0.5f, 0.5f);

glm::vec3 point_light_ambient = glm::vec3(0.05f, 0.05f, 0.05f);
glm::vec3 point_light_diffuse = glm::vec3(0.8f, 0.8f, 0.8f);
glm::vec3 point_light_specular = glm::vec3(1.0f, 1.0f, 1.0f);
const float point_light_constant = 1.0f;
const float point_light_linear = 0.09f;
const float point_light_quadratic = 0.032f;

glm::vec3 flashlight_ambient = glm::vec3(0.0f, 0.0f, 0.0f);
glm::vec3 flashlight_diffuse = glm::vec3(1.0f, 1.0f, 1.0f);
glm::vec3 flashlight_specular = glm::vec3(1.0f, 1.0f, 1.0f);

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
  unsigned int i;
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
  int num_supported_vert_attribs;
  glm::vec3 object_position;
  int result;
  unsigned int vao;
  unsigned int vbo;
  const float radius = 10.0f;
  shaderdef shader;
  texturedef tex;
  texturedef spec_tex;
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
  // Load the texture
  //

  if (!load_texture("./container.png", tex)) {
    cout << "failed to load texture" << endl;
    return -1;
  }

  if (!load_texture("./container_specular.png", spec_tex)) {
    cout << "failed to load specular texture" << endl;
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

  light_color = glm::vec3(1.0f, 1.0f, 1.0f);
  glUniform3fv(
    glGetUniformLocation(light_source_shader.id, "light_color"),
    1,
    glm::value_ptr(light_color)
  );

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

  glUniform3fv(
    glGetUniformLocation(shader.id, "dir_light.direction"),
    1,
    glm::value_ptr(dir_light_direction)
  );
  glUniform3fv(
    glGetUniformLocation(shader.id, "dir_light.ambient"),
    1,
    glm::value_ptr(dir_light_ambient)
  );
  glUniform3fv(
    glGetUniformLocation(shader.id, "dir_light.diffuse"),
    1,
    glm::value_ptr(dir_light_diffuse)
  );
  glUniform3fv(
    glGetUniformLocation(shader.id, "dir_light.specular"),
    1,
    glm::value_ptr(dir_light_specular)
  );

  glUniform1f(
    glGetUniformLocation(shader.id, "point_lights[0].constant"),
    point_light_constant
  );

  glUniform1f(
    glGetUniformLocation(shader.id, "point_lights[0].linear"),
    point_light_linear
  );

  glUniform1f(
    glGetUniformLocation(shader.id, "point_lights[0].quadratic"),
    point_light_quadratic
  );

  glUniform3fv(
    glGetUniformLocation(shader.id, "point_lights[0].pos"),
    1,
    glm::value_ptr(point_light_positions[0])
  );

  glUniform3fv(
    glGetUniformLocation(shader.id, "point_lights[0].ambient"),
    1,
    glm::value_ptr(point_light_ambient)
  );

  glUniform3fv(
    glGetUniformLocation(shader.id, "point_lights[0].diffuse"),
    1,
    glm::value_ptr(point_light_diffuse)
  );

  glUniform3fv(
    glGetUniformLocation(shader.id, "point_lights[0].specular"),
    1,
    glm::value_ptr(point_light_specular)
  );

  glUniform1f(
    glGetUniformLocation(shader.id, "point_lights[1].constant"),
    point_light_constant
  );

  glUniform1f(
    glGetUniformLocation(shader.id, "point_lights[1].linear"),
    point_light_linear
  );

  glUniform1f(
    glGetUniformLocation(shader.id, "point_lights[1].quadratic"),
    point_light_quadratic
  );

  glUniform3fv(
    glGetUniformLocation(shader.id, "point_lights[1].pos"),
    1,
    glm::value_ptr(point_light_positions[1])
  );

  glUniform3fv(
    glGetUniformLocation(shader.id, "point_lights[1].ambient"),
    1,
    glm::value_ptr(point_light_ambient)
  );

  glUniform3fv(
    glGetUniformLocation(shader.id, "point_lights[1].diffuse"),
    1,
    glm::value_ptr(point_light_diffuse)
  );

  glUniform3fv(
    glGetUniformLocation(shader.id, "point_lights[1].specular"),
    1,
    glm::value_ptr(point_light_specular)
  );

  glUniform1f(
    glGetUniformLocation(shader.id, "point_lights[2].constant"),
    point_light_constant
  );

  glUniform1f(
    glGetUniformLocation(shader.id, "point_lights[2].linear"),
    point_light_linear
  );

  glUniform1f(
    glGetUniformLocation(shader.id, "point_lights[2].quadratic"),
    point_light_quadratic
  );

  glUniform3fv(
    glGetUniformLocation(shader.id, "point_lights[2].pos"),
    1,
    glm::value_ptr(point_light_positions[2])
  );

  glUniform3fv(
    glGetUniformLocation(shader.id, "point_lights[2].ambient"),
    1,
    glm::value_ptr(point_light_ambient)
  );

  glUniform3fv(
    glGetUniformLocation(shader.id, "point_lights[2].diffuse"),
    1,
    glm::value_ptr(point_light_diffuse)
  );

  glUniform3fv(
    glGetUniformLocation(shader.id, "point_lights[2].specular"),
    1,
    glm::value_ptr(point_light_specular)
  );

  glUniform1f(
    glGetUniformLocation(shader.id, "point_lights[3].constant"),
    point_light_constant
  );

  glUniform1f(
    glGetUniformLocation(shader.id, "point_lights[3].linear"),
    point_light_linear
  );

  glUniform1f(
    glGetUniformLocation(shader.id, "point_lights[3].quadratic"),
    point_light_quadratic
  );

  glUniform3fv(
    glGetUniformLocation(shader.id, "point_lights[3].pos"),
    1,
    glm::value_ptr(point_light_positions[3])
  );

  glUniform3fv(
    glGetUniformLocation(shader.id, "point_lights[3].ambient"),
    1,
    glm::value_ptr(point_light_ambient)
  );

  glUniform3fv(
    glGetUniformLocation(shader.id, "point_lights[3].diffuse"),
    1,
    glm::value_ptr(point_light_diffuse)
  );

  glUniform3fv(
    glGetUniformLocation(shader.id, "point_lights[3].specular"),
    1,
    glm::value_ptr(point_light_specular)
  );

  // Note we probably want to set these in the loop. Realistically you wouldm
  // but our goal here isn't to make the most efficient rendering engine. It
  // is to learn OpenGL.

  // Set the material diffuse, specular, and shininess
  glUniform1i(
    glGetUniformLocation(shader.id, "obj_material.diffuse"),
    0
  );

  glUniform1i(
    glGetUniformLocation(shader.id, "obj_material.specular"),
    1
  );

  glUniform1f(
    glGetUniformLocation(shader.id, "obj_material.shininess"),
    32.0f
  );

  // Pass in the light source color and position
  light_ambient = glm::vec3(0.2f, 0.2f, 0.2f);
  glUniform3fv(
    glGetUniformLocation(shader.id, "the_light.ambient"),
    1,
    glm::value_ptr(light_ambient)
  );

  light_diffuse = glm::vec3(0.5f, 0.5f, 0.5f);
  glUniform3fv(
    glGetUniformLocation(shader.id, "the_light.diffuse"),
    1,
    glm::value_ptr(light_diffuse)
  );

  light_specular = glm::vec3(1.0f, 1.0f, 1.0f);
  glUniform3fv(
    glGetUniformLocation(shader.id, "the_light.specular"),
    1,
    glm::value_ptr(light_specular)
  );

  light_source = glm::vec3(1.2f, 1.0f, 2.0f);
  light_dir = glm::vec3(-0.2f, -1.0f, -0.3f);
  light_point_constant = 1.0f;
  light_point_linear = 0.09f;
  light_point_quadratic = 0.032f;

  glUniform1f(
    glGetUniformLocation(shader.id, "the_light.constant"),
    light_point_constant
  );

  glUniform1f(
    glGetUniformLocation(shader.id, "the_light.linear"),
    light_point_linear
  );

  glUniform1f(
    glGetUniformLocation(shader.id, "the_light.quadratic"),
    light_point_quadratic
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

    // Update the view matrix using the fov
    mat_proj = glm::perspective(
      glm::radians(fov),
      800.0f / 600.0f,
      0.1f,
      100.0f
    );

    // You could set this once, but sometimes you actually want to disable it.
    // My suggestion is to set it per-shader. Or try to group shaders by if you
    // need it or not.
    glEnable(GL_DEPTH_TEST);

    // Set the clear color and then clear the window.
    //glClearColor(0.3906f, 0.5820f, 0.9259f, 1.0f);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Draw the object.
    glUseProgram(shader.id);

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

    glUniform3fv(
      glGetUniformLocation(shader.id, "view_pos"),
      1,
      glm::value_ptr(camera.pos)
    );

    // Flashlight.
    glUniform3fv(
      glGetUniformLocation(shader.id, "flashlight.pos"),
      1,
      glm::value_ptr(camera.pos)
    );

    glUniform3fv(
      glGetUniformLocation(shader.id, "flashlight.dir"),
      1,
      glm::value_ptr(camera.forward)
    );

    glUniform3fv(
      glGetUniformLocation(shader.id, "flashlight.ambient"),
      1,
      glm::value_ptr(flashlight_ambient)
    );

    glUniform3fv(
      glGetUniformLocation(shader.id, "flashlight.diffuse"),
      1,
      glm::value_ptr(flashlight_diffuse)
    );

    glUniform3fv(
      glGetUniformLocation(shader.id, "flashlight.specular"),
      1,
      glm::value_ptr(flashlight_specular)
    );

    glUniform1f(
      glGetUniformLocation(shader.id, "flashlight.cutoff"),
      glm::cos(glm::radians(12.5f))
    );

    glUniform1f(
      glGetUniformLocation(shader.id, "flashlight.outer_cutoff"),
      glm::cos(glm::radians(15.0f))
    );

    glUniform1f(
      glGetUniformLocation(shader.id, "flashlight.constant"),
      1.0f
    );

    glUniform1f(
      glGetUniformLocation(shader.id, "flashlight.linear"),
      0.09f
    );

    glUniform1f(
      glGetUniformLocation(shader.id, "flashlight.quadratic"),
      0.032f
    );

    for (i = 0; i < 10; i++) {
      mat_model = glm::mat4(1.0f);
      mat_model = glm::translate(mat_model, cube_positions[i]);
      glUniformMatrix4fv(
        glGetUniformLocation(shader.id, "model"),
        1,
        GL_FALSE,
        glm::value_ptr(mat_model)
      );

      glActiveTexture(GL_TEXTURE0);
      glBindTexture(GL_TEXTURE_2D, tex.id);

      glActiveTexture(GL_TEXTURE1);
      glBindTexture(GL_TEXTURE_2D, spec_tex.id);

      glBindVertexArray(vao);
      glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    }

    // Now draw the light source.
    glUseProgram(light_source_shader.id);
    glUniformMatrix4fv(
      glGetUniformLocation(light_source_shader.id, "view"),
      1,
      GL_FALSE,
      glm::value_ptr(mat_view)
    );

    glUniformMatrix4fv(
      glGetUniformLocation(light_source_shader.id, "proj"),
      1,
      GL_FALSE,
      glm::value_ptr(mat_proj)
    );

    for (i = 0; i < 4; i++) {
      mat_model = glm::mat4(1.0f);
      mat_model = glm::translate(mat_model, point_light_positions[i]);
      mat_model = glm::scale(mat_model, glm::vec3(0.2f));
      glUniformMatrix4fv(
        glGetUniformLocation(light_source_shader.id, "model"),
        1,
        GL_FALSE,
        glm::value_ptr(mat_model)
      );

      glBindVertexArray(vao);
      glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    }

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
