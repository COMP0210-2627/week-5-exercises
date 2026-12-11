#pragma once 

#include <array>
#include <type_traits>
#include "VecUtils.hpp"

namespace Integration
{

using namespace VecUtils;

template <typename T> 
using vec2 = std::array<T, 2>;


template<typename T>
class StandardEuler
{
public:
    virtual void take_step(vec2<T> &x, vec2<T> &v, const vec2<T> &a, T dt)
    {
        v = forward_integrate(v, a, dt);
        x = forward_integrate(x, v, dt);
    }

private:
    vec2<T> forward_integrate(vec2<T> x, vec2<T> dxdt, T dt)
    {
        return x + dxdt * dt;
    }
};

template<typename T>
class CompensatedEuler
{
public:
    virtual void take_step(vec2<T> &x, vec2<T> &v, const vec2<T> &a, T dt)
    {
        v = forward_integrate_compensated(v, a, dt, carry_v);
        x = forward_integrate_compensated(x, v, dt, carry_x);
    }

private:
    vec2<T> forward_integrate_compensated(vec2<T> x, vec2<T> dxdt, T dt, vec2<T> &c)
    {
        vec2<T> delta = dxdt*dt - c;
        vec2<T> x_prime = x + delta;
        c = x_prime - x - delta;
        return x_prime;
    }

    vec2<T> carry_x{0,0};
    vec2<T> carry_v{0,0};
};

}