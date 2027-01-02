#include "weather.h"

#include <engine/graphics.h>
#include <engine/shared/config.h>

#include <game/client/components/particles.h>
#include <game/client/gameclient.h>
#include <game/client/ui.h>

#include <base/math.h>
#include <cmath>

void CWeather::Initialize(float Width, float Height)
{
    for(SParticle &Particle : m_aParticles)
    {
        Particle.m_X = random_float(0.0f, Width);
        Particle.m_Y = random_float(0.0f, Height);
        Particle.m_Speed = random_float(35.0f, 90.0f);
        Particle.m_Drift = random_float(-12.0f, 12.0f);
        Particle.m_Size = random_float(2.0f, 3.0f);
    }
    m_Initialized = true;
}

void CWeather::OnRender()
{
    if(g_Config.m_NcWeather != 1 && g_Config.m_NcWeather != 2)
        return;

    Ui()->MapScreen();
    const CUIRect *pScreen = Ui()->Screen();
    const float Width = pScreen->w;
    const float Height = pScreen->h;
    if(!m_Initialized)
        Initialize(Width, Height);

    const bool Rain = g_Config.m_NcWeather == 2;
    const float FrameTime = Client()->RenderFrameTime();
    const float Time = Client()->LocalTime();

    Graphics()->TextureClear();
    Graphics()->QuadsBegin();
    if(Rain)
        Graphics()->SetColor(0.55f, 0.75f, 1.0f, 0.4f);
    else
        Graphics()->SetColor(1.0f, 1.0f, 1.0f, 0.6f);

    for(int i = 0; i < MAX_PARTICLES; i++)
    {
        SParticle &Particle = m_aParticles[i];

        if(Rain)
        {
            const float Fall = Particle.m_Speed * 7.0f * FrameTime;
            Particle.m_Y += Fall;
            Particle.m_X -= Fall * 0.25f; // наклон дождя
        }
        else
        {
            Particle.m_Y += Particle.m_Speed * FrameTime;
            // лёгкое покачивание, у каждой снежинки своё
            Particle.m_X += (Particle.m_Drift + std::sin(Time * 1.5f + i) * 15.0f) * FrameTime;
        }

        if(Particle.m_Y > Height)
        {
            Particle.m_Y = -20.0f;
            Particle.m_X = random_float(0.0f, Width);
        }
        if(Particle.m_X < -20.0f)
            Particle.m_X = Width + 20.0f;
        else if(Particle.m_X > Width + 20.0f)
            Particle.m_X = -20.0f;

        const float X = Particle.m_X;
        const float Y = Particle.m_Y;
        if(Rain)
        {
            IGraphics::CFreeformItem Drop(
                X, Y,
                X + 1.5f, Y,
                X - 4.0f, Y + 16.0f,
                X - 2.5f, Y + 16.0f);
            Graphics()->QuadsDrawFreeform(&Drop, 1);
        }
        else
        {
            Graphics()->DrawCircle(X, Y, Particle.m_Size / 2.0f, 12);
        }
    }

    Graphics()->QuadsEnd();
}