#include "GameService.h"
#include "../Engine/Engine.h"
#include "spdlog/spdlog.h"
#include "../Util/FileUtil.h"

GameService::GameService()
{
	SW_EVENT_SUBSCRIBE(UpdateEvent, OnUpdate);

	Engine::Input().RegisterListener<KeyPressEvent>((InputListener*) this);
	Engine::Input().RegisterListener<MousePressEvent>((InputListener*) this);

	testMesh = FileUtil::LoadMesh("assets/meshes/MetalRoughSpheres.glb");
	testMesh.SetPosition(testMesh.GetPosition() + glm::vec3(0.0f, 0.0f, -5.0f));
}

GameService::~GameService()
{
	Engine::Input().DeregisterListener<KeyPressEvent>((InputListener*) this);
	Engine::Input().DeregisterListener<MousePressEvent>((InputListener*) this);
}

void GameService::OnUpdate(const UpdateEvent& e)
{
	if (Engine::Input().GetKey(SW_KEY_A))
	{
		double xpos = Engine::Input().GetMouseX();
		double ypos = Engine::Input().GetMouseY();
		spdlog::trace("Mouse Position: X = {0}, Y = {1}", xpos, ypos);
	}
	if (Engine::Input().GetKey(SW_KEY_M))
	{
		spdlog::trace(testMesh.GetSubmeshCount());
	}
}

void GameService::OnKeyPress(int key, int scancode, int mods)
{
	if (key == SW_KEY_SPACE)
	{
		spdlog::info("Jump");
	}
}

void GameService::OnMousePress(int button, int mods)
{
}

