#include <iostream>
#include <string>
#include <vector>
using namespace std;
int main(){
    string tag,mode,doc;long long interval;if(!(cin>>tag>>mode>>tag>>interval>>tag>>doc))return 0;
    vector<pair<long long,string>> events;long long s;string op;while(cin>>s>>op)events.push_back({s,op});
    string path=doc;long long elapsed=0,changes=0,original=0,last=0,finish=0;bool dirty=false,star=false;
    auto write=[&](long long time,bool automatic){
        string dest=automatic?path+".auto":path;
        cout<<time<<" "<<(automatic?"AUTO":"MANUEL")<<" "<<dest<<" "<<changes<<"\n";
        if(dest==doc)original=changes;
        if(automatic&&mode=="NAIF"){path=dest;star=false;}
        if(!automatic)star=false;
        dirty=false;elapsed=0;
    };
    auto advance=[&](long long from,long long to){
        if(to<from)return;
        long long count=to-from+1;
        if(dirty&&elapsed+count>=interval){long long wait=interval>elapsed?interval-elapsed:1;write(from+wait-1,true);elapsed+=count-wait;}
        else elapsed+=count;
    };
    size_t i=0;while(i<events.size()){
        s=events[i].first;advance(last+1,s-1);bool stop=false;
        while(i<events.size()&&events[i].first==s){op=events[i++].second;if(op=="FIN"){finish=s;stop=true;break;}if(op=="CHANGE"){changes++;dirty=true;star=true;}else if(op=="CTRL_S")write(s,false);}
        if(stop)break;if(s>=1)advance(s,s);last=s;
    }
    cout<<"FIN "<<finish<<"\nCHEMIN_COURANT "<<path<<"\nETOILE "<<(star?"OUI":"NON")<<"\nDOCUMENT "<<original<<" SUR "<<changes<<"\nHORS_DOCUMENT "<<changes-original<<"\n";
}
