#pragma once
#include <chrono>

class Time {
public:
	Time(float fixedDeltaTime = 1.0f / 60.0f);

	void Update();
	bool ShouldUpdatePhysics() const;
	void ConsumePhysicsTime();

	float GetFixedDeltaTime() const { return m_FixedDeltaTime; }
	float GetAccumulator() const { return m_Accumulator; }

private:
	float m_FixedDeltaTime;
	std::chrono::high_resolution_clock::time_point m_LastTime;
	float m_Accumulator;
};