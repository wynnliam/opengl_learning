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

## Chapter 4: Hello Triangle
* Vertex Data: Data per 3D-coordinate.
* Data represented as using vertex attributes
* Pass in set of 3 to form a triangle
* Can render as points, triangles, line strips, etc.
  * Configured with hints

* Fragment: all the data required for OpenGL to render a single pixel

* Once you do all the stages, the final object will pass through
  one more stage for alpha test and blending. It checks the corresponding
  depth and stencil value, and decides if the fragment is in front or
  behind other objects to keep or discard. We're also checking alpha and
  doing blending
  * Pixel output for fragment is not neccessarily final color

### Vertex Input
* Coordinates specified in OpenGL are 3D.
* It only processes 3D coordinates when they are in the specific range between
  -1.0 and 1.0 on all 3 axes
  * This is Normalized Device Coordinates
  * Anything outside of this range is discarded
* So to render a 3D scene, we transform it into this space, and then
  process the result.

* Normalized device coordinates are transformed to screen space coordinates
  using the data given in the `glViewport` function

* How do we give data to the GPU? We create memory on the GPU where we
  store vertex data
  * Then we configure how OpenGL should interpret memory and specify
    how to send data to the graphics card.

* This memory is managed with vertex buffer objects (VBO).
* This can store a large number of vertices in the GPU's memory.
* Sending data to the GPU is slow, so we want to batch it in VBOs
  whenever possible.

### Linking Vertex Attributes
* Position data is stored as 32-bit floating point values
* Each position is composed of 3 of those values
* They are tightly packed too - no space between
* The first value is the beginning of the buffer.

#### Vertex Array Object
* Problem with VBOs and attributes. You essentially need to bind all
  that state everytime you do a draw call
* To streamline, we can bind all that state in a VAO, which holds not
  only the VBO, but all the attribute state as well
* OpenGL Core actually requires this.
* Then when you bind VAO, you bind the VBO + state

## Chapter 5: Shaders

### GLSL

### Vectors
Vector types:
vecn: the default vector of n floats.
bvecn: a vector of n booleans.
ivecn: a vector of n integers.
uvecn: a vector of n unsigned integers.
dvecn: a vector of n double components.

### Uniforms
* Method of passing data from CPU to GPU
* They are global: *uniform* for all vertices
  * Per-shader value **not** per-vertex
  * Keep their value until changes or reset.

**NOTE**: If you declare a uniform that isn't used anywhere in your GLSL code
the compiler will silently remove the variable from the compiled version which
is the cause for several frustrating errors; keep this in mind!

## Chapter 6: Textures
* Coordinates are from 0 to 1.
  * (0, 0) is bottom left
  * (1, 1) is top right

### Texture Wrapping
* `GL_REPEAT`: Repeat texture
* `GL_MIRRORED_REPEAT`: Mirror when repeating
* `GL_CLAMP_TO_EDGE`: Clamp values at 0 and 1
* `GL_CLAMP_TO_BORDER`: Outside range given user-specified border

### Texture Filtering
* Point filtering and linear
* Can specify for magnifying and minifying
  * So point filter when scaling up, but linear smoothing when scaling down

### Mipmaps
* At different thresholds, use a texture twice as large or small as the last one
* Prevents artifacts and saves on memory
* Also apply filtering:

* `GL_NEAREST_MIPMAP_NEAREST`: Takes nearest mipmap to match pixel size +
  nearest neighbor interpolation for texture sampling
* `GL_LINEAR_MIPMAP_NEAREST`: Takes nearest mipmap level and samples that
  level using linear interopolation
* `GL_NEAREST_MIPMAP_LINEAR`: Linearly interpolates between two mipmaps that
  most closely match size of pixel and samples the interpolated level via
  nearest neighbor interpolation
* `GL_LNEAR_MIPMAP_LINEAR`: Linearly interpolates between the two closes
  mipmaps and samples the interpolated level via interpolation

### Texture Units
* Texture is a uniform, yet didn't use `glUniform`.
* We can use `glUniform1i`
* The texture's uniform location: texture unit.

## Chapter 7: Transformations

### Homogenous Coordinates
* w coordinate of a vector is known as a homogenous coordinate.
* To get 3D vector from a homogenous vector, divide x, y, z by w coordinate
  * Why? Well a use case is something about perspective transforms.
* When w is 0, vector cannot be translated so it is called a *direction vector*

### Notes from Rotation
* Quaternions not only safer (prevent gimbal lock) but computationally less expensive

## Chapter 8: Coordinate Systems
* We are [here](https://learnopengl.com/Getting-started/Coordinate-Systems)

* Recall: OpenGL expects all verts to be in Normalized Device Coordinates (x, y, z values between -1 and 1)
  after vertex shader is ran.
  * Anything outside this range is **NOT** visible.

* In our program, we determine the coordinate system we want to work in, and then apply transformation
  matrices to make the coordinate system NDC.
* The normal approach is a series of transformations.

* These steps look like the following:
1. Local Space
  * Model is the entire "world" in this space
  * I think it's something like (-1, 1) range is bounds of model. Or maybe like (0, 1) is bounds
    of model. I think it mostly depends on the origin of the model. So like I think if the model
    is origin is (0, 0, 0), then the range would be (-0.5, 0.5) on all axes
  * Model Matrix to step 2.
2. World Space
  * Apply a translation, scale, rotation (model matrix) to place the model correctly in the world.
  * View Matrix to step 3.
3. View Space
  * Apply a matrix (view matrix) to move world so its from perspective of camera.
  * Projection matrix to step 4.
4. Clip Space
  * Apply projection matrix to get here.
5. Screen Space

### Clip Space
* OpenGL expects a coordinates to be with a specific range
  * -1 to 1
  * Anything outside of this range is clipped (hence the name)

* So projection matrix is the matrix that transforms our coordinate system to NDC
* Projection matrix defines a *viewing box* where anything in it is preserved, anything
  outside is clipped
  * Technically with the perspective projection, its more like a pyramid, see below
* This viewing box is called a frustum.

* Projection matrix defines a projection, where we project 3d coordinates to 2d.

* After we transform to clip space, the last thing we do is called *perspective division*
  where we divide x, y, z coordinates by w coordinate.
  * This division is what transforms 4D clip space to 3D normalized device coordinates.

* Then we transform NDC to screen coordinates using the settings from `glViewport`.

* Alright so how do we define the projection?

### Orthographic Projection
* Cube-like frustum box.
* Directly maps all coordinates inside the frustum to NDC without any special side
  effects.
* Does not take perspective into account: far things wont appear small and near things
  wont appear big.

### Perspective Projection
* Fixes "problem" above (only a problem if you desire perspective, 2D games wont care,
  for example).
* Orthographic turns out to be a special case of perspective projection
* To be honest, I'd read the chapter in your computer graphics book on this. It breaks
  the math down pretty nicely.

### Putting it all together
* `V_clip = M_proj * M_view * M_model * V_local`
* Backwards due to matrix multiplication rules: read right to left
* OpenGL will do perspective division
* OpenGL will also us `glViewport` to map NDC to screen coordinates

### Going 3D
* For view matrix, we need to move the world around the camera
  * So to have a camera go back n steps, we need to move the world n steps forward.

* By convention, OpenGL is a right-handed system.
  * Positive X is to your right
  * Positive Y is up
  * Positive Z is through screen toward you

### Z-buffer 
* When first rendering, some sides of the cube are being drawn over other sides.
* OpenGL draws triangle by triangle, fragment by fragment. It will simply overwrite
  pixels that have already been drawn before.
* Luckily, OpenGL stores depth info in the z-buffer.
* Depth Testing: If current fragment is behind other fragment, it is discared.

## Chapter 9: Camera

### Camera/View Space
* Creating a coordinate system with 3 axes
  * One forward
  * One up
  * One right

# Part 2: Lighting

## Chapter 1: Colors
Nothing to add here, we basically set up a test-bench scene to work on

## Chapter 2: Basic Lighting
* Phong Lighting Model - 3 components:
1. Ambient
  * Even in total darkness, a basic color that
2. Diffuse
  * Directional impact of a light on the object
3. Specular
  * When dealing with shiny objects, gives that bright spot.

### Ambient Lighting
* Something about direct and indirect lighting sources
  * So lights not directly visible can impact the color of an object
  * Dealing with both of these is what a *global illumination algorithm* does

* The simplest of these global illuminations is a small constant
  called *ambient strength* applied to the light color

### Diffuse Lighting
* Light from some source that is more directly hitting the object's fragments
  will light those fragments more.
* We model this by saying if an object's surface is perpendicular, that is maximal
* To compute this, we need a vector called the surface's *Normal*
  * This is a vector that is perpendicular to the surface, and the angle between
    it and the direction of the light source is trivial to compute with a dot
    product

### One Last Thing
* We pass normal vector from vert to frag
* Should we deal with world space on those?
* Yes, but not as clean as just multiplying by model matrix.
* Normal is direction vector, so we need to remove translation part
* If model matrix does non-uniform scale, we're gonna have a problem.
* Solution to all this: define a normal matrix

### Specular Lighting
* Depends on user position too.
* Tbh this vector stuff I would probably understand if I bothered to
  take the time to digest it, but I want to get on with writing the
  code.

## Chapter 3: Materials
Not much to add - but introduces how to use structs in shaders kinda.
Also we are making everything vectors.

### Light Properties
Changing everything to vectors made object way too bright.
Lights have a force to them, represented as a vec3.

## Chapter 4: Lighting Maps
We introduce diffuse and specular maps in this next set up, which are
actual images.

## Chapter 5: Light Casters
* Different light types
* Between this an the next chapter, you probably could recreate HL2 haha

### Directional Light
* When a light source is far away, the rays are basically parallel in hitting
  objects, regardless of their position
* Something like the sun

### Point Lights
* A light with a position
* Fade with distance
* Essentially what we had minus the "fade with distance" part

#### Attenuation
* Having instensity fall off quick with distance

`F_att = 1.0 / (K_c + K_l * d + K_q * (d^2))`

* `d` is distance from fragment to light source
* `K_c` is a constant - usuall 1 to make sure denom never gets smaller than 1
* `K_l` is a linear term - reduces intensity in linear fashion
* `K_q` is a quadratic term - quadradtic decrease

### Spotlight
* Only shoots light in a specific direction, not all directions
* Has four things:
1. `light_dir`: vector from fragment to the light source
2. `spot_dir`: direction spotlight is aiming
3. `phi`: cutoff angle that specifies the spotlight's radius. Outside of this, nothing is lit.
4. `theta`: angle between `light_dir` and `spot_dir` vectors.


# Part 3: Advanced OpenGL

## Chapter 1: Depth Testing
* Depth buffer and Depth Values
  * What is a depth value, and how does OpenGL actually use them to check if
    one fragment is in front of another?

* Just like the color buffer, the depth buffer stores per-fragment information.
  * Same width/height as color buffer
  * Automatically created by windowing system
  * Stores depth values of 16, 24, or 32 bit floats
    * Usually it is 24-bit floats

* When depth-testing is enabled, OpenGL tests depth value of a fragment against
  content of the depth buffer.
  * If the test passes: fragment is rendered and depth buffer is updated with
    new depth value
  * If test fails: fragment is discared

* Depth testing done in screen space *after* fragment shader is run
  * Aside: also done after stencil test, but more on that next chapter.
  * Screen space coordinate related directly to viewport as defined by
    `glViewport`
    * Accessed via the `gl_FragCoord` variable.
      * X and Y are the screen-space coordinates, while Z is the depth value
      * So Z is what gets compared to the depth buffer's content.

* Aside on Early Depth Testing
  * Most modern GPUs support *early depth testing*
  * Depth test ran before fragment shader is ran.
  * If a fragment is clearly going to be behind another object, we can
    discard and save on computations
  * If a fragment shader writes to the depth buffer, we cannot do
    early depth testing
  * But if not, then its usually a good idea to forego the fragment shader
    since it is so expensive.

* To enable depth testing (disabled by default), use `glEnable(GL_DEPTH_TEST)`.
* Then, just like color buffer, need to clear depth buffer bit:
  `glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT)`

* There are scenarios where you want to read from depth buffer, but not write
  to it. To disable writing/updating depth buffer while still using it, you
  do `glDepthMask(GL_FALSE)`
  * Note, this only has an effect if depth-testing is enabled.

### Depth Test Function
* OpenGL lets us modify the actual depth comparison operator. We do this
  with `glDepthFunc(GL_LESS)`
* List of operators include:
  * `GL_ALWAYS`: Depth test always passes
  * `GL_NEVER`: Depth test never passes
  * `GL_LESS`: Passes if fragments depth value is less than the stored depth
    value
  * `GL_EQUAL`: Passes if fragment's depth value is equal to the stored depth
    value
  * `GL_LEQUAL`: Fragment depth less than or equal to stored depth
  * `GL_GREATER`: Fragment depth strictly greather than stored depth
  * `GL_NOTEQUAL`: Fragment depth not equal to stored depth
  * `GL_GEQUAL`: Fragment depth greather than or equal to stored depth.

* I did a test with `GL_ALWAYS` and essentially the fragments on top are the
  last ones rendered in the frame

### Depth Value Precision
* The depth buffer contains depth values between 0.0 and 1.0
* Depth buffer compares its contents with the depth values (or z-values) of all
  objects in the scene as seen from the viewer.
* These z-values in view space can be any value between the projection
  frustum's near and far planes.
* So how do we transform the z-values from view space to screen space?

* One option: linear transform
  * `F_depth = (z - near) / (far - near)`
* In practice this isn't used because of projection properties
  * Unspecified what these are exactly, but I guess it's a problem.

* Instead, we use a non-linear depth equation
  * Proportional to `1 / z`
  * Enormous precision when z is small, and much less when z is far away.
  * I think basically we take into acount: at far away, depth precision does
    not matter
* `F_depth = ((1/z) - (1/near)) / ((1 / far) - (1 / near))`

### Z-Fighting
* I don't need a shader to demonstrate what this is. I had it in cubit a few times.
* Why does this happen though?
  * Basically when two triangles are so closely aligned that the depth buffer
    does not have enough precision to figure out which one is in front of th
    other.
  * As a result they switch who is in front constantly
  * It lookes like they are fighting for the closest position
* This will particularly appear when objects are far away

#### Prevent Z-Fighting
* Basically dont have them too close
* Set near plane as far as possible
* Higher-precision depth buffer

## Chapter 2: Stencil Testing
* Once a fragment shader has processed a fragment, we perform the
  *stencil test*. This has the option to discard fragments just like the depth
  test.
* Once fragments pass the stencil test, they move on to the depth test which
  we discussed in the last chapter.
* The stencil test is based on another buffer called the *stencil buffer*

* The stencil buffer usually has 8 bits per stencil value
  * A total of 256 stencil values per pixel
  * We can set these stencil values to our liking, and we can discard or keep
    fragments whenever a particular fragment as a certain stencil value.

* Each windowing library needs to set up a stencil buffer for you.
  * While GLFW does it for you, not all of them do

* Stencil buffer operations let us set stencil buffer at specific values wherever
  we are rendering fragments. By changing the content of the stencil buffer while
  we are rendering, we're writing to the stencil buffer. The current or subsequent
  frames can read these values to dsicard or pass certain fragments.
* Set up is usually:
  1. Enable writing to the stencil buffer
  2. Render objets, updating content of stencil buffer
  3. Disable writing to the stencil buffer
  4. Render other objects. discarding certain fragments based on the content of
     stencil buffer

* Enable stencil buffer with `glEnable(GL_STENCIL_TEST)`
* Then clear: `glClear(GL_STENCIL_BUFFER_BIT)`

* There is an equivalent function to `glDepthMask`
  * Recall: allows us to read but disable writing
  * For stencil: `glStencilMask`
    * Allows us to set a bitmask that is ANDed with the stencil value
      about to be written to the buffer
    * So: `glStencilMask(0xFF)`: Each bit written to the stencil buffer as is
    * and: `glStencilMask(0x00)`: Each bit ends up as 0 in the stencil buffer (disables writes)
  * To be honest, I'm not really following this, but we will see an example
    hopefully in the code

### Stencil Functions
* We can control how stencil tests pass or fail, and how it should
  affect the stencil buffer.
* We configure two functions:
  1. `glStencilFunc`
    * Three params:
      1. `func`: Sets the stencil test function
        * `GL_NEVER`
        * `GL_LESS`
        * `GL_LEQUAL`
        * `GL_GREATER`
        * `GL_GEQUAL`
        * `GL_EQUAL`
        * `GL_NOTEQUAL`
        * `GL_ALWAYS`
      2. `ref` Specific reference value for the stencil test.
          The stencil buffer content is compare to this value
      3. `mask` Specific mask that is ANDed with both ref
          and stored stencil value before test compares them.
          Initially set to 1.
    * Example: `glStencilFunc(GL_EQUAL, 1, 0xFF)`
      * Tells OpenGL that whenever the stencil value of a fragment
        is equal to reference value 1, the fragment passes and is
        drawn. Otherwise, discared.
  2. `glStencilOp` contains three options where we choose what action to take:
    1. `sfail`: Action to take should stencil test fail
    2. `dpfail`: Action to take if stencil passes, but depth fails
    3. `dppass`: Action to take if stencil passes, and depth passes.
    * Our options are:
      * `GL_KEEP`: Keep currently stored stencil value
      * `GL_ZERO`: Stencil value is set to zero
      * `GL_REPLACE`: The stencil value is raplaced with reference value set
        with `glStencilFunc`
      * `GL_INCR`: The stencil value is increaded by 1 if it is lower than the max
        value
      * `GL_INCR_WRAP`: Same as `GL_INCR`, but it wraps back to 0 as soon as the
        maximum value is exceeded
      * `GL_DECR`: The stencil value is decreased by 1 if it is higher than the
        minimum value
      * `GL_DECR_WRAP`: Same as `GL_DECR`, but wraps it back to the maximum value
        if it is lower than 0.
      * `GL_INVERT`: Bitwise invert the current stencil buffer value.

### Object Outlining
* Trivial to do with stencil buffer

* To do so:
  1. Enable stencil writing
  2. Set the stencil op to `GL_ALWAYS` before drawing (to-be-outlined) objects,
     updating stencil buffer with 1s wherever the object's fragments are rendered.
  3. Render the objects
  4. Disable stencil writing with depth testing
  5. Scale each object by a small amount
  6. Use different fragment shader that outputs a single border color.
  7. Draw objects again, but only if their fragment's stencil values are not equal to 1.
  8. Enable depth testing again and restore stencil func to `GL_KEEP`

## Chapter 3: Blending
* Transparency within objects
* Implemented with blending - combining several colors togehter
* Transparency defined with *alpha* value

### Discarding Fragments
* Either show something or nothing at all
* See the code for the grass quad. It's pretty cool.

### Blending
* Discarding only works for total transparency or opaque.
* We need to utilize OpenGL's blending functionality for semi-transparent.

* First, we start by enabling blending: `glEnable(GL_BLEND)`
* It essentially implements the following equation:
  * `C_result = C_source * F_source + C_destination * F_destination`
  * `C_source` source color. This is the color output of the fragment shader.
  * `C_destination` destination color vector. This is what is currently stored
    in the color buffer.
  * `F_source` source factor value. Sets the impact of the alpha value on the
    source color.
  * `F_destination` destination factor value. Impact of the destination color

* After fragment shader has run, this blend equation is applied on the
  fragment's color output and what is currently in the color buffer.

* Rule of thumb: render the opaque stuff first, then transparent stuff after.
* How to choose `F` vals?
  * usually for transparent colors, the `F` is the alpha value
  * Then usually we just do `1 - F` for the opaque value

* In practice, how do we choose all this? `glBlendFunc`
* `glBlendFunc(sfactor, dfactor)`
  * We choose how to compute factor among the following:

* `GL_ZERO`: the factor is 0
* `GL_ONE`: factor is 1
* `GL_SRC_COLOR`: Factor is equal to the source color vector `C_source`
* `GL_ONE_MINUS_SRC_COLOR`: Factor is equal to 1 minus the source color vector `1 - C_source`
* `GL_DST_COLOR`: Factor is equal to the destination color vector `C_dest`
* `GL_ONE_MINUS_DST_COLOR`: Factor is equal to `1 - C_dest`
* `GL_SRC_ALPHA`: Factor is equal to the alpha component of the source color vector `C_source`
* `GL_ONE_MINUS_SRC_ALPHA`: Factor is equal to `1 - C_source.a`
* `GL_DST_ALPHA`: Factor is `C_dest.a`
* `GL_ONE_MINUS_SRC_ALPHA`: Factor is `1 - C_dest.a`
* `GL_CONSTANT_COLOR`: Factor is `C_const`
* `GL_ONE_MINUS_CONSTANT_COLOR`: Factor is `1 - C_const`
* `GL_CONST_ALPHA`: Factor is `C_const.a`
* `GL_ONE_MINUS_CONSTANT_ALPHA`: Factor is `1 - C_const.a`

* Note so I guess factor is actually a vector, so each color channel can theoretically have
  its own factor.
* To set `C_const`, use `glBlendColor`

* Example: `glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA)` will say the source color
  (so the computed fragment) will use its alpha as the factor, while the destination
  (so the color in the color buffer) will use one minus the source's alpha

* `glBlendFuncSeparate` will let you specify factors that are different for RGB and Alpha

* We can also specify the op we want to use, by default it is add, but we can set it
  with `glBlendEquaion`

* Problem: depth buffer doesn't account for transparency. So one transparent object will just
  occlude another

* Our solution to sort by distance to viewer isn't the best. There do exist
  *order independent transparency* techniques.

## Chapter 4: Face Culling
* If a face isn't visible from the user's perspective, then no reason to draw.
* Problem: how do we decide if a given face is visible from the player?
* Each side of a shape either *faces* the user (visible), or show its backside
  (not visible)
* OpenGL implements this: it is called *face culling*.
  * Only renders faces that are *front facing* relative to user, and discards all faces that are *back facing*
* How to decide if a face is front or back facing?
  * Winding order

### Winding Order
* When we define a list of vertices, they must either be in clockwise, or counter-clockwise order.
  * This is as seen from the center of the triangle
  * Specifically, you define vertex order you do it as if it is facing you.
  * Each triangle should be counter-clockwise as if you were directly facing it.
* At rasterization stage: look at actual winding order (relative to viewer)
* So triangles (assuming specified in counter-clockwise order **as if the user can see them**)
  that are in counter clockwise order from user at rasterization time are
  rendered.
  * Triangles not in clockwise order relative to viewer are discarded.

### Face Culling
* To enable face culling: `glEnable(GL_CULL_FACE)`

* `glCullFace` to choose which face gets culled
  * `GL_BACK`: Back face - default
  * `GL_FRONT`: Front face
  * `GL_FRONT_AND_BACK`: Both

* `glFrontFace`: Can choose either counter-clockwise (`GL_CCW`) or clockwise (`GL_CW`)
  to be definition of a front face

## Chapter 5: Framebuffers
* Combination of a color, depth, and stencil buffers is called a *framebuffer*
* OpenGL - you can define your own framebuffers
  * With color, depth, and stencil

### Creating a Framebuffer
* use `glGenFramebuffers` to create
* Bind with `glBindFramebuffer`
  * Bind to `GL_FRAMEBUFFER` to target all read and write operations to
    the given framebuffer object.
  * You can also specify a read or write only target using
    `GL_READ_FRAMEBUFFER` or `GL_DRAW_FRAMEBUFFER` respectively.
  * If you use `GL_READ_FRAMEBUFFER`, then you can read pixels from it
    via `glReadPixels`.

* The frame buffer needs the following to be complete and thus usable:
  1. We need one attachment attached to it (color, depth, or stencil)
  2. We need at least one color attachment
  3. All attachments need to be complete too (reserved memory)
  4. Each attachment should have the same number of samples (covered in a later
     chapter)

* *Offscreen rendering* is when you use a framebuffer that is not the default
  one.

* *Attachment* is a memory location that can act as a buffer for the framebuffer.
  * Think of it like an image.
  * Can either be a texture or a *renderbuffer* object

### Texture Attachments
* We create a texture and rendering commands simply write to the texture as if
  it was a color or depth or stencil buffer.
* Advantage: Render output stored inside the texture image which we can easily
  use in our shaders.

### Renderbuffer Object Attachments
* Unlike a texture, this cannot be directly read from
* No conversion to texture-specific formats
* So benefit: more memory optimizations since not converting and reading/writing
  in specific ways.
* Can still read via slow `glReadPixels`

### Kernel Effects
* Classic Graphics thing is convolution using kernels
* *kernel* is a small matrix centered on the current pixel
  that mulitplies surrounding pixel values by its values then adds
  them together
* Basically takes weighted sum of all pixels in an area
  * Usually adds up to 1.

## Chapter 6: Cubemaps
* Different texture types
* Cubemap: 6 individual 2D textures
  * Each one side of a cube
  * Benefit: Can sample cube map using a direction vector
    * OpenGL doesn't even require unit direction vector

### Creating a Cubemap

* `GL_TEXTURE_CUBE_MAP_POSITIVE_X`: Right
* `GL_TEXTURE_CUBE_MAP_NEGATIVE_X`: Left
* `GL_TEXTURE_CUBE_MAP_POSITIVE_Y`: Top
* `GL_TEXTURE_CUBE_MAP_NEGATIVE_Y`: Bottom
* `GL_TEXTURE_CUBE_MAP_POSITIVE_Z`: Back
* `GL_TEXTURE_CUBE_MAP_NEGATIVE_Z`: Front

### Skybox
* Perfect for cubemap
* Should have done it for cubit. Oh well

## Chapter 7: Advanced Data
* Alternative approaches to managing buffers

* What is a buffer? It's just an object that manages a piece of memory
  in the GPU.
  * We give it meaning when binding to a specific *buffer target*
    * Example: A buffer is only a vertex array buffer when we bind it
      to `GL_ARRAY_BUFFER`

* Usually we use `glBufferData` This allocates memory for a buffer and then
  stores data we give it.
  * If you give it `NULL` it will just allocate but not fill the data.
  * This is perfect for 99% of the work: allocate buffer and come back to it
    later

* What if we wanted to fill a part of the buffer?
* `glBufferSubData`
  * Target, offset, size of data to copy, and actual data to copy
  * Example: `glBufferSubData(GL_ARRAY_BUFFER, 24, sizeof(data), data)`
    * Looking at the bound buffer for `GL_ARRAY_BUFFER`, we go from
      bytes 24 to 24 + `sizeof(data)` and in those indices we fill with
      the corresponding bytes in `data`

* Another option: get a pointer to the buffer's memory and directly
  copy the data in memory yourself with `glMapBuffer`

```
float data[] = {
  0.5f, 1.0f, -0.35f,
  ...
};

glBindBuffer(GL_ARRAY_BUFFER, buffer_id);
void* ptr = glMapBuffer(GL_ARRAY_BUFFER, GL_WRITE_ONLY);
memcpy(ptr, data, sizeof(data));
glUnmapBuffer(GL_ARRAY_BUFFER);
```

* Note that using `glMapBuffer` requires manual synchronization with GPU, so
  keep that in mind!

### Batching Vertex Attributes
* Using `glVertexAttribPointer`, we are able to specify the attribute layout
  per vertex. It is in the form `123123123`
* An alternative approach: batch it like: `111222333`
* We can do this with `glBufferSubData`:

```
float positions[] = { ... };
float normals[] = { ... };
float tex[] = { ... };

// Fill buffer
glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(positions), &positions);
glBufferSubData(GL_ARRAY_BUFFER, sizeof(positions), sizeof(normals), &normals);
glBufferSubData(GL_ARRAY_BUFFER, sizeof(positions) + sizeof(normals), sizeof(tex), &tex);

```

* Then we update the vertex attribute pointers to reflect these changes:

```
// Positions
glVertexAttribPointer(
  0,
  3,
  GL_FLOAT,
  GL_FALSE,
  3 * sizeof(float),
  0
);

// Normals
glVertexAttribPointer(
  1,
  3,
  GL_FLOAT,
  GL_FALSE,
  3 * sizeof(float),
  (void*)(sizeof(positions)
);

// Texture Coordinates
glVertexAttribPointer(
  2,
  2,
  GL_FLOAT,
  GL_FALSE,
  2 * sizeof(float),
  (void*)(sizeof(positions) + sizeof(normals))
);
```

* So in this set up, the stride becomes the size of the attribute in bytes.
* Generally though, interleaved is preferred since the attributes are closer
  alligned in memory.

### Copying Buffers
* What if we want to copy one buffer to another?
* We can do this with `glCopyBufferSubData`:
* Args are:
  * `readtarget`
  * `writetarget`
  * `readoffset`
  * `writeoffset`
  * `size`

* Pretty straight forward, but what if we want to copy data into two different
  buffers that are used for say the vertex array buffer?
  * For this reason, OpenGL has targets `GL_COPY_READ_BUFFER` and `GL_COPY_WRITE_BUFFER`

```
glBindBuffer(GL_COPY_READ_BUFFER, vbo1);
glBindBuffer(GL_COPY_WRITE_BUFFER, vbo2);

glCopyBufferSubData(
  GL_COPY_READ_BUFFER,
  GL_COPY_WRITE_BUFFER,
  0,
  0,
  sizeof(float) * 8
);
```
  

## Chapter 8: Advanced GLSL
* *Uniform Buffer Objects*

### GLSL's Built-In Variables

#### Vertex Shader Variables
* `gl_PointSize`
  * Per-vertex dimensions of a point
  * To set, must call `glEnable(GL_PROGRAM_POINT_SIZE)`
  * Example:

```
void main() {
  gl_Position = proj * view * model * vec4(pos, 1.0);
  gl_PointSize = gl_Position.z;
}
```

* `gl_VertexID`
  * This is an input we can only read from
  * Is an integer that holds the id of the current vertex we are drawing.
  * When doing indexed rendering with `glDrawElements`, this variable holds
    the current index of the vertex we're drawing.
  * When doing `glDrawArrays`, it is the number of the currently processed
    vertex since the start of the render call.

#### Fragment Shader Variables
* `gl_FragCoord`
  * X and Y position are window/screen space coordinates of the fragment
    * Originate from bottom left of the window.
    * So in our program, `gl_FragCoord.x` is between 0 and 800, and
      `gl_FragCoord.y` is between 0 and 600.
  * Z position is depth value of particular fragment.

* `gl_FrontFacing`
  * Tells us if current fragment is part of a front-facing or back-facing face.
  * Could render a different texture for front or back-facing

* `gl_FragDepth`
  * Can set depth of current fragment with `gl_FragDepth`
  * If not set, as has been the case, it takes the value `gl_FragCoord.z`
  * Note if we set this value, early depth-testing gets disabled.
  * One weird thing you can do (OpenGL 4.2 onwards):

```
layout (depth_<condition>) out float gl_FragDepth;
```

* `<condition>` can be:
  * `any`: The default value, disables early depth testing
  * `greater`: You can only make the depth value larger compared to `gl_FragCoord.z`
  * `less`: You can only make the depth value smaller compared to `gl_FragCoord.z`
  * `unchanged`: If you write to `gl_FragDepth`, you will write exactly `gl_FragCoord.z`
* This allows early depth testing when some conditions are held
* Example:

```
#version 420 core
out vec5 frag_color;

layout (depth_greater) out float gl_FragDepth;

void main() {
  frag_color = vec4(1.0);
  gl_FragDepth = gl_FragCoord.z + 0.1;
}
```

### Interface Blocks
* A way to organize variables
* Use `in` or `out` keyword
* As long as the interface block names are equal in the vert and frag
  shaders, their corresponding input and output is matched together.
* It seems like this is just to organize input and output names.

### Uniform Buffer Objects
* One problem we've seen: having to *constantly* set repeated uniforms
  on several shaders
* *Uniform Buffer Objects*: we can declare a set of global uniform variables
  that remain the same over any number of shader programs. We set the relevant
  uniforms only **once** in fixed GPU memory.
  * We still must set the ones unique per-shader as we've done before.
* We put the contents into a *uniform block*

```
#version 330 core
layout (location = 0) in vec3 pos;

layout (std140) uniform matrices {
  mat4 proj;
  mat4 view;
};

uniform mat4 model;

void main() {
  gl_Position = proj * view * model * vec4(pos, 1.0);
}
```

* the `layout (std140)` says the currently defined uniform block uses a specific
  memory layout for its content
  * It sets the *uniform block layout*

#### Uniform Block Layout
* Recall: a buffer is nothing more than a reserved piece of global GPU memory.
  * It has no information on the actual structure of its data
* So we've a problem: how do we tell OpenGL what parts of the memory correspond
  to which uniforms in our shader?

* Example uniform block:

```
layout (std140) uniform example_block {
  float val;
  vec3 color;
  mat4 view;
  float params[3];
  bool is_norm;
  int offset;
};
```
* For each uniform here, we want:
  1. size in bytes
  2. offset from start of the block
* Why? So we can place them in the buffer in their respective order.

* Size of each element is clearly stated in OpenGL and directly corresponds
  to C++ data types.
  * What OpenGL Does *NOT* state: *spacing* between variables.
  * So padding is left to hardware... barf

* By default, GLSL uses a uniform memory layout called a *shared* layout
  * Once the offsets are defined by the hardware, they are consistently *shared*
    between multiple programs 
  * With a shared layout, GLSL can reposition uniforms for optimizations
    as long as the variables' order remains intact.

* Above is great, but requires a lot of work from us
* So instead, we use the `std140` layout.
* The `std140` layout **explicitly** states the memory layout for each variable
  type by standardizing their respective offsets governed by a set of rules.
  * Since it is standardized, we can manually figure out the offsets of each
    variable.

* So how does this work?

* Each variable has a *base alignment* equal to the space the variable takes
  including padding
* For each variable, we calculate its *aligned offset*: the byte offset of a
  variable from the start of the block.
* The algined byte offset **must** be equal to a multiple of its base
  alignment

* Scalars: `int`, `float`, `bool`
  * Each scalar has a base alignment of N
* Vector
  * Either 2N or 4N. So `vec3` has a base alignment of 4N
* Array of scalars or vectors
  * Each element has a base alignment equal to a `vec4`
* Matrices
  * Stored as a array of column vectors, where each of those vectors
    has a base alignment of `vec4`
* Struct
  * Equal to the computed size of its elements according to the
    previous rules, but padded to a multiple of the size of a `vec4`

* Example:

```
layout (std140) uniform example_block {
  // Item             // Base Alignment       // Offset
  float val;          // 4                    // 0
  vec3 color;         // 4 * 4 = 16           // 16  (offset a multiple of base alignment of 16)
  mat4 view;          // 16                   // 32  (column 0)
                      // 16                   // 48  (column 1)
                      // 16                   // 64  (column 2)
                      // 16                   // 80  (column 3)
  float params[3];    // 16                   // 96  (params[0])
                      // 16                   // 112 (params[1])
                      // 16                   // 128 (params[2])
  bool is_norm;       // 4                    // 144
  int offset;         // 4                    // 148
};
```

### Using Uniform Buffers
* See the code. This is cool stuff!

## Chapter 9: Geometry Shader
* Between the vertex and fragment shaders
* It takes a set of points that form a single primitive
  * So points, triangles, etc.
* The geometry shader then transforms them as needed before
  sending them to the next stage.

* Example:

```
#version 330 core
layout (points) in;
layout (line_strip, max_vertices = 2) out;

void main() {
  gl_Position = gl_in[0].gl_Position + vec4(-0.1, 0.0, 0.0, 0.0);
  EmitVertex();

  gl_Position = gl_in[0].gl_Position + vec4( 0.1, 0.0, 0.0, 0.0);
  EmitVertex();

  EndPrimitive();
}
```

* At the start, we declare the type of primitive input we're recieving
  from the vertex shader
* Then we specify the type of output
  * Seems to be only points, line strips, and triangle strips.
  * Also requires a max number of vertices to output

* GLSL gives us `gl_in` that looks something like:

```
in gl_Vertex {
  vec4  gl_Position;
  float gl_PointSize;
  float gl_ClipDistance[];
} gl_in[];
```

* Declared as an array because most render primtitves contain
  more than 1 vertex.
  * The geometry shader recieves **all** vertices of a primitive as its
    input


### Using Geometry Shaders
* I'm skipping actually adding this stuff beyond notes
* Should note: to compile you use `glCreateShader(GL_GEOMETRY_SHADER)`
* And then compile and link like usual.
* Just like the vertex to frag you can (and indeed must) forward variables
  like colors, texture coordinates, etc.
* A great idea: use a geometry shader to visualize normals

## Chapter 10: Instancing
* *Instancing*: Send all the data once, then draw multiples with this data
* So you got a single grass asset, and you draw it once but with several model
  matrices for example to get 1000s of them for super cheap
* Use `glDrawArraysInstanced` or `glDrawElementsInstanced`
  * Take an instance count that sets the number of instances we want to render.
* You send all the instance data once, plus a number of instances, and the GPU
  does the rest
* Seems to be a basic application of GPU performance ideas

* In GLSL, we utilize the `gl_InstanceID` to access the particular model matrix
  or what have you for our shader
  * Starts at 0 and increments for each instance

### Basic Application
* This application will remain here, since I don't feel like rewriting my main.cpp
  with this.

* So first, here is the quad we will render multiple times - in the C++ code:

```
float quadVertices[] = {
  // positions     // colors
  -0.05f,  0.05f,  1.0f, 0.0f, 0.0f,
   0.05f, -0.05f,  0.0f, 1.0f, 0.0f,
  -0.05f, -0.05f,  0.0f, 0.0f, 1.0f,

  -0.05f,  0.05f,  1.0f, 0.0f, 0.0f,
   0.05f, -0.05f,  0.0f, 1.0f, 0.0f,   
   0.05f,  0.05f,  0.0f, 1.0f, 1.0f		    		
};  
```

* Nothing crazy here, just a single small quad in NDC
* Now lets see the fragment shader to render this quad:

```
#version 330 core

out vec4 frag_color;

in vec3 f_color;

void main() {
  frag_color = vec4(f_color, 1.0);
}
```

* Again, nothing new here.
* Let's see the vertex shader

```
#version 330 core
layout (location = 0) in vec2 attr_pos;
layout (location = 1) in vec3 attr_color;

out vec3 f_color;

uniform vec2 offsets[100];

void main() {
  vec2 offset = offsets[gl_InstanceID];
  gl_Position = vec4(attr_pos + offset, 0.0, 1.0);
  f_color = attr_color;
}
```

* Now things get interesting: we use `gl_InstanceID` to access
  a uniform array of offsets. So each instance gets its own position.
  We see now how we can render 100 quads for basically the price of one.
  All the work is done on the GPU - the CPU simply passes the data once.
  The rendering is no longer bound by Host overhead (CPU). Nor is it
  bound by memory transfers (we only do it once). So it is probably
  compute-bound

* So first, before we talk problems - lets see how the CPU sets this
  up:

```
glm::vec2 translations[100];
int index = 0;
float offset = 0.1f;
int x;
int y;

for (y = -10; y < 10; y+= 2) {
  for (x = -10; x < 10; x += 2) {
    translations[index].x = (float)x / 10.0f + offset;
    translations[index].y = (float)y / 10.0f + offset;
    index++;
  }
}
```

* In our first bit of code, we create 100 translation vectors which we
  set according to x and y variables. The details here don't matter beyond
  the fact that, on the CPU, we set up our translations in a manner like
  this.

* Now, with our translations defined, let's see how we might put them on
  the shader to user. This is no different than what we've seen with
  uniforms before:

```
unsigned int i;
shader.use();
for (i = 0; i < 100; i++) {
  shader.setVec2(("offsets[" + std::to_string(i) + "]"), translations[i])
}
```

* Again, just like our other unfiforms, we search them symbolically by
  finding say "offsets[10]" in our code.

* So we've set up our shader, and our uniforms like normal. The last step
  is to render:

```
shader.use();
glBindVertexArray(quad_vao);
glDrawArraysInstanced(GL_TRIANGLES, 0, 6, 100);
```

* And voila! 100 quads in one draw call.

### Instanced Arrays
* Alright, so our example of 100 quads was great. But there's a problem
* 100 quads is good, but it's not that much.
* Say we wanted to render a grassy meadow - with thousands of grass
  quads.
* Well why not upgrade 100 to say 10000?
* Unfortunately, this is not possible in our current set up - OpenGL
  usually defines strict limits to the number of uniforms our shaders
  can use.
* So to get more, we need an alternative

* Enter: instanced arrays.
  * Our instances all the sudden become a vertex attribute.
  * So we can instantly give the GPU way more data automatically
  * But, intead of updating *per vertex* we update *per instance*

* With vertex attributes, at the start of each run of the vertex shader,
  the GPU will retrieve the next set of vertex attributes that belon
  to the current vertex.
  * But with instanced rendering, the vertex shader only updates the
    content of the vertex attribute per instance.

* Alright, let's see this in action. Let's start with our vertex shader:

```
#version 330 core
layout (location = 0) in vec2 attr_pos;
layout (location = 1) in vec3 attr_color;
layout (location = 2) in vec2 attr_offset;

out vec3 f_color;

void main() {
  gl_Position = vec4(attr_pos + attr_offset, 0.0, 1.0);
  f_color = attr_color;
}
```

* This is nothing fancy, but note how we no longer use `gl_InstanceID` and access
  attr offset directly.
* So because `attr_offset` is a vertex attribute, we must set it up much like our
  `position` and `color` attributes:

```
unsigned int instance_vbo;
glGenBuffers(1, &instance_vbo);
glBindBuffer(GL_ARRAY_BUFFER, instance_vbo);
glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec2) * 100, &translations[0], GL_STATIC_DRAW);
glBindBuffer(GL_ARRAY_BUFFER, 0);
```

* So setting up our offsets is no different than any other buffer. We generate, bind, copy, and unbind.
* But enabling this attribute gets a little more interesting:

```
glBindBuffer(GL_ARRAY_BUFFER, instance_vbo);
glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
glEnableVertexAttribArray(2);
glBindBuffer(GL_ARRAY_BUFFER, 0);
glVertexAttribDivisor(2, 1);
```

* Setting vertex attrib pointer is no different:
  * For attribute 2, it takes 2 items the size of a float, and to go from one
    item to the next, we simply move 2 floats over, and start at byte 0.
  * But note how the `instance_vbo` is part of its own array. This is important
    for instancing in this case.
* And furthermore, note the new function: `glVertexAttribDivisor`. This tells
  OpenGL *when* to update the next attribute on our draw call. It says:
  "for attribute 2, we go to the next vec2 every 1 instance". If the second argument
  is 0, it updates for every vertex. Otherwise. For every `n` instances (n being this
  value), we go to the next item.

## Chapter 11: Anti-Aliasing
* **Jagged edges**: a problem for most, but I - a weirdo - enjoy their pixelated
  glory
* Alas, I must set ego aside and accept that most people do not like them

* So where does this "problem" come from?
  * They appear due to how the rasterizer transforms vertex data into
    actual fragments

* Condition of clearly seeing the pixel formations an edge is composed of
  is called *aliasing*

* One of the first solutions: *Super-Sample Anti Aliasing*: Render scene at
  a higher resolution, scale to target
  * Performance cost - but with powerful GPUs these days, is it still?
    Something I can look into

* Derivative of this, is a more common technique called *multisample anti-aliasing*
  * Built into OpenGL too, it would seem

### Multisampling
* Before we get int anti-aliasing, we need to understand OpenGL's rasterizer
* Recall rasterizing happens *between* the vertex and fragment shader
  stages
  * In fact it is the step where we take vertex data and produce our rendered
    fragments
  * So, we've a problem: vertex coordinates can take theoretically any
    coordinate, whereas fragments are bound by the resolution of the screen.
    * So there's basically never a case where we have a one to one mapping
      of vertex and fragment coordinates.
    * So how do we choose the fragment/screen coordinate each vertex
      is at?
* So when a red triangle covers the center of a pixel, in single-sampling,
  the whole pixel is colored red
  * If only a sliver is covered, then its not colored by the red triangle.
  * So we get a very "binary" thing going, and it becomes very pixelated
    * Again, peak aesthetics in my opinion, but I'm in the minority here.
* What multi-sampling does is has multiple sample points per pixel.
  And when a triangle covers part of it, say 1, 2, or 3 out of 4 sample
  points, the final color of the pixel is a weighted sum
  * The depth/stencil buffer gets increased to choose sub-sample
    coverage
* Okay there was a lot of stuff I kinda glossed over in terms of like
  what does this do to our buffers and how do depth tests work n stuff
  like that. I've gone through like 33 of these lessons and I'm kinda
  burnt out.

### MSAA in OpenGL
* To make this work in OpenGL, we need a new buffer that can store
  a given amount of multisamples and this is called a *multisample buffer*
* Long story short, OpenGL/GLFW tend to do all the work for you

### Off-screen MSAA
* Okay in my opion, I didn't see much of a change. And the tutorial I think
  accounts for it.
  * The problem is, we are on our own if we want to use our own framebuffers.
    In our modern, state-of-the-art engine with a post-processing pass, we
    most certainly do!

* We've two methods: texture attachments and renderbuffer attachments

#### Multisampled Texture Attachments
* Use `glTexImage2DMultiSample`
* Accepts `GL_TEXTURE_2D_MULTISAMPLE` as its texture target
* The use `glFramebufferTexture2D` as normal, but our
  texture type is `GL_TEXTURE_2D_MULTISAMPLE`

#### Multisampled Renderbuffer Objects
* Same as before too, but use `glRenderbufferStorageMultisample` instead of
  `glRenderbufferStorage`

#### Render to Multisampled Framebuffer
* Rendering is more tricky
  * A multisample surface needs to be downscaled or *resolved* to something
    we can work with
  * This is done via `glBlitFramebuffer`
* And in essence, to do post-processing, we'd need an intermediate fbo
  that we blit the multisampled FBO to, then use that intermediate fbo
  in our post-process pass

### Custom Anti-Aliasing Algorithm
* You can pass the multisampled texture image to a fragment shader instead
  of first resolving it. You take a `uniform sampler2DMS` in, and fetch with
  `texelFetch(sampler, tex_coord, 3)`
  * 3 being the 4th (0, 1, 2, 3) subsample
* Okay I'm done. Perhaps some day I'll go through the effort of adding
  multisampling anti-aliasing to my learning here.
