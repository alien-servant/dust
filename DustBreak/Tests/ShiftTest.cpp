#include "../Source/DustBreak/Shift.h"
#include <cassert>
#include <queue>
#include <cstdio>
int main(){
 Dust::Round g;
 assert(g.nearby()==0);
 bool seen[161][121]={};
 std::queue<std::pair<int,int>> q;
 q.push({60,32});seen[60][32]=true;
 int found[18]={};
 while(!q.empty()){
  auto [a,b]=q.front();q.pop();g.x=a*10-800;g.y=b*10-600;
  int n=g.nearby();if(n!=-1)++found[n];
  for(auto off:{1,-1,1000,-1000}){
   int i=a+off%1000,j=b+off/1000;
   if(Dust::clear(i*10-800,j*10-600)&&!seen[i][j]){seen[i][j]=true;q.push({i,j});}
  }
 }
 for(int i=0;i<12;i++){printf("job %d: %d approaches\n",i,found[i]);assert(found[i]>0);}
 g=Dust::Round();
 for(int i=0;i<12;i++){
  if(!g.energy){g.use();assert(g.active==-2);g.tick(3.6f);assert(!g.energy);g.tick(.1f);assert(g.energy==4);}
  g.x=g.jobs[i].x;g.y=g.jobs[i].y;
  assert(g.nearby()==i);g.tool=(g.jobs[i].tool+1)%3;g.use();assert(g.active==-1);
  g.use();assert(g.active==i);g.walk(1,1);assert(g.x==g.jobs[i].x);
  g.tick(1);assert(g.score==i);g.tick(.2f);assert(g.score==i+1);
 }
 assert(g.won()&&g.breaks==2);puts("12 jobs, 2 breaks, shift complete");
}
