#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
using namespace std;
bool suffix(const string&s,const string&e){return s.size()>=e.size()&&s.compare(s.size()-e.size(),e.size(),e)==0;}
int main(){
    int n;if(!(cin>>n))return 0;vector<string> names(n);vector<vector<string>> inc(n);unordered_map<string,int> idx;
    for(int i=0;i<n;i++){int k;cin>>names[i]>>k;idx[names[i]]=i;while(k--){string x;cin>>x;inc[i].push_back(x);}}
    auto count=[&](int target){int total=0;for(int i=0;i<n;i++)if(suffix(names[i],".cpp")){vector<int> stack={i};vector<bool> seen(n);bool found=false;while(!stack.empty()){int u=stack.back();stack.pop_back();if(seen[u])continue;seen[u]=true;if(u==target){found=true;break;}for(auto &v:inc[u])if(idx.count(v))stack.push_back(idx[v]);}total+=found;}return total;};
    int q;cin>>q;while(q--){string x;cin>>x;cout<<x<<" "<<count(idx[x])<<"\n";}
    int best=-1,score=-1;for(int i=0;i<n;i++)if(suffix(names[i],".h")){int v=count(i);if(v>score){score=v;best=i;}}
    if(best<0)cout<<"PLUS_LOURD AUCUN\n";else cout<<"PLUS_LOURD "<<names[best]<<" "<<score<<"\n";
}
