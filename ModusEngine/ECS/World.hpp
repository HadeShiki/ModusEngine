#pragma once
#include <flecs.h>

class World {
public:
	World();
	~World();

	World(const World&) = delete;
	World& operator=(const World&) = delete;
	flecs::world& GetECS();
	void Update();

private:
	flecs::world m_ECS;
};