#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
using namespace std;
int main(){
    int n; if(!(cin>>n)) return 0;
    vector<string> names(n); vector<int> declared(n),modified(n);
    vector<vector<string>> calls(n); unordered_map<string,int> id;
    for(int i=0;i<n;i++){string c; int k; cin>>names[i]>>c>>modified[i]>>k; id[names[i]]=i; declared[i]=c=="const"; while(k--){string x;cin>>x;calls[i].push_back(x);}}
    vector<int> possible=declared, done=declared;
    while(true){bool change=false; for(int i=0;i<n;i++) if(!possible[i]&&!modified[i]){bool ok=true;for(auto &s:calls[i]) if(!possible[id[s]]) ok=false; if(ok){possible[i]=1;change=true;}} if(!change)break;}
    auto print=[&](const string& label,bool roots){cout<<label; bool any=false;for(int i=0;i<n;i++) if(possible[i]&&!declared[i]){bool ok=true;for(auto &s:calls[i]) if(!declared[id[s]]) ok=false; if(!roots||ok){cout<<" "<<names[i];any=true;}} if(!any)cout<<" AUCUN";cout<<"\n";};
    print("POURRAIT",false); print("RACINES",true);
    int passes=0; while(true){vector<int> next=done; bool change=false; for(int i=0;i<n;i++) if(possible[i]&&!done[i]){bool ok=true;for(auto &s:calls[i]) if(!done[id[s]]) ok=false; if(ok){next[i]=1;change=true;}} if(!change)break;done=next;passes++;}
    cout<<"PASSES "<<passes<<"\n";
}
