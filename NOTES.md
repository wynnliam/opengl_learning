# OpenGL Learning
Wherein I go through the [Learn OpenGL book](https://learnopengl.com/Introduction).
While the point is to learn OpenGL, I am mostly doing it to have a reference program
for me to look back on for future work. I am convinced this will be good for Vulkan,
DirectX, or any other graphics API I am to encounter.

# Part 1: Getting Started

## Chapter 1: OpenGL
* OpenGL is a specification, not an API unto itself
  * Problem you'll just have to accept: the API has many implementations with their
    own quirks
  * Vulkan solves this by putting it all on the user's lap, but making the primitives
    easier to define and implement.

* Driver manufacturers usually implement OpenGL spec. So update your drivers if you
  get weird bugs.

* The version of OpenGL this document is 3.3. This is 15 years old. using `glxinfo`,
  I see that I am running 4.6.

### Core-Profile vs Immediate Mode
* Immediate Mode: Fixed function pipeline
* 3.2 onwards: Immediate Mode deprecated
* Core-Profile: OpenGL spec minus immediate mode
* Okay so as of 4.6, it's just 3.3 with more efficiency and features

### Extensions
* Extensions are added to drivers which support more than the OpenGL spec.
* Usually has `GL_ARB_extension_name` format

### State Machine
* Essentially, OpenGL is a giant state machine.
* This is called the OpenGL context.
* We modify the context by setting options/change buffers/etc,
  then do rendering.
* State-changing, and state-using functions

### Objects
* At it's core, OpenGL Implementations are C libraries.
* Uses objects to handle lack of abstractions in C.
* Object: collection of options that represent a subset of OpenGL's state.
* Example of how objects are used:

```
// Create the object
unsigned int object_id = 0;
glGenObject(1, &object_id);
// Bind/assign object to context
glBindObject(GL_WINDOW_TARGET, object_id);
// Set options of the object currently bound to GL_WINDOW_TARGET
glSetObjectOption(GL_WINDOW_TARGET, GL_OPTION_WINDOW_WIDTH, 800);
glSetObjectOption(GL_WINDOW_TARGET, GL_OPTION_WINDOW_HEIGHT, 600);
// Set context target back to default
glBindObject(GL_WINDOW_TARGET, 0);
```

* Generate, bind, do work, unbind pattern

## Chapter 2: Creating a Window
* First things we need: a window and an OpenGL context.
* We will use GLFW for the window.

### GLFW
The tutorial teaches us how to build it from source. For
time's sake, we will just do it the normie method.

### GLAD
* Problem: OpenGL is a specification, driver implements
  * Most functions are *not* known at compile time
  * Must be queried at run-time.
  * This is generally an OS-specific operation
* Solution: GLAD
  * A web service for setting this stuff upa

* APIs
  * `gl` - for Desktop OpenGL
  * `gles1` and `gles2` - for Embedded OpenGL, for mobile
  * `glsc2` - for Safety Critical OpenGL, for avionics and stuff
  * So choose `gl`

* Profile
  * See above, `Core` for Core-Profile, `Compatibility` for Immediate mode.

* So I chose `OpenGL`, `API = gl 4.6`, `Profile = Core`
* I'm not gonna add any extensions for now

## Chapter 3: Hello Window
* At this point, it's mostly code. I will add notes here as needed
