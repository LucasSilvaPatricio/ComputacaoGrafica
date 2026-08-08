#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

void framebuffer_size_callback(GLFWwindow * window, int width,int height);
void processInput(GLFWwindow *window);
void InitImGUI(GLFWwindow * window);
void UpdateContext(void);
void ImGuiRender(ImDrawData *data);

using namespace std;

int main(){
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(800,600,"engine",NULL,NULL);

    if(window == NULL){
        std::cout<<"nao foi possivel criar glfw"<<std::endl;
        glfwTerminate();
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    InitImGUI(window);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    int sucess;
    char infoLog[512];
    unsigned int VBO;
    unsigned int vertexShader;
    unsigned int fragmentShader;
    unsigned int shaderProgram;
    unsigned int VAO;

    float vertices[] = {
        0.0f, 0.5f, 0.0f,
        -0.5f, -0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
    };

    const char * vertexshadersource = "#version 330 core\n"
    "layout(location = 0) in vec3 ePos;\n"
    "void main() {\n"
    "    gl_Position = vec4(ePos.x, ePos.y, ePos.z, 1.0);\n"
    "}";

    const char *fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main(){\n"
    "FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
    "}";


    while(!glfwWindowShouldClose(window)){
            glClearColor(0.0,0.3,1.0,1.0);
            glClear(GL_COLOR_BUFFER_BIT);

            glGenBuffers(1, &VBO);
            glBindBuffer(GL_ARRAY_BUFFER, VBO);
            glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);

            vertexShader = glCreateShader(GL_VERTEX_SHADER);
            glShaderSource(vertexShader, 1, &vertexshadersource,NULL);
            glCompileShader(vertexShader);

            glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &sucess);
            if (!sucess) {
                glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
                std::cout << "Error ao compilar shader" << infoLog << std::endl;
            }

            fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
            glShaderSource(fragmentShader,1, &fragmentShaderSource,NULL);
            glCompileShader(fragmentShader);

            shaderProgram = glCreateProgram();
            glAttachShader(shaderProgram, vertexShader);
            glAttachShader(shaderProgram, fragmentShader);
            glLinkProgram(shaderProgram);
            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);

            glGetProgramiv(shaderProgram,GL_LINK_STATUS, &sucess);
            if(!sucess){
                glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
            }

            glUseProgram(shaderProgram);

            glGenVertexArrays(1, &VAO);
            glBindVertexArray(VAO);
            glVertexAttribPointer(0, 3, GL_FLOAT,GL_FALSE, 3*sizeof(float),(void*)0);
            glEnableVertexAttribArray(0);

            glDrawArrays(GL_TRIANGLES,0,3);

            UpdateContext();
            ImGuiIO& io = ImGui::GetIO();
            ImGui::StyleColorsDark();
            ImGui::NewFrame();
            ImGui::Begin("status");
            //string fps = "FPS: " + std::to_string(io.Framerate);
            float num = 0.0f;
            float num2[] = {0.0f,0.0f};
            char fps[32];
            float ivc2[2]  = {io.DisplaySize.x, io.DisplaySize.y};
            snprintf(fps,sizeof(fps),"FPS: %.2f", io.Framerate);
            ImGui::Text(&fps[0]);
            snprintf(fps, sizeof(fps), "size.xy %.0f,%.0f", ivc2[0], ivc2[1]);
            ImGui::Text(&fps[0]);
            ImGui::End();

            ImGui::Begin("teste");
            ImGui::Button("Btn");
            ImGui::SliderFloat("Teste",&num,0.1,2.0,NULL);
            ImGui::End();
            ImGui::Render();

            ImGuiRender(ImGui::GetDrawData());

            processInput(window);
            glfwPollEvents();
            glfwSwapBuffers(window);
        }

    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow * window, int width,int height){
    glViewport(0,0,width,height);
}

void processInput(GLFWwindow *window){
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
       glfwSetWindowShouldClose(window,GL_TRUE);
    }
}

void InitImGUI(GLFWwindow * window){
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
}

void UpdateContext(){
    ImGui_ImplGlfw_NewFrame();
    ImGui_ImplOpenGL3_NewFrame();
}

void ImGuiRender(ImDrawData *data){
    ImGui_ImplOpenGL3_RenderDrawData(data);
}
