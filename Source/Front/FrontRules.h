#pragma once

namespace FrontRules
{
    constexpr int Team(int a, int b) { return a <= b ? 1 : 2; }
    constexpr int Hit(int hp, int shooter, int victim)
    {
        return shooter == victim ? hp : (hp > 25 ? hp - 25 : 0);
    }
    constexpr double WaveDelay(double seconds)
    {
        return (static_cast<long long>(seconds / 8) + 1) * 8.0 - seconds;
    }
    constexpr double ShotInterval = 0.2;
}
