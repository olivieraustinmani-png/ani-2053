#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <sstream>
using namespace std;
int main(){
    vector<vector<string>> blocks(1);unordered_map<string,bool> alive;
    unordered_map<string,vector<string>> deps;
    auto release=[&](const string& x,bool explicitClose){
        if(!alive[x])return true;
        for(auto &b:deps[x])if(!alive[b]){cout<<"PLANTAGE "<<x<<" "<<b<<"\n";return false;}
        alive[x]=false;cout<<(explicitClose?"FERME ":"DETRUIT ")<<x<<"\n";return true;
    };
    auto closeBlock=[&](){for(auto it=blocks.back().rbegin();it!=blocks.back().rend();++it)if(!release(*it,false))return false;blocks.pop_back();return true;};
    string line;while(getline(cin,line)){istringstream in(line);string op,a,b;in>>op;if(op=="{")blocks.emplace_back();else if(op=="}"){if(!closeBlock())return 0;}else if(op=="DECL"){in>>a;alive[a]=true;blocks.back().push_back(a);}else if(op=="DEPEND"){in>>a>>b;deps[a].push_back(b);}else if(op=="FERME"){in>>a;if(!release(a,true))return 0;}}
    if(!closeBlock())return 0;cout<<"PROPRE\n";
}
