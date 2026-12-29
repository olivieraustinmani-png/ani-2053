#include <iostream>
#include <cmath>
using namespace std;
int main(){
    int n;if(!(cin>>n))return 0;int visible=0,refused=0;
    while(n--){long long r,k;cin>>r>>k;cout<<r<<" "<<k<<" ";
        if(k<3){cout<<"REFUSE\n";refused++;continue;}
        double g=double(r)*(1.0-cos(3.141592653589793/double(k)));
        long long gap=(long long)floor(g*1000.0);
        cout<<gap<<" ";if(g==0){cout<<"JAMAIS\n";continue;}
        long long zoom=(long long)ceil(100.0/g);cout<<zoom<<" "<<(zoom<=100?"VISIBLE":"INVISIBLE")<<"\n";visible+=zoom<=100;
    }
    cout<<"VISIBLES "<<visible<<"\nREFUSES "<<refused<<"\n";
}
