#include <Rendering/ModelLoader.hpp>
#include <GameObject.h>
#include <Rendering/StaticMeshComponent.h>


void VEngine::ModelLoader::processNodeAsGameObjects(aiNode* node, const aiScene* scene, GameObject* parent)
{
    GameObject* containerGO = new GameObject(node->mName.C_Str());

    if (parent)
        containerGO->SetParent(parent);

    for (unsigned int i = 0; i < node->mNumMeshes; i++)
    {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        meshes.push_back(processMesh(mesh, scene));
        GameObject* meshGO = new GameObject(mesh->mName.C_Str());
        meshGO->SetParent(containerGO);
        meshGO->AddComponent<StaticMeshComponent>(meshes.back(), defaultMaterial);
    }

    for (unsigned int i = 0; i < node->mNumChildren; i++)
    {
        processNodeAsGameObjects(node->mChildren[i], scene, containerGO);
    }
}

void VEngine::ModelLoader::ImportModelAsHierarchy(std::string path)
{
    if (!defaultMaterial)
        defaultMaterial = std::make_shared<Material>(DefaultUntextured, true);

	Assimp::Importer import;
	const aiScene* scene = import.ReadFile(path, aiProcess_Triangulate | aiProcessPreset_TargetRealtime_Fast | aiProcess_OptimizeMeshes);

    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
    {
        std::cout << "ERROR::ASSIMP::" << import.GetErrorString() << std::endl;
        return;
    }
    directory = path.substr(0, path.find_last_of('/'));
    GameObject* objRoot = new GameObject(scene->mName.C_Str());
    processNodeAsGameObjects(scene->mRootNode, scene, objRoot);
}