#include "wave.h"
#include <cassert>
#include <cmath>
#include <cstdio>
using esphome::wave_light::Wave;

int main() {
  constexpr int n = 141;
  for (int duration : {500, 2500, 10000}) {
    for (int width : {1, 20, 141}) {
      for (bool reverse : {true,false}) {
        for (int gap : {10, 50, 400, 800}) {
          Wave wave;
          uint32_t start = UINT32_MAX-230;
          for (int t=0;t<=duration+gap+10;t+=10) {
            uint32_t now = start+t;
            if (t==0) wave.command(now,true,duration,width,n,reverse);
            if (t==gap) wave.command(now,false,duration,width,n,reverse);
            wave.advance(now);
            for (int i=0;i<n;++i) {
              float x=wave.level(now,i);
              assert(std::isfinite(x) && x>=0 && x<=1);
              if(t>=duration+gap) assert(x==0);
            }
          }
          assert(!wave.active() && !wave.requested());
        }
      }
    }
  }
  Wave w;
  w.command(0,true,2500,20,n,false);
  float old=w.level(800,43);
  w.command(800,false,500,10,n,true);
  assert(w.level(800,43)==old);
  assert(w.level(1400,0)==0 && w.level(1400,60)>.99 && w.level(1400,120)==0);
  assert(w.level(1400,60)>w.level(800,60));
  w.command(1500,true,2500,20,n,false);
  w.command(1600,true,2500,20,n,false);
  assert(w.level(2100,0)==1 && w.level(2100,60)==0 && w.level(2100,110)>.99);
  w.advance(4000);
  assert(!w.active() && w.level(4000,140)==1);
  Wave stress;
  for(unsigned i=0;i<5001;++i) stress.command(i,i%2==0,10000,20,n,false);
  stress.advance(15001);
  assert(!stress.active() && stress.level(15001,140)==1);
  for(int mode=0;mode<3;++mode) {
    Wave a;
    for(int t=0;t<=4500;t+=10) {
      if(t==0 || (mode==1 && t==1500)) a.command(t,true,2500,20,n,false);
      if(t==(mode==2?100:800)) a.command(t,false,2500,20,n,false);
      a.advance(t);
      for(int i=0;i<n;++i) printf("%02x",unsigned(a.level(t,i)*255+.5f));
      puts("");
    }
  }
}
