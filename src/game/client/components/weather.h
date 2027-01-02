#ifndef GAME_CLIENT_COMPONENTS_WEATHER_H
#define GAME_CLIENT_COMPONENTS_WEATHER_H

#include <game/client/component.h>

class CWeather : public CComponent
{
	struct SParticle
	{
		float m_X = 0.0f;
		float m_Y = 0.0f;
		float m_Speed = 0.0f;
		float m_Drift = 0.0f;
		float m_Size = 0.0f;
	};

	static constexpr int MAX_PARTICLES = 180;
	SParticle m_aParticles[MAX_PARTICLES];
	bool m_Initialized = false;

	void Initialize(float Width, float Height);

public:
	int Sizeof() const override { return sizeof(*this); }
	void OnRender() override;
};

#endif
