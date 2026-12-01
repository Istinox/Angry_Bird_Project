#pragma once
#include "Projectile.h"
class HeavyProjectile : public Projectile
{
private:
    cyclone::real mass = 2;
    float radius = 0.36f;
public:
    void configurePhysics();
};

