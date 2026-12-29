#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;
struct Patch{string name;int lines=0,contacts=0,touched=0;};
int main(){
    vector<Patch> patches;string line;bool existing=false,block=false;
    while(getline(cin,line)){if(line.empty())continue;istringstream in(line);string op,name,kind;in>>op;if(op=="PATCH"){in>>name;patches.push_back({name});existing=block=false;}else if(op=="FICHIER"){in>>name>>kind;existing=kind=="EXISTANT";block=false;}else if(!patches.empty()){
        char c=line[0];auto &p=patches.back();if(c=='=')block=false;else if(c=='+'||c=='-'){p.lines++;if(existing){if(!block)p.contacts++;block=true;if(c=='-')p.touched++;}}
    }}
    if(patches.empty()){cout<<"AUCUN\n";return 0;}size_t safe=0,shortest=0;
    for(size_t i=0;i<patches.size();i++){auto &p=patches[i];int risk=p.contacts+p.touched;
        cout<<p.name<<" LIGNES "<<p.lines<<" CONTACTS "<<p.contacts<<" TOUCHEES "<<p.touched<<" RISQUE "<<risk<<" VERDICT "<<(p.touched?"MODIFICATION":"AJOUT")<<"\n";
        if(risk<patches[safe].contacts+patches[safe].touched)safe=i;if(p.lines<patches[shortest].lines)shortest=i;
    }
    cout<<"LE_PLUS_SUR "<<patches[safe].name<<"\nLE_PLUS_COURT "<<patches[shortest].name<<"\n";
}
