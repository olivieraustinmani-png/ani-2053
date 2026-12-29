#include <iostream>
#include <string>
#include <sstream>
#include <unordered_set>
#include <vector>
using namespace std;
struct Component{
    unordered_set<string> faults;int interval;long long elapsed=0;bool dirty=false;
    Component(const unordered_set<string>& f,int i):faults(f),interval(i){}
    bool has(const string& s)const{return faults.count(s)!=0;}
    void touch(){dirty=true;if(has("DEPUIS_MODIF"))elapsed=0;}
    bool tick(int d){if(has("ZERO_IGNORE")&&d<=0)return false;if(d>0||has("NEGATIF_COMPTE"))elapsed+=d;return (dirty||has("SANS_SALETE"))&&(has("STRICT")?elapsed>interval:elapsed>=interval);}
    void saved(){if(!has("SAVED_GARDE_SALETE"))dirty=false;if(!has("SAVED_GARDE_TEMPS"))elapsed=0;}
    string backup(const string& s){if(has("SECOURS_FIXE"))return "secours.nkref.auto";if(has("SECOURS_EST_DOC"))return s;if(s.empty())return has("SANS_NOM_VIDE")?"":"planche-sans-nom.nkref.auto";return s+".auto";}
};
bool test(const unordered_set<string>& f,int k){
    Component c(f,k==6?10:60);
    if(k==1){for(int i=0;i<3600;i++)if(c.tick(1))return false;return true;}
    if(k==2||k==3){c.touch();for(int i=0;i<59;i++)if(c.tick(1))return false;return k==2||c.tick(1);}
    if(k==4||k==5){c.touch();for(int i=0;i<60;i++)c.tick(1);c.saved();if(k==4){for(int i=0;i<120;i++)if(c.tick(1))return false;return true;}for(int i=0;i<120;i++)c.tick(1);c.touch();return c.tick(0);}
    if(k==6){c.touch();c.saved();for(int i=0;i<100;i++)if(c.tick(1))return false;return true;}
    string p="D:/planches/personnages.nkref",b=c.backup(p);
    if(k==7)return b!=p;
    if(k==8)return b.compare(0,p.size(),p)==0;
    return !c.backup("").empty();
}
int main(){
    string line;int detected=0,missed=0;vector<string> blind;
    while(getline(cin,line)){istringstream in(line);string name,x;if(!(in>>name))continue;unordered_set<string> f;while(in>>x)if(x!="AUCUN")f.insert(x);
        vector<int> failed;for(int i=1;i<=9;i++)if(!test(f,i))failed.push_back(i);
        cout<<name<<" "<<(failed.empty()?"PASSE":"ECHOUE");for(int i:failed)cout<<" "<<i;cout<<"\n";
        if(!f.empty()){if(failed.empty()){missed++;blind.push_back(name);}else detected++;}
    }
    cout<<"DETECTES "<<detected<<"\nNON_DETECTES "<<missed<<"\nANGLE_MORT";if(blind.empty())cout<<" AUCUN";else for(auto &x:blind)cout<<" "<<x;cout<<"\n";
}
