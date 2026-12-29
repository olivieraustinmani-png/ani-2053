#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
using namespace std;
struct Op{string kind,a,b;};
int main(){
    int n;if(!(cin>>n))return 0;vector<Op> ops(n);bool refused=false;
    for(int i=0;i<n;i++){cin>>ops[i].kind>>ops[i].a;if(ops[i].kind=="MOVE"||ops[i].kind=="COPY")cin>>ops[i].b;if(ops[i].kind=="COPY"){cout<<"REFUSE "<<i+1<<"\n";refused=true;}}
    if(refused)return 0;
    unordered_map<string,int> ptr;vector<string> order;int created=0,destroyed=0,nulls=0;
    auto ensure=[&](const string& s){if(!ptr.count(s)){ptr[s]=0;order.push_back(s);}};
    auto destroy=[&](int id){if(id){cout<<"DETRUIT "<<id<<"\n";destroyed++;}};
    for(int i=0;i<n;i++){auto &o=ops[i];ensure(o.a);if(o.kind=="NEW"){int fresh=++created;destroy(ptr[o.a]);ptr[o.a]=fresh;}else if(o.kind=="MOVE"){ensure(o.b);int old=ptr[o.a];ptr[o.a]=0;destroy(ptr[o.b]);ptr[o.b]=old;}else if(o.kind=="RESET"){destroy(ptr[o.a]);ptr[o.a]=0;}else if(o.kind=="USE"&&!ptr[o.a]){cout<<"NUL "<<i+1<<" "<<o.a<<"\n";nulls++;}}
    for(auto it=order.rbegin();it!=order.rend();++it)destroy(ptr[*it]);
    cout<<"CREES "<<created<<"\nDETRUITS "<<destroyed<<"\nNULS "<<nulls<<"\n";
}
