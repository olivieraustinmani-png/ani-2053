#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
using namespace std;
int main(){
    int n;if(!(cin>>n))return 0;vector<string> order;unordered_map<string,bool> full;
    for(int i=0;i<n;i++){string t,u;cin>>t>>u;if(!full.count(t)){order.push_back(t);full[t]=false;}if(u=="VALEUR"||u=="BASE"||u=="CORPS"||u=="TAILLE")full[t]=true;}
    int a;cin>>a;unordered_set<string> included;while(a--){string t;cin>>t;included.insert(t);}
    int yes=0,no=0,remove=0;for(auto &t:order){cout<<t<<" "<<(full[t]?"INCLURE":"ANTICIPER")<<"\n";if(full[t])yes++;else{no++;remove+=included.count(t);}}
    cout<<"INCLURE "<<yes<<"\nANTICIPER "<<no<<"\nINCLUSIONS_RETIREES "<<remove<<"\n";
}
