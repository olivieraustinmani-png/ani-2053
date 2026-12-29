#include <iostream>
#include <algorithm>
using namespace std;
long long rounded(long long a,long long b){return (2*a+b)/(2*b);}
int main(){
    long long rw,rh,aw,ah,w,h;if(!(cin>>rw>>rh>>aw>>ah>>w>>h))return 0;
    int bands=0;
    auto print=[&](const char* name,long long x,long long y,long long vw,long long vh,long long mw,long long mh){
        cout<<name<<" "<<x<<" "<<y<<" "<<vw<<" "<<vh<<" "<<mw<<" "<<mh<<"\n";bands+=vw<w||vh<h;};
    bool ref=rw&&rh;
    print("FOLLOW_WINDOW",0,0,w,h,w,h);
    print("STRETCH",0,0,w,h,ref?rw:w,ref?rh:h);
    auto fit=[&](const char* name,bool integer){
        if(!ref){print(name,0,0,w,h,w,h);return;}
        long long vw,vh;
        if(integer&&w>=rw&&h>=rh){long long k=min(w/rw,h/rh);vw=rw*k;vh=rh*k;}
        else if(w*rh<=h*rw){vw=w;vh=rounded(rh*w,rw);}
        else{vh=h;vw=rounded(rw*h,rh);}
        print(name,(w-vw)/2,(h-vh)/2,vw,vh,rw,rh);
    };
    fit("FIT_LETTERBOX",false);fit("INTEGER_SCALE",true);
    long long mw=w,mh=h;if(ref){if(w*rh>h*rw){mw=rw;mh=rounded(rw*h,w);}else{mw=rounded(rh*w,h);mh=rh;}}
    print("FIT_CROP",0,0,w,h,mw,mh);print("MANUAL",0,0,aw,ah,aw,ah);
    cout<<"BANDES "<<bands<<"\nDEFORMATION "<<(ref&&w*rh!=h*rw?"OUI":"NON")<<"\n";
}
