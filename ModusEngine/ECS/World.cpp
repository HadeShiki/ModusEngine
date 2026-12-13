#include "World.hpp"

World::World() {}

World::~World() {}

flecs::world& World::GetECS() {
	return m_ECS;
}

void World::Update() {
	m_ECS.progress();
}