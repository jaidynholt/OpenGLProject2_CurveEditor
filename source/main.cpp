// main.cpp
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <iostream>
#include <vector>
#include "PointsObject.hpp"

// Function prototypes
int initWindow(void);
static void mouseCallback(GLFWwindow*, int, int, int);
int getPickedIndex();
glm::vec3 getWorldPosition(const glm::mat4& viewMatrix,
                           const glm::mat4& projectionMatrix);



const GLuint windowWidth = 1024, windowHeight = 768;
GLFWwindow* window;

// The point that is currently selected.
int currSelected =-1;


int main() {
    // ATTN: REFER TO https://learnopengl.com/Getting-started/Creating-a-window
    // AND https://learnopengl.com/Getting-started/Hello-Window to familiarize yourself with the initialization of a window in OpenGL
    
    if (initWindow() != 0) return -1;

    glm::mat4 projectionMatrix = glm::ortho(-4.0f, 4.0f, -3.0f, 3.0f, 0.0f, 100.0f); // In world coordinates

    // Display 8 points on the screen each of a different color and arranged uniformly on a circle.
    int numPoints = 8;
    float radius = 1.0f;

    std::vector<glm::vec3> pointsPositions;
    std::vector<glm::vec3> pointsColors;

    for (int i = 0; i < numPoints; i++) {
        float angle = (360.0f / numPoints) * i;
        pointsPositions.push_back(
            glm::vec3(
                glm::rotate(
                    glm::mat4(),
                    glm::radians(angle),
                    glm::vec3(0.0f, 0.0f, 1.0f)
                )
                * glm::vec4(radius, 0.0f, 0.0f, 1.0f)
            )
        );

    }
    PointsObject pointsObj(
        pointsPositions, 
        {
            {1.0f, 0.0f, 0.0f},
            {1.0f, 1.0f, 0.0f},
            {0.0f, 1.0f, 0.0f},
            {0.0f, 1.0f, 1.0f},
            {0.0f, 0.0f, 1.0f},
            {1.0f, 0.0f, 1.0f},
            {0.7f, 0.7f, 0.7f},
            {0.3f, 0.3f, 0.3f},
        });
    
    
    double lastTime = glfwGetTime();
    int nbFrames = 0;
    do {
        
        // Timing
        double currentTime = glfwGetTime();
        nbFrames++;
        if (currentTime - lastTime >= 1.0){ // If last prinf() was more than 1sec ago
            printf("%f ms/frame\n", 1000.0 / double(nbFrames));
            nbFrames = 0;
            lastTime += 1.0;
        }
        
        
        glm::mat4 viewMatrix = glm::mat4(1.0f); // Identity matrix

        
        if(currSelected >= 0){
            // Dragging
            glm::vec3 worldPos = getWorldPosition(viewMatrix, projectionMatrix);
            pointsObj.updatePoint(currSelected, worldPos);
        }
        else if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT)){
            // Draw picking for P2aTask2
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            pointsObj.drawPicking(viewMatrix, projectionMatrix);
            currSelected = getPickedIndex();
            
            std::cout << "Picked id: " << currSelected << std::endl;
                        
        }
        if(!glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) && currSelected != -1){
            pointsObj.resetColors();    // reset colors back to original (unhighlight)
            currSelected = -1;  // reset currSelected to none
        }
        
        
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        // DRAWING the SCENE
        
        pointsObj.draw(viewMatrix, projectionMatrix);
        
        
        glfwSwapBuffers(window);
        glfwPollEvents();

    } // Check if the ESC key was pressed or the window was closed
    while (glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS &&
    glfwWindowShouldClose(window) == 0);

    glfwTerminate();
    return 0;
}

// Initialize GLFW and create a window
int initWindow() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_SAMPLES, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // FOR MAC

    window = glfwCreateWindow(windowWidth, windowHeight, "Lastname,FirstName(ufid)", NULL, NULL);
    if (window == NULL) {
        fprintf(stderr, "Failed to open GLFW window.\n");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // Initialize GLEW
    glewExperimental = true; // Needed for core profile
    if (glewInit() != GLEW_OK) {
        fprintf(stderr, "Failed to initialize GLEW\n");
        return -1;
    }
    
    // Set up inputs
    glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_FALSE);
    glfwSetCursorPos(window, windowWidth / 2, windowHeight / 2);
    glfwSetMouseButtonCallback(window, mouseCallback);
    
    // Dark blue background
    glClearColor(0.0f, 0.0f, 0.4f, 0.0f);
    // Enable depth test
    glEnable(GL_DEPTH_TEST);
    // Accept fragment if it closer to the camera than the former one
    glDepthFunc(GL_LESS);
    // Cull triangles which normal is not towards the camera
    glEnable(GL_CULL_FACE);
    // Make points big
    glPointSize(20.0f);
    
    return 0;
}

static void mouseCallback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        std::cout << "Left mouse button pressed" << std::endl;
    }
}

int getPickedIndex(){
    glFlush();  // send pending draw commands to GPU immediately - SLOW
    glFinish(); // wait for draw commands to finish - SLOW
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);  //configure how glReadPixels will behave with respect to memory alignment

    // get mouse position
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);

    // set mouse position relative to window
    int width, height;
    glfwGetWindowSize(window, &width, &height);
    xpos = xpos / width;
    ypos = ypos / height;

    // set mouse position relative to buffer
    glfwGetFramebufferSize(window, &width, &height);
    xpos = xpos * width;
    ypos = ypos * height;

    // change the y position to convert from window (start at top left) to openGL (start at bottom left)
    ypos = (double)height - ypos;
    //std::cout << "x: " << xpos << ", y: " << ypos << std::endl;

    // read pixel at mouse position into data
    unsigned char data[4];
    glReadPixels(xpos, ypos, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, data);

    int pickedId = data[0] - 1;
    return pickedId;
}
glm::vec3 getWorldPosition(const glm::mat4& viewMatrix,
                           const glm::mat4& projectionMatrix)
{ 
    // get viewport
    // reference: https://nehe.gamedev.net/article/using_gluunproject/16013/
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);   // retrieves viewport values X, Y, width, height
    //std::cout
    //    << "viewportX:" << (double)viewport[0]
    //    << "viewportY:" << (double)viewport[1]
    //    << "viewportW:" << (double)viewport[2]
    //    << "viewportH:" << (double)viewport[3]
    //    << std::endl;

    // get mouse position
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);

    // set mouse position relative to window
    int width, height;
    glfwGetWindowSize(window, &width, &height);
    xpos = xpos / width;
    ypos = ypos / height;

    // set mouse position relative to buffer
    glfwGetFramebufferSize(window, &width, &height);
    xpos = xpos * width;
    ypos = ypos * height;

    // change the y position to convert from window (start at top left) to openGL (start at bottom left)
    ypos = (double)viewport[3] - ypos;
    //std::cout << "x: " << xpos << ", y: " << ypos << std::endl;

    // obtain world position
    glm::vec3 worldPos = glm::unProject(
        glm::vec3(xpos, ypos, 0.0),
        viewMatrix,
        projectionMatrix,
        glm::vec4(viewport[0], viewport[1], viewport[2], viewport[3])   // convert viewport to vec4
    );
        
    return worldPos;
}