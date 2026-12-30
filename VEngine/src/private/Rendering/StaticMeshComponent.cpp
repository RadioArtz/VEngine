#include "Rendering/StaticMeshComponent.h"
#include <GameObject.h>
#include <imgui.h>

void VEngine::StaticMeshComponent::OnRender(double deltaTime)
{
	if (!mesh || !material)
		return;

	material->SetMaterialParam("_model", GetOwner()->transform.GetTransformMatrix());
	material->RenderMaterial();
	mesh->Draw();
}

void VEngine::StaticMeshComponent::DrawInspectorGUI()
{
	if (ImGui::BeginChild("Mesh", ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY))
	{
		ImGui::Text("Mesh:");
	}
	ImGui::EndChild();

    if (ImGui::BeginChild("Materials", ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY))
    {
		ImGui::Text("Materials:");
    }
    ImGui::EndChild();
}