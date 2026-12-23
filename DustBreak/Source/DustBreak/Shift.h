#pragma once
#include <cmath>
namespace Dust {
struct Spot {float x,y;int tool;bool done=false;};
struct Zone {float x,y,w,h;};
constexpr Zone Blocks[]={{190,455,8,145},{190,-260,8,340},{610,0,190,9},{-360,425,150,84},{-360,190,84,42},{-755,65,32,135},{500,541,300,52},{500,265,150,52},{570,-192,130,170},{-700,500,38,38},{85,500,38,38},{720,-500,38,38},{-700,-400,38,38},{-640,377,19,19},{745,-100,19,19}};
inline bool clear(float x,float y,float margin=25){
 if(std::abs(x)>793-margin||std::abs(y)>593-margin)return false;
 for(auto b:Blocks)if(std::abs(x-b.x)<b.w+margin&&std::abs(y-b.y)<b.h+margin)return false;
 return true;
}
struct Round {
 Spot jobs[18]={{-200,-155,0},{-40,180,1},{-640,100,2},{-500,-300,1},{60,-440,0},{290,390,2},{600,410,1},{735,200,0},{400,125,2},{330,-100,1},{340,-440,0},{600,-475,2}};
 float x=-200,y=-280,elapsed=0;
 int count=12,score=0,energy=4,tool=0,active=-1,breaks=0;
 bool won()const{return score==count;}
 int nearby()const{
  int id=-1;float limit=169;
  for(int i=0;i<count;++i){
   auto j=jobs[i];if(j.done)continue;
   float dx=j.x-x,dy=j.y-y,d=std::hypot(dx,dy);
   if(d>=limit)continue;
   bool ok=true;
   for(int a=1;a<16;++a)if(!clear(x+dx*a/16,y+dy*a/16,3))ok=false;
   if(ok){limit=d;id=i;}
  }
  return id;
 }
 void walk(float dx,float dy){
  if(won()||active!=-1)return;
  if(clear(x+dx,y))x+=dx;
  if(clear(x,y+dy))y+=dy;
 }
 void use(){
  if(active!=-1||won())return;
  elapsed=0;
  if(!energy){active=-2;return;}
  int n=nearby();if(n<0)return;
  if(tool!=jobs[n].tool){tool=jobs[n].tool;return;}
  active=n;
 }
 void tick(float dt){
  if(active==-1)return;
  elapsed+=dt;
  if(active==-2){if(elapsed<3.65f)return;energy=4;++breaks;}
  else {if(elapsed<1.15f)return;jobs[active].done=true;++score;--energy;}
  active=-1;elapsed=0;
 }
};
}
