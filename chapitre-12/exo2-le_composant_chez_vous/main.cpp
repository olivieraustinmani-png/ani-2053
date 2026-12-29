#include <iostream>
#include <string>
using namespace std;
int main(){
    string t,doc;long long interval;if(!(cin>>t>>interval>>t>>doc))return 0;
    string backup=doc=="-"?"planche-sans-nom.nkref.auto":doc+".auto";
    long long elapsed=0,time=0,saves=0,errors=0;bool dirty=false,ok=true;
    while(cin>>t){
        if(t=="TOUCH")dirty=true;
        else if(t=="DISQUE"){string mode;cin>>mode;ok=mode=="OK";}
        else if(t=="TICK"){long long d;cin>>d;if(d>0){elapsed+=d;time+=d;}if(dirty&&elapsed>=interval){cout<<time<<" "<<(ok?"SECOURS":"ECHEC")<<"\n";if(ok){saves++;dirty=false;elapsed=0;}else errors++;}}
        else if(t=="CTRL_S"){cout<<time<<" "<<(ok?"MANUELLE":"MANUELLE_ECHEC")<<"\n";if(ok){dirty=false;elapsed=0;}else errors++;}
    }
    cout<<"SAUVEGARDES "<<saves<<"\nECHECS "<<errors<<"\nEN_ATTENTE "<<(dirty?"OUI":"NON")<<"\nSECOURS_NOM "<<backup<<"\n";
}
