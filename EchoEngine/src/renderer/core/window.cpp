#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <renderer/core/window.h>
#include <renderer/core/camera.h>

Window::Window() {
    this->generateWindow();
}

/**This function will ajust the viewport based on the resize of the window */
void Window::win_framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

// glfw: whenever the mouse moves, this callback is called
// -------------------------------------------------------
void Window::win_mouse_callback(GLFWwindow* window, double xposIn, double yposIn) {

    Window* self = static_cast<Window*>(glfwGetWindowUserPointer(window));

    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (self->firstMouse)
    {
        self->lastX = xpos;
        self->lastY = ypos;
        self->firstMouse = false;
    }

    float xoffset = xpos - self->lastX;
    float yoffset = self->lastY - ypos; // reversed since y-coordinates go from bottom to top

    self->lastX = xpos;
    self->lastY = ypos;

    self->camera.ProcessMouseMovement(xoffset, yoffset);
}

/**
This function will wait for a input
*/
void Window::processInput() {
    if (glfwGetKey(this->window, GLFW_KEY_ESCAPE) == GLFW_PRESS) { //If we press ESC the window should close
        glfwSetWindowShouldClose(this->window, true); //Set the should close state to true
    }

    float currentFrame = glfwGetTime();
    this->deltaTime = currentFrame - this->lastFrame;
    this->lastFrame = currentFrame;

    if (glfwGetKey(this->window, GLFW_KEY_W) == GLFW_PRESS)
        this->camera.ProcessKeyboard(FORWARD, this->deltaTime);
    if (glfwGetKey(this->window, GLFW_KEY_S) == GLFW_PRESS)
        this->camera.ProcessKeyboard(BACKWARD, this->deltaTime);
    if (glfwGetKey(this->window, GLFW_KEY_A) == GLFW_PRESS)
        this->camera.ProcessKeyboard(LEFT, this->deltaTime);
    if (glfwGetKey(this->window, GLFW_KEY_D) == GLFW_PRESS)
        this->camera.ProcessKeyboard(RIGHT, this->deltaTime);

    // Toggle ImGui visibility with F1 key
    bool f1NowPressed = glfwGetKey(this->window, GLFW_KEY_F1) == GLFW_PRESS;
    if (f1NowPressed && !this->f1WasPressed) {
        this->imguiVisible = !this->imguiVisible;
        glfwSetInputMode(this->window, GLFW_CURSOR, this->imguiVisible ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED);
        this->camera.cameraLocked = this->imguiVisible;
        this->firstMouse = true;
    }
    this->f1WasPressed = f1NowPressed;
}

GLFWwindow* Window::generateWindow() {

    glfwInit(); //Initializes the GLFW Library

    //This function will define a value for a specific option (https://www.glfw.org/docs/latest/window.html)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); //This is required for macos
    
    window = glfwCreateWindow(this->SCR_WIDTH, this->SCR_HEIGHT, "EchoEngine", NULL, NULL); //This will instanciate the window


    if (window == NULL) //Check if window was created successfull
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return NULL;
    }

    glfwMakeContextCurrent(window); //This will tell opengl to make the context of the window the main one on the current thread
    glfwSetInputMode(this->window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    //Initialized Glad
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return NULL;
    }

    glViewport(0, 0, this->SCR_WIDTH, this->SCR_HEIGHT);//This will create the viewport for our main window

    

    //Every window resize we execute the framebuffer_size_callback function
    glfwSetWindowUserPointer(this->window, this);
    glfwSetFramebufferSizeCallback(this->window, Window::win_framebuffer_size_callback);
    glfwSetCursorPosCallback(this->window, Window::win_mouse_callback);

    //Enable Depth Buffer
    glEnable(GL_DEPTH_TEST);

    // Initialize ImGui AFTER creating window and OpenGL context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
        
    // Setup ImGui style
    ImGui::StyleColorsDark();
    
    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(this->window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    return window;
}

GLFWwindow* Window::getWindow() {
    return this->window;
}

const Camera& Window::getCamera() {
    return this->camera;
}

int Window::getWindowWidth() {
    int width, height;
    glfwGetFramebufferSize(this->window, &width, &height);
    return width;
}

int Window::getWindowHeight() {
    int width, height;
    glfwGetFramebufferSize(this->window, &width, &height);
    return height;
}

float Window::getAspectRatio() {
    int width, height;
    glfwGetFramebufferSize(this->window, &width, &height);
    return static_cast<float>(width) / static_cast<float>(height);
}

void Window::beginImGuiFrame() {
    // Start ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void Window::endImGuiFrame() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void Window::loadMainMenu() {
    if (this->imguiVisible) {
        ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f), ImGuiCond_Always);
        ImGui::Begin("Debug Info", nullptr, ImGuiWindowFlags_NoMove |
                                         ImGuiWindowFlags_NoResize |
                                         ImGuiWindowFlags_AlwaysAutoResize |
                                         ImGuiWindowFlags_NoCollapse |
                                         ImGuiWindowFlags_NoSavedSettings);
        ImGui::Text("Application average %.1f FPS", ImGui::GetIO().Framerate);
        ImGui::Text("OpenGL Version: %s", glGetString(GL_VERSION));
        ImGui::Text("Renderer: %s", glGetString(GL_RENDERER));
        ImGui::Text("Vendor: %s", glGetString(GL_VENDOR));
        ImGui::End();
    }
}

void Window::destroyImGui() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}




