#include <iostream>
#include <algorithm>
using namespace std;
int main(){
    long long c,r,w,h,f,d,p;if(!(cin>>c>>r>>w>>h>>f>>d>>p))return 0;
    int n;cin>>n;long long elapsed=0,frame=0,adv=0,clamp=0;
    while(n--){long long dt;cin>>dt;if(dt>p){dt=p;clamp++;}elapsed+=dt;
        long long steps=elapsed/d;elapsed%=d;adv+=steps;frame=(frame+steps)%f;
        cout<<frame<<" "<<(frame%c)*w<<" "<<(frame/c)*h<<" "<<w<<" "<<h<<"\n";
    }
    cout<<"AVANCES "<<adv<<"\nPLAFONNES "<<clamp<<"\n";
}
