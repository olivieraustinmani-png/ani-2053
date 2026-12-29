#include <iostream>
#include <string>
#include <vector>
using namespace std;
int main(){
    string tag,usage;int before,after,total,fail,h,w; if(!(cin>>tag>>before>>after>>tag>>total>>fail>>tag>>h>>w))return 0;
    vector<string>a(h),b(h);for(auto &s:a)cin>>s;for(auto &s:b)cin>>s;cin>>tag>>usage;
    int stopped=0,cost=30;cout<<"1 COMPILATION ";if(after>before){cout<<"ECHEC +"<<after-before<<"\n";stopped=1;}else cout<<"OK\n";
    cout<<"2 TESTS ";if(stopped)cout<<"NON_JOUEE\n";else{cost+=60;if(!total){cout<<"ECHEC AUCUN_TEST\n";stopped=2;}else if(fail){cout<<"ECHEC "<<fail<<"\n";stopped=2;}else cout<<"OK "<<total<<"\n";}
    cout<<"3 CAPTURES ";if(stopped)cout<<"NON_JOUEE\n";else{cost+=180;int count=0,r=0,c=0;for(int i=0;i<h;i++)for(int j=0;j<w;j++)if(a[i][j]!=b[i][j]){if(!count){r=i+1;c=j+1;}count++;}if(count){cout<<"ECHEC "<<count<<" "<<r<<" "<<c<<"\n";stopped=3;}else cout<<"OK\n";}
    cout<<"4 USAGE ";if(stopped)cout<<"NON_JOUEE\n";else{cost+=600;if(usage=="PLAINTE"){cout<<"ECHEC\n";stopped=4;}else cout<<"OK\n";}
    cout<<"COUT "<<cost<<"\nVERDICT ";if(stopped)cout<<"CASSE "<<stopped<<"\n";else cout<<"RIEN_CASSE\n";
}
