#pragma once
#include <array>
#include <memory>
#include "VecUtils.hpp"
#include "Integrators.h"

using namespace Integration;
using namespace VecUtils;

template<typename T>
vec2<T> gravity_acceleration(vec2<T> pos1, vec2<T> pos2, float M)
{
    vec2<T> r = pos2 - pos1;
    float r2 = sqrmag(r);
    float r_mag = std::sqrt(r2);
    float A = M / r2;
    return A * r / r_mag; 
}

template<typename T>
class Planet
{
public:
    Planet(vec2<T> position, vec2<T> velocity) : pos(position), vel(velocity)
    {
        integrator = std::make_unique<StandardEuler<T>>();
    }
    inline vec2<T> get_pos(){return pos;}
    inline vec2<T> get_vel(){return vel;}

    void update(vec2<T> star_pos, float star_mass, float dt)
    {
        acc = gravity_acceleration(pos, star_pos, star_mass);
        integrator->take_step(pos, vel, acc, dt);
    }

private:
    vec2<T> pos;
    vec2<T> vel;
    vec2<T> acc{0,0};

    std::unique_ptr<StandardEuler<T>> integrator;
};