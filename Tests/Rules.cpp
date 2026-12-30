#include "../Source/Front/FrontRules.h"
#include <cassert>
#include <cstdlib>

int main()
{
    using namespace FrontRules;
    int a=0, b=0;
    for (int i=0; i<12; ++i)
    {
        ++(Team(a,b)==1 ? a : b);
        assert(std::abs(a-b)<=1);
    }
    assert(Team(6,5)==2 && Team(5,6)==1);
    assert(Hit(100,1,1)==100);
    int hp=100;
    for (int i=1;i<=4;++i)
    {
        hp=Hit(hp,1,2);
        assert(hp==100-25*i);
    }
    assert(Hit(10,2,1)==0);
    assert(WaveDelay(0)==8 && WaveDelay(7.75)==.25 && WaveDelay(8)==8);
    for (int i=0;i<6400;++i)
    {
        double t=i/8.0;
        assert(WaveDelay(t)>0 && WaveDelay(t)<=8);
        assert(t+WaveDelay(t)==8*(i/64+1));
    }
}
