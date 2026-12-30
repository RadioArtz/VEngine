#include <Tests/LifecycleTestComponent.h>
#include <iostream>
#include <imgui.h>
#include <string.h>

void VEngine::LifecycleTestComponent::OnAwake()
{
	//std::cout << "OnAwake" << std::endl;
}

void VEngine::LifecycleTestComponent::OnBeginPlay() 
{
	//std::cout << "OnBeginPlay" << std::endl;
}

void VEngine::LifecycleTestComponent::OnUpdate(double deltaTime) 
{
	//std::cout << "OnUpdate" << std::endl;
	_deltaTime = deltaTime;
	_age += deltaTime;
}

void VEngine::LifecycleTestComponent::DrawInspectorGUI()
{
	ImGui::Text("Delta Time: %6.1f ms", _deltaTime * 1000.0);
	ImGui::Text("Age: %6.2f s", _age);
}