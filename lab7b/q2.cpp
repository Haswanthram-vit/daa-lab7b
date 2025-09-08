#include <iostream>
#include <vector>
#include <string>
using namespace std;

const int base=256;
const int mod=5;

int calculateHash(const string &str,int length)
{
    int h=0;
    for(int i=0;i<length;i++)
    {
        h=(h*base+str[i])%mod;
    }
    return h;
}

int RabinKarp_Spurious(const string &text,const string &pattern)
{
    int n=text.size();
    int m=pattern.size();
    if(m>n) return 0;

    int h=1;
    for(int i=0;i<m-1;i++)
    {
        h=(h*base)%mod;
    }

    int patternHash=calculateHash(pattern,m);
    int textHash=calculateHash(text,m);
    int spurious=0;

    for(int s=0;s<=n-m;s++)
    {
        if(patternHash==textHash)
        {
            bool fullMatch=true;
            for(int j=0;j<m;j++)
            {
                if(text[s+j]!=pattern[j])
                {
                    fullMatch=false;
                    break;
                }
            }
            if(!fullMatch) spurious++;
        }
        if(s<n-m)
        {
            textHash=(base*(textHash-text[s]*h)+text[s+m])%mod;
            if(textHash<0) textHash+=mod;
        }
    }
    return spurious;
}

int main()
{
    int k;
    cout<<"Enter number of texts/patterns (k): ";
    cin>>k;
    cin.ignore();

    vector<string> texts(k),patterns(k);
    cout<<"Enter "<<k<<" texts:\n";
    for(int i=0;i<k;i++) getline(cin,texts[i]);
    cout<<"Enter "<<k<<" patterns:\n";
    for(int j=0;j<k;j++) getline(cin,patterns[j]);

    int maxSpurious=-1;
    int minSpurious=1e9;
    pair<int,int> maxTuple,minTuple;

    for(int i=0;i<k;i++)
    {
        for(int j=0;j<k;j++)
        {
            int spurious=RabinKarp_Spurious(texts[i],patterns[j]);
            cout<<"Tuple (T"<<i+1<<", P"<<j+1<<") -> Spurious hits = "<<spurious<<"\n";
            if(spurious>maxSpurious)
            {
                maxSpurious=spurious;
                maxTuple={i+1,j+1};
            }
            if(spurious<minSpurious)
            {
                minSpurious=spurious;
                minTuple={i+1,j+1};
            }
        }
    }

    cout<<"Maximum spurious hits: "<<maxSpurious<<" for tuple (T"<<maxTuple.first<<", P"<<maxTuple.second<<")\n";
    cout<<"Minimum spurious hits: "<<minSpurious<<" for tuple (T"<<minTuple.first<<", P"<<minTuple.second<<")\n";
}
