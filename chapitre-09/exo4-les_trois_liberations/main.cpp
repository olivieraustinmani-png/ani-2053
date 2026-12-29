#include <iostream>
#include <vector>
#include <string>
using namespace std;
int main(){
    int s,v,f,n; if(!(cin>>s>>v>>f>>n)) return 0;
    vector<int> board; vector<bool> freed(1,false); int count=0;
    auto release=[&](int id,int times,const string& step){for(int j=0;j<times;j++){if(freed[id]){cout<<"PLANTAGE "<<step<<" TEXTURE "<<id<<"\n";return false;} freed[id]=true;}return true;};
    for(int k=1;k<=n;k++){string op;cin>>op;if(op=="AJOUTE"){board.push_back(++count);freed.push_back(false);}else if(op=="SUPPRIME"){int i;cin>>i;if(!release(board[i],s,to_string(k)))return 0;board.erase(board.begin()+i);}else if(op=="VIDE"){for(int id:board)if(!release(id,v,to_string(k)))return 0;board.clear();}}
    for(int id:board)if(!release(id,f,"FIN"))return 0;
    int lost=0;for(int i=1;i<=count;i++)lost+=!freed[i];
    cout<<"CREEES "<<count<<"\nFUITES "<<lost<<"\nPERDUES";if(!lost)cout<<" AUCUN";else for(int i=1;i<=count;i++)if(!freed[i])cout<<" "<<i;cout<<"\n";
}
