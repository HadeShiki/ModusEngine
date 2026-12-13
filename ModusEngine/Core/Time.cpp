#include "Time.h"

Time::Time(float fixedDeltaTime)
	: m_FixedDeltaTime(fixedDeltaTime),
	m_LastTime(std::chrono::high_resolution_clock::now()),
	m_Accumulator(0.0f) {
}

void Time::Update() {
	auto currentTime = std::chrono::high_resolution_clock::now();
	std::chrono::duration<float> elapsed = currentTime - m_LastTime;
	m_LastTime = currentTime;

	float frameTime = elapsed.count();
	if (frameTime > 0.25f) {
		frameTime = 0.25f;
	}

	m_Accumulator += frameTime;
}

bool Time::ShouldUpdatePhysics() const {
	return m_Accumulator >= m_FixedDeltaTime;
}

void Time::ConsumePhysicsTime() {
	m_Accumulator -= m_FixedDeltaTime;
}