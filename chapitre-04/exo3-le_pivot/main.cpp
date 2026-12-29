#include <iostream>
#include <algorithm>
#include <string>
using namespace std;
int main(){
    int n;if(!(cin>>n))return 0;int refused=0;
    while(n--){string name;long long w,h,px,py,ox,oy,sx,sy,angle;cin>>name>>w>>h>>px>>py>>ox>>oy>>sx>>sy>>angle;
        if(angle%90){cout<<name<<" ANGLE REFUSE\n";refused++;continue;}
        int a=int((angle%360+360)%360/90);int cs[]={1,0,-1,0},sn[]={0,1,0,-1};
        long long xs[]={0,w,w,0},ys[]={0,0,h,h},x[4],y[4];
        for(int i=0;i<4;i++){long long u=(xs[i]-ox)*sx,v=(ys[i]-oy)*sy;x[i]=px+u*cs[a]-v*sn[a];y[i]=py+u*sn[a]+v*cs[a];}
        cout<<name<<" COINS";for(int i=0;i<4;i++)cout<<" "<<x[i]<<" "<<y[i];cout<<"\n";
        cout<<name<<" BOITE "<<*min_element(x,x+4)<<" "<<*min_element(y,y+4)<<" "<<*max_element(x,x+4)<<" "<<*max_element(y,y+4)<<"\n";
    }
    cout<<"REFUSES "<<refused<<"\n";
}
