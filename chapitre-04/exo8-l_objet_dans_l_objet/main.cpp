#include <iostream>
#include <string>
#include <unordered_map>
#include <algorithm>
using namespace std;
struct Pose{long long x,y,scale;int angle,depth;};
int main(){
    int n;if(!(cin>>n))return 0;unordered_map<string,Pose> poses;int depth=0;
    while(n--){string name,parent;long long x,y,scale,angle;cin>>name>>parent>>x>>y>>angle>>scale;
        Pose p{x,y,scale,int((angle%360+360)%360),1};
        if(parent!="-"){auto q=poses[parent];long long a=x*q.scale,b=y*q.scale;int cs[]={1,0,-1,0},sn[]={0,1,0,-1};int t=q.angle/90;
            p.x=q.x+a*cs[t]-b*sn[t];p.y=q.y+a*sn[t]+b*cs[t];p.angle=(q.angle+p.angle)%360;p.scale=q.scale*scale;p.depth=q.depth+1;}
        poses[name]=p;depth=max(depth,p.depth);cout<<name<<" "<<p.x<<" "<<p.y<<" "<<p.angle<<" "<<p.scale<<"\n";
    }
    cout<<"PROFONDEUR "<<depth<<"\n";
}
