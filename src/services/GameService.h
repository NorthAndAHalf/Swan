#pragma once

#include "Events/Event.h"
#include "../Events/EventListener.h"
#include "../Engine/InputManager.h"
#include <deque>
#include "../Rendering/OpenGL/Mesh/Mesh.h"
#include "../Rendering/OpenGL/Camera.h"

class GameService : public InputListener, public EventListener
{
public:
	GameService();
	~GameService();

private:
	void OnUpdate(const UpdateEvent& e);
	void OnKeyPress(int key, int scancode, int mods) override;
	void OnMousePress(int button, int mods) override;
	void OnMouseMove(double xpos, double ypos) override;

	Mesh testMesh;
	Camera& camera;
};
