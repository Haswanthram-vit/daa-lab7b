#include <iostream>
#include <vector>
#include <string>
using namespace std;

const int base=256;
const int mod=101;

int calculateHash(const string&str,int length)
{
    int hash=0;
    for(int i=0;i<length;i++)hash=(hash*base+str[i])%mod;
    return hash;
}

void Rabin_Karp_Partial(const string&text,const string&pattern,int n,int m)
{
    int m2=(2*m+2)/3;
    int h=1;
    for(int i=0;i<m-1;i++)h=(h*base)%mod;
    int patternHash=calculateHash(pattern,m);
    vector<pair<int,int>>partials;
    int currentHash=0;
    if(n>=m)currentHash=calculateHash(text,m);

    for(int s=0;s<n;s++)
    {
        int windowLen=(s+m<=n)?m:(n-s);
        if(s>0&&windowLen==m)
        {
            currentHash=(base*(currentHash-text[s-1]*h)+text[s+m-1])%mod;
            if(currentHash<0)currentHash+=mod;
        }
        if(windowLen==m&&currentHash==patternHash)
        {
            bool full=true;
            for(int i=0;i<m;i++)
            {
                if(pattern[i]!=text[s+i]){full=false;break;}
            }
            if(full)cout<<"Fully valid shift at "<<s<<"\n";
        }
        if(windowLen>=m2)
        {
            int k=0;
            for(int i=0;i<windowLen;i++)
            {
                if(pattern[i]==text[s+i])k++;
                else break;
            }
            if(k>=m2&&k<m)partials.push_back({s+1,k});
        }
    }
    cout<<"Partially valid shifts (shift, k): [";
    for(int i=0;i<partials.size();i++)
    {
        cout<<"("<<partials[i].first<<","<<partials[i].second<<")";
        if(i+1<partials.size())cout<<", ";
    }
    cout<<"]\n";
}

int main()
{
    string T,P;
    getline(cin,T);
    getline(cin,P);
    Rabin_Karp_Partial(T,P,T.length(),P.length());
}
