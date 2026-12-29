#include <iostream>
#include <string>
#include <cctype>
using namespace std;
int main() {
    string c, line; if (!(cin >> c)) return 0;
    getline(cin,line);
    string state[5]={"ABSENT","ABSENT","ABSENT","ABSENT","ABSENT"};
    while (getline(cin,line)) {
        line=line.substr(0,line.find("//"));
        string s; for(unsigned char ch:line) if(!isspace(ch)) s+=char(ch);
        int i=-1;
        auto starts=[&](const string& p){return s.compare(0,p.size(),p)==0;};
        if(s.find("~"+c+"(")!=string::npos) i=0;
        else if(starts(c+"(const"+c+"&&")) i=3; // not a copy
        else if(starts(c+"(const"+c+"&")) i=1;
        else if(starts(c+"&operator=(const"+c+"&&")) i=4;
        else if(starts(c+"&operator=(const"+c+"&")) i=2;
        else if(starts(c+"("+c+"&&")) i=3;
        else if(starts(c+"&operator=("+c+"&&")) i=4;
        if(i==3 && starts(c+"(const"+c+"&&")) continue;
        if(i>=0) state[i]=s.size()>=8 && s.substr(s.size()-8)=="=delete;"?"SUPPRIME":
            s.size()>=9 && s.substr(s.size()-9)=="=default;"?"DEFAUT":"ECRIT";
    }
    const string names[]={"DESTRUCTEUR","COPIE","AFFECTATION_COPIE","DEPLACEMENT","AFFECTATION_DEPLACEMENT"};
    int n=0; for(int i=0;i<5;i++){cout<<names[i]<<" "<<state[i]<<"\n"; n+=state[i]!="ABSENT";}
    string rule=n==0?"ZERO":n==5?"CINQ":state[0]!="ABSENT"&&state[1]!="ABSENT"&&state[2]!="ABSENT"&&state[3]=="ABSENT"&&state[4]=="ABSENT"?"TROIS":"INCOMPLETE";
    cout<<"REGLE "<<rule<<"\n";
    if(rule=="INCOMPLETE") for(int i=0;i<((state[3]!="ABSENT"||state[4]!="ABSENT")?5:3);i++) if(state[i]=="ABSENT") cout<<"MANQUE "<<names[i]<<"\n";
    cout<<"POSSEDE "<<(state[0]=="ECRIT"?"OUI":"NON")<<"\nUNIQUE "<<(state[1]=="SUPPRIME"&&(state[3]=="ECRIT"||state[3]=="DEFAUT")?"OUI":"NON")<<"\n";
}
