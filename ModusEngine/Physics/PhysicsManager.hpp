#pragma once
#include <Jolt/Jolt.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/Body/BodyInterface.h>
#include <Jolt/Physics/Body/BodyID.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Math/Vec3.h>
#include <Jolt/Math/DVec3.h>

class PhysicsManager {
public:
	PhysicsManager();
	~PhysicsManager();

	PhysicsManager(const PhysicsManager&) = delete;
	PhysicsManager& operator=(const PhysicsManager&) = delete;

	void Initialize();
	void Update(float deltaTime);

	JPH::BodyID CreateBox(const JPH::RVec3& position, const JPH::Vec3& halfExtents);
	JPH::RVec3 GetPosition(JPH::BodyID bodyID) const;
	JPH::BodyInterface& GetBodyInterface();

private:
	class BPLayerInterfaceImpl;
	class ObjectLayerPairFilterImpl;
	class ObjectVsBroadPhaseLayerFilterImpl;

	BPLayerInterfaceImpl* m_BPLayerInterface;
	ObjectLayerPairFilterImpl* m_ObjectLayerPairFilter;
	ObjectVsBroadPhaseLayerFilterImpl* m_ObjectVsBroadPhaseLayerFilter;

	JPH::TempAllocatorImpl* m_TempAllocator;
	JPH::JobSystemThreadPool* m_JobSystem;
	JPH::PhysicsSystem* m_PhysicsSystem;
};