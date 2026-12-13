#include "PhysicsManager.hpp"
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>

class PhysicsManager::BPLayerInterfaceImpl final : public JPH::BroadPhaseLayerInterface {
public:
	BPLayerInterfaceImpl() {
		mObjectToBroadPhase[0] = JPH::BroadPhaseLayer(0);
		mObjectToBroadPhase[1] = JPH::BroadPhaseLayer(1);
	}
	virtual JPH::uint GetNumBroadPhaseLayers() const override { return 2; }
	virtual JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer inLayer) const override {
		return mObjectToBroadPhase[inLayer];
	}
#if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
	virtual const char* GetBroadPhaseLayerName(JPH::BroadPhaseLayer inLayer) const override {
		return inLayer == JPH::BroadPhaseLayer(0) ? "STATIC" : "MOVING";
	}
#endif
private:
	JPH::BroadPhaseLayer mObjectToBroadPhase[2];
};

class PhysicsManager::ObjectLayerPairFilterImpl final : public JPH::ObjectLayerPairFilter {
public:
	virtual bool ShouldCollide(JPH::ObjectLayer inObject1, JPH::ObjectLayer inObject2) const override {
		if (inObject1 == JPH::ObjectLayer(0) && inObject2 == JPH::ObjectLayer(0)) return false;
		return true;
	}
};

class PhysicsManager::ObjectVsBroadPhaseLayerFilterImpl final : public JPH::ObjectVsBroadPhaseLayerFilter {
public:
	virtual bool ShouldCollide(JPH::ObjectLayer inLayer1, JPH::BroadPhaseLayer inLayer2) const override {
		if (inLayer1 == JPH::ObjectLayer(0)) return inLayer2 == JPH::BroadPhaseLayer(1);
		return true;
	}
};

PhysicsManager::PhysicsManager() {
	m_BPLayerInterface = nullptr;
	m_ObjectLayerPairFilter = nullptr;
	m_ObjectVsBroadPhaseLayerFilter = nullptr;
	m_TempAllocator = nullptr;
	m_JobSystem = nullptr;
	m_PhysicsSystem = nullptr;
}

PhysicsManager::~PhysicsManager() {
	delete m_PhysicsSystem;
	delete m_JobSystem;
	delete m_TempAllocator;
	delete m_ObjectVsBroadPhaseLayerFilter;
	delete m_ObjectLayerPairFilter;
	delete m_BPLayerInterface;
}

void PhysicsManager::Initialize() {
	JPH::RegisterDefaultAllocator();
	if (!JPH::Factory::sInstance) {
		JPH::Factory::sInstance = new JPH::Factory();
	}
	JPH::RegisterTypes();

	m_BPLayerInterface = new BPLayerInterfaceImpl();
	m_ObjectLayerPairFilter = new ObjectLayerPairFilterImpl();
	m_ObjectVsBroadPhaseLayerFilter = new ObjectVsBroadPhaseLayerFilterImpl();

	m_TempAllocator = new JPH::TempAllocatorImpl(10 * 1024 * 1024);
	m_JobSystem = new JPH::JobSystemThreadPool(JPH::cMaxPhysicsJobs, JPH::cMaxPhysicsBarriers, std::thread::hardware_concurrency() - 1);

	m_PhysicsSystem = new JPH::PhysicsSystem();
	m_PhysicsSystem->Init(1024, 0, 1024, 1024,
		*m_BPLayerInterface,
		*m_ObjectVsBroadPhaseLayerFilter,
		*m_ObjectLayerPairFilter);
}

void PhysicsManager::Update(float deltaTime) {
	if (m_PhysicsSystem) {
		m_PhysicsSystem->Update(deltaTime, 1, m_TempAllocator, m_JobSystem);
	}
}

JPH::BodyID PhysicsManager::CreateBox(const JPH::RVec3& position, const JPH::Vec3& halfExtents) {
	JPH::BodyInterface& bodyInterface = m_PhysicsSystem->GetBodyInterface();
	JPH::BoxShapeSettings boxShape(halfExtents);
	JPH::ShapeSettings::ShapeResult shapeResult = boxShape.Create();

	JPH::BodyCreationSettings bodySettings(shapeResult.Get(), position, JPH::Quat::sIdentity(), JPH::EMotionType::Dynamic, 1);
	return bodyInterface.CreateAndAddBody(bodySettings, JPH::EActivation::Activate);
}

JPH::RVec3 PhysicsManager::GetPosition(JPH::BodyID bodyID) const {
	return m_PhysicsSystem->GetBodyInterface().GetCenterOfMassPosition(bodyID);
}

JPH::BodyInterface& PhysicsManager::GetBodyInterface() {
	return m_PhysicsSystem->GetBodyInterface();
}