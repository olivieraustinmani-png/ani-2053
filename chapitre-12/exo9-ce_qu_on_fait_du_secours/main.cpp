#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
int main(){
    string name,tag,d,b,lock;int proposed=0,deleted=0,readonly=0;
    while(cin>>name>>tag>>d>>tag>>b>>tag>>lock){
        cout<<name<<" ";
        if(lock=="PRIS"){cout<<"LECTURE_SEULE\n";readonly++;}
        else if(b=="-")cout<<(d=="-"?"PLANCHE_VIDE":"OUVRIR_DOCUMENT")<<"\n";
        else if(d=="-"){cout<<"PROPOSER SANS_NOM\n";proposed++;}
        else if(stoll(b)<=stoll(d)){cout<<"EFFACER_SECOURS\n";deleted++;}
        else{long long delta=stoll(b)-stoll(d);cout<<"PROPOSER "<<delta/60<<":"<<setfill('0')<<setw(2)<<delta%60<<setfill(' ')<<"\n";proposed++;}
    }
    cout<<"PROPOSES "<<proposed<<"\nEFFACES "<<deleted<<"\nLECTURE_SEULE "<<readonly<<"\n";
}
