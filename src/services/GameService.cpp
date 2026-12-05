#include "GameService.h"
#include "../Engine/Engine.h"
#include "spdlog/spdlog.h"
#include "../Util/FileUtil.h"

GameService::GameService()
	: camera(Engine::Renderer().GetCamera())
{
	SW_EVENT_SUBSCRIBE(UpdateEvent, OnUpdate);

	Engine::Input().RegisterListener<KeyPressEvent>((InputListener*) this);
	Engine::Input().RegisterListener<MousePressEvent>((InputListener*) this);

	FileUtil::LoadSkybox("assets/textures/cubemaps/twilight_skybox");

	testMesh = FileUtil::LoadMesh("assets/meshes/DamagedHelmet.glb");
	testMesh.SetPosition(testMesh.GetPosition() + glm::vec3(0.0f, 0.0f, -25.0f));
	testMesh.SetScale(glm::vec3(5.0f));
}

GameService::~GameService()
{
	Engine::Input().DeregisterListener<KeyPressEvent>((InputListener*) this);
	Engine::Input().DeregisterListener<MousePressEvent>((InputListener*) this);
}

void GameService::OnUpdate(const UpdateEvent& e)
{
	camera.Rotate(Engine::Input().GetMouseX() * Engine::Input().GetMouseSensitivity() * Engine::Time().GetDeltaTime(), 
		Engine::Input().GetMouseY() * Engine::Input().GetMouseSensitivity() * Engine::Time().GetDeltaTime());

	if (Engine::Input().GetKey(SW_KEY_W)) {
		camera.Translate(camera.GetForward() * glm::vec3(Engine::Input().GetMoveSpeed() * Engine::Time().GetDeltaTime()));
	}
	if (Engine::Input().GetKey(SW_KEY_S)) {
		camera.Translate(camera.GetForward() * glm::vec3(-Engine::Input().GetMoveSpeed() * Engine::Time().GetDeltaTime()));
	}
	if (Engine::Input().GetKey(SW_KEY_A)) {
		camera.Translate(camera.GetRight() * glm::vec3(-Engine::Input().GetMoveSpeed() * Engine::Time().GetDeltaTime()));
	}
	if (Engine::Input().GetKey(SW_KEY_D)) {
		camera.Translate(camera.GetRight() * glm::vec3(Engine::Input().GetMoveSpeed() * Engine::Time().GetDeltaTime()));
	}
	if (Engine::Input().GetKey(SW_KEY_SPACE)) {
		camera.Translate(camera.GetUp() * glm::vec3(Engine::Input().GetMoveSpeed() * Engine::Time().GetDeltaTime()));
	}
	if (Engine::Input().GetKey(SW_KEY_LEFT_SHIFT)) {
		camera.Translate(camera.GetUp() * glm::vec3(-Engine::Input().GetMoveSpeed() * Engine::Time().GetDeltaTime()));
	}
	
	Engine::Renderer().SubmitMesh(&testMesh);
}

void GameService::OnMouseMove(double xpos, double ypos)
{
}

void GameService::OnKeyPress(int key, int scancode, int mods)
{
}

void GameService::OnMousePress(int button, int mods)
{
}

