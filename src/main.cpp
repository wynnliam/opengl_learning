#include "stdafx.h"

#include <iostream>

using namespace std;

// When the user resizes the window, we invoke this callback to reset the
// viewport.
void framebuffer_size_callback(
  GLFWwindow* window,
  int width,
  int height
);

// A simple handler for any GLFW input events.
void process_input(GLFWwindow* window);

int main() {
  int result;
  GLFWwindow* window;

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
  // At this point, we can start the render loop.
  //

  while (!glfwWindowShouldClose(window)) {
    // This is where we process inputs and handle callbacks accordingly.
    glfwPollEvents();
    // Once we poll events, we can check specific keys and inputs.
    process_input(window);

    // Set the clear color and then clear the window.
    glClearColor(0.3906f, 0.5820f, 0.9259f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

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

void process_input(GLFWwindow* window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, true);
  }
}
