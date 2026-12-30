#pragma once
#include <Component.hpp>
namespace VEngine 
{
	class LifecycleTestComponent : public Component
	{
		float _deltaTime;
		float _age;

	public:
		void OnAwake() override;
		void OnBeginPlay() override;
		void OnUpdate(double deltaTime) override;
		void DrawInspectorGUI() override;
	};
}