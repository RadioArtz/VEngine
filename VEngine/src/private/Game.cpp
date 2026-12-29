#include "Game.hpp"
#include "TestScene.hpp"
#include <Transform.hpp>
#include <GameObject.h>
#include <Rendering/Material.h>

void RenderSceneHierarchy();
void RenderImportDialog();
void RenderEngineUI();

void DrawInspector();
void DrawHierarchyElement(VEngine::GameObject* go);
void DrawInspectorElement(VEngine::Component* comp);

VEngine::GameObject* selectedGO;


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
    DrawInspector();
    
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

    bool hasChildren = false;

    for (VEngine::Transform* childTrans : go->transform.children)
    {
        if (childTrans && childTrans->owningGameObject)
        {
            hasChildren = true;
            break;
        }
    }

    ImGuiTreeNodeFlags nodeFlags = ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick;

    if (selectedGO == go)
        nodeFlags |= ImGuiTreeNodeFlags_Selected;

    if (!hasChildren)
        nodeFlags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

    bool nodeIsOpen = ImGui::TreeNodeEx(go->objectName.c_str(), nodeFlags);

    if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
        selectedGO = go;

    if (nodeIsOpen && hasChildren)
    {
        for (VEngine::Transform* child : go->transform.children) 
        {
            if (child && child->owningGameObject) 
            {
                DrawHierarchyElement(child->owningGameObject);
            }
        }
        ImGui::TreePop();
    }
    ImGui::PopID();
}



void DrawInspector() 
{
    if (!selectedGO)
        return;

    float _inspLoc[3] = {
        selectedGO->transform.GetLocation().x,
        selectedGO->transform.GetLocation().y,
        selectedGO->transform.GetLocation().z
    };
    float _inspRot[3] = {
        selectedGO->transform.GetRotation().x,
        selectedGO->transform.GetRotation().y,
        selectedGO->transform.GetRotation().z
    };
    float _inspScale[3] = {
        selectedGO->transform.GetScale().x,
        selectedGO->transform.GetScale().y,
        selectedGO->transform.GetScale().z
    };

    ImGui::Begin("Inspector");
    ImGui::SetWindowSize(ImVec2(256, 512));

#pragma region transform drawing
    ImGui::PushID(selectedGO);
    if (ImGui::BeginChild("InspectorChild", ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY))
    {
        ImGui::SeparatorText("Transform");
        if (ImGui::DragFloat3("Location", _inspLoc)) 
        {
            selectedGO->transform.SetRelativeLocation(_inspLoc[0], _inspLoc[1], _inspLoc[2]);
        }
        if (ImGui::DragFloat3("Rotation", _inspRot))
        {
            selectedGO->transform.SetRelativeRotation(_inspRot[0], _inspRot[1], _inspRot[2]);
        }
        if (ImGui::DragFloat3("Scale", _inspScale))
        {
            selectedGO->transform.SetRelativeScale(_inspScale[0], _inspScale[1], _inspScale[2]);
        }
    }
    ImGui::EndChild();
    ImGui::PopID();
#pragma endregion


    if (selectedGO) 
    {
        for (VEngine::Component* comp : selectedGO->components) 
        {
            DrawInspectorElement(comp);
        }
    }

    ImGui::End();
    
}




void DrawInspectorElement(VEngine::Component* comp)
{
    ImGui::PushID(comp);
    if (ImGui::BeginChild("InspectorChild", ImVec2(0,0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY))
    {
        //if (ImGui::BeginMenu("CompInspector")) 
        //{
        //    ImGui::SeparatorText(typeid(*comp).name());
        //    ImGui::EndMenu();
        //}
        ImGui::SeparatorText(typeid(*comp).name());
        comp->DrawInspectorGUI();

    }
    ImGui::EndChild();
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