#pragma once
#include <Rendering/Mesh.h>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <string>
#include <iostream>
#include <filesystem>
#include <vector>
#include <Rendering/Shader.h>
#include <Rendering/Material.h>

namespace VEngine
{
    class GameObject;

    class Model 
    {
    public:
        std::vector<Mesh> meshes;
        std::vector<Material*> materials;
    };

    class ModelLoader 
    {
    public:
        std::string directory;
        std::vector<std::shared_ptr<Mesh>> meshes;

        ShaderDef DefaultUntextured = ShaderDef(
            "BasicLitUntexturedMaterial",
            "game/content/shaders/unlitDefault.vert",
            "game/content/shaders/litTextureless.frag");

        std::shared_ptr<Material> defaultMaterial;


        void loadModel(std::string path)
        {


            Assimp::Importer import;
            const aiScene* scene = import.ReadFile(path, aiProcess_Triangulate | aiProcessPreset_TargetRealtime_Fast | aiProcess_OptimizeMeshes);

            if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
            {
                std::cout << "ERROR::ASSIMP::" << import.GetErrorString() << std::endl;
                return;
            }
            directory = path.substr(0, path.find_last_of('/'));

            processNode(scene->mRootNode, scene);
        }

        void processNode(aiNode* node, const aiScene* scene)
        {
            for (unsigned int i = 0; i < node->mNumMeshes; i++)
            {
                aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
                meshes.push_back(processMesh(mesh, scene));
            }

            for (unsigned int i = 0; i < node->mNumChildren; i++)
            {
                processNode(node->mChildren[i], scene);
            }
        }

        std::vector<std::shared_ptr<Mesh>> importingMeshes;

        void processNodeAsGameObjects(aiNode* node, const aiScene* scene, GameObject* parent);

        std::shared_ptr<Mesh> processMesh(aiMesh* mesh, const aiScene* scene)
        {
            std::vector<Vertex> vertices;
            std::vector<unsigned int> indices;
            //vector<Texture> textures;

            for (unsigned int i = 0; i < mesh->mNumVertices; i++)
            {
                Vertex vertex;
            
                glm::vec3 vector;
                vector.x = mesh->mVertices[i].x;
                vector.y = mesh->mVertices[i].y;
                vector.z = mesh->mVertices[i].z;
                vertex.Position = vector;

                vector.x = mesh->mNormals[i].x;
                vector.y = mesh->mNormals[i].y;
                vector.z = mesh->mNormals[i].z;
                vertex.Normal = vector;

                //support more texcoords later!
                if (mesh->mTextureCoords[0])
                {
                    glm::vec2 vec;
                    vec.x = mesh->mTextureCoords[0][i].x;
                    vec.y = mesh->mTextureCoords[0][i].y;
                    vertex.TexCoords = vec;
                }
                else
                    vertex.TexCoords = glm::vec2(0.0f, 0.0f);

                vertices.push_back(vertex);
            }

            for (unsigned int i = 0; i < mesh->mNumFaces; i++)
            {
                aiFace face = mesh->mFaces[i];
                for (unsigned int j = 0; j < face.mNumIndices; j++)
                    indices.push_back(face.mIndices[j]);
            }

            //materials
            if (mesh->mMaterialIndex >= 0)
            {
                std::cout << (scene->mMaterials[mesh->mMaterialIndex]->GetName()).C_Str() << std::endl;
            }

            return std::make_shared<Mesh>(vertices, indices);
        }

        void ImportModelAsHierarchy(std::string path);
    };
}