#include "Launcher.h"
#include <raymath.h>

Launcher::Launcher(Vector3 origin_) : origin(origin_)
{
}

void Launcher::aim(const InputController::InputLauncher& input)
{
    azimuth = Clamp(azimuth + input.yawAxis * input.speedAxis, MIN_YAW, MAX_YAW);
    elevation = Clamp(elevation + input.pitchAxis * input.speedAxis, MIN_PITCH, MAX_PITCH);
    speed = Clamp(speed + input.speedAxis * input.speedAxis, MIN_SPEED, MAX_SPEED);

    if (input.selectTypeStandard) {
        projectileKind = ProjectileKind::TypeStandard;
    }
    else if (input.selectTypeHeavy) {
        projectileKind = ProjectileKind::TypeHeavy;
    }
}

ShotSettings Launcher::shotSettings(float azimuth_, float elevation_) const
{
    Vector3 direction{ 1.0f, 0.0f, 0.0f };
    direction = Vector3Transform(direction, MatrixRotateZ(elevation_ * DEG2RAD));
    direction = Vector3Transform(direction, MatrixRotateY(-azimuth_ * DEG2RAD));

    ShotSettings settings
    {
        .origin = origin,
        .direction = Vector3Normalize(direction),
        .speed = speed,
        .projectileKind = projectileKind,
    };

    return settings;
}

void Launcher::setAimParameters(float azimuth_, float elevation_, float speed_)
{
    azimuth = Clamp(azimuth_, MIN_YAW, MAX_YAW);
    elevation = Clamp(elevation_, MIN_PITCH, MAX_PITCH);
    speed = Clamp(speed_, MIN_SPEED, MAX_SPEED);
}

float Launcher::getAzimuth() const
{
    return azimuth;
}

float Launcher::getElevation() const
{
    return elevation;
}

float Launcher::getSpeed() const
{
    return speed;
}
