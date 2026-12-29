#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
using namespace std;
int main(){
    string tag;if(!(cin>>tag))return 0;int k;cin>>k;unordered_set<string> protectedParts;
    while(k--){string x;cin>>x;protectedParts.insert(x);}
    int n;cin>>n;int pure=0,review=0,tests=0;vector<string> ready;
    for(int i=0;i<n;i++){
        string name;int b,t,e;cin>>name>>b;bool glue=false,split=false;
        while(b--){string x;cin>>x;if(x=="FENETRE"||x=="SOURIS"||x=="CLAVIER"||x=="GPU")glue=true;if(x=="DISQUE"||x=="HORLOGE"||x=="RESEAU")split=true;}
        cin>>t;string fault;while(t--){string x;cin>>x;if(fault.empty()&&protectedParts.count(x))fault=x;}cin>>e;
        string place=glue?"GLUE":split?"DECOUPER":"FICHIER_PUR";pure+=place=="FICHIER_PUR";review+=!fault.empty();tests+=e==0;
        cout<<name<<" "<<place<<" "<<(fault.empty()?"INTACT":"REVOIR "+fault)<<" "<<(e?"FILET_EXISTANT":"FILET_D_ABORD")<<"\n";
        if(fault.empty()&&e)ready.push_back(name);
    }
    cout<<"PURS "<<pure<<"\nA_REVOIR "<<review<<"\nFILETS_A_POSER "<<tests<<"\nPRETS";
    if(ready.empty())cout<<" AUCUN";else for(auto &x:ready)cout<<" "<<x;cout<<"\n";
}
