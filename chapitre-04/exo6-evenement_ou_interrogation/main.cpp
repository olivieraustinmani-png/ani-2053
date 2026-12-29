#include <iostream>
#include <string>
using namespace std;
int main(){
    long long v;int n;if(!(cin>>v>>n))return 0;
    long long xe=0,xi=0,se=0,si=0,miss=0;bool space=false,left=false,right=false;
    for(int i=1;i<=n;i++){int k;cin>>k;int jumps=0;
        while(k--){string e;cin>>e;if(e.size()<2)continue;bool down=e[0]=='+';string key=e.substr(1);
            if(key=="SPACE"){space=down;if(down){se++;jumps++;}}
            else if(key=="LEFT"){left=down;if(down)xe-=v;}
            else if(key=="RIGHT"){right=down;if(down)xe+=v;}
        }
        if(space)si++;else miss+=jumps;
        if(right)xi+=v;if(left)xi-=v;
        cout<<i<<" "<<xe<<" "<<xi<<"\n";
    }
    cout<<"SAUTS EVENEMENTS "<<se<<"\nSAUTS INTERROGATION "<<si<<"\nMANQUES "<<miss<<"\n";
}
