#include "Game.hpp"
#include "TestScene.hpp"
#include <Transform.hpp>
#include <GameObject.h>
#include <Rendering/Material.h>

void RenderSceneHierarchy();
void RenderImportDialog();
void RenderEngineUI();
void DrawHierarchyElement(VEngine::GameObject* go);




int VEngine::Game::EngineInit()
{
    std::string exeLocation = FilesystemExtensions::GetExeLocation();
    std::filesystem::path programRoot = std::filesystem::path(exeLocation).parent_path();
    std::filesystem::current_path(programRoot);

    glfwInit();
    Game::Get().EngineWindow = new VgineWindow();
    Game::Get().GLWindow = Game::Get().EngineWindow->GetInternalGLFWwindow();

    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_IsSRGB;

    ImGui_ImplGlfw_InitForOpenGL(Game::Get().GLWindow, true);
    ImGui_ImplOpenGL3_Init();
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_FRAMEBUFFER_SRGB);
    Awesomescene = new TestScene{ "Test Scene" };
    Awesomescene->EngineWindow = Game::Get().EngineWindow;
    Awesomescene->OnBeginPlay();

    while (!glfwWindowShouldClose(Game::Get().GLWindow))
    {
        deltaTime = glfwGetTime() - lastTime;
        lastTime = glfwGetTime();
        glfwPollEvents();
        glClearColor(bgColor.x, bgColor.y, bgColor.z, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        RenderEngineUI();

        Awesomescene->OnUpdate(deltaTime);
        Awesomescene->OnRender(deltaTime);

        glfwSwapBuffers(Game::Get().GLWindow);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwTerminate();
    std::cout << "Closed Engine Window!" << std::endl;
    shouldExit = true;
    return 0;
}

bool ImportDialogOpen = false;

void VEngine::Game::RenderEngineUI() 
{
    RenderEngineMenuBar();
    RenderSceneHierarchy();
    
    if (ImportDialogOpen)
        RenderImportDialog();
}

void VEngine::Game::RenderEngineMenuBar()
{
    if (ImGui::BeginMainMenuBar()) 
    {
        if (ImGui::BeginMenu("File")) 
        {
            if (ImGui::MenuItem("Import Asset")) { ImportDialogOpen =! ImportDialogOpen; }
            if (ImGui::MenuItem("Exit Engine")) { glfwSetWindowShouldClose(Game::Get().GLWindow, true); }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Create")) 
        {
            if (ImGui::BeginMenu("3D")) 
            {
                if (ImGui::MenuItem("GameObject")) 
                {
                    VEngine::GameObject * newObj = new VEngine::GameObject("GameObject");
                }
                ImGui::EndMenu();
            }
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }
}


void RenderSceneHierarchy()
{
    ImGui::Begin("Scene Hierarchy");
    ImGui::SetWindowSize(ImVec2(300, 500));
    for (VEngine::Scene* scn : VEngine::Scene::activeScenes)
    {
        if (ImGui::CollapsingHeader(scn->sceneName.c_str()))
        {
            for (VEngine::GameObject* go : scn->gameObjects)
            {
                if (!go->transform.GetParent()->owningGameObject) 
                {
                    DrawHierarchyElement(go);
                }
            }
        }
    }
    ImGui::End();
}

float loc[3]{ 0,0,0 };
float rot[3]{ 0,0,0 };

void DrawHierarchyElement(VEngine::GameObject* go)
{
    if (!go)
    {
        __debugbreak();
        return;
    }

    ImGui::PushID(go);
    if (ImGui::TreeNode(go->objectName.c_str()))
    {
        VEngine::Transform* trans = &go->transform;

        float loc[3] = {
            trans->GetLocation().x,
            trans->GetLocation().y,
            trans->GetLocation().z
        };
        if (ImGui::DragFloat3("Location", loc))
        {
            trans->SetRelativeLocation(loc[0], loc[1], loc[2]);
        }

        float rot[3] = {
            trans->GetRotation().x,
            trans->GetRotation().y,
            trans->GetRotation().z
        };
        if (ImGui::DragFloat3("Rotation", rot))
        {
            trans->SetRelativeRotation(rot[0], rot[1], rot[2]);
        }

        for (VEngine::Component* comp : go->components)
        {
            if (!comp) continue;

            ImGui::PushID(comp);
            if (ImGui::TreeNode(typeid(*comp).name()))
            {
                if (typeid(*comp) == typeid(VEngine::Component))
                {
                    // render stuff depending on component type
                    ImGui::TreePop();
                }
                ImGui::TreePop();
            }
            ImGui::PopID();
        }

        for (VEngine::Transform* childTrans : go->transform.children)
        {
            if (childTrans && childTrans->owningGameObject)
            {
                DrawHierarchyElement(childTrans->owningGameObject);
            }
        }

        ImGui::TreePop();
    }
    ImGui::PopID();
}

std::string input = "C:/Users/mathi/Downloads/viking_room.obj";
void RenderImportDialog()
{
    bool pressed = false;
    ImGui::Begin("Import Model");
    ImGui::SetWindowSize(ImVec2(250, 400));
    if (ImGui::Button("Import"))
    {
        pressed = true;
    }
    ImGui::SameLine();
    ImGui::InputText("Model Path", &input);
    if (pressed)
        //VEngine::Game::Get().loader.loadModel(input);
        VEngine::Game::Get().loader.ImportModelAsHierarchy(input);

    ImGui::End();
};

void VEngine::Game::RenderMaterialEditor(Material* inMaterial)
{
    ImGui::Begin("Adjust Material");
    ImGui::SetWindowSize(ImVec2(400, 250));

}