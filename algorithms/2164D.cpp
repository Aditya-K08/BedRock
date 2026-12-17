#include<bits/stdc++.h>
using namespace std;

void solve(){
    int n,kmx;
    cin>>n>>kmx;

    string s,t;
    cin>>s>>t;


    vector<int>src(n);
    iota(src.begin(),src.end(),0);

    int hi=n-1;
    for(int i=n-1;i>=0;i--){
        hi=min(hi,i);
        while(hi>=0 && t[i]!=s[hi]){
            hi--;
        }
        if(hi<0){
            cout<<"-1\n";
            return;
        }
        src[i]=hi;
    }

    int k=0;
    for(int i=0;i<n;i++){
        k=max(k,i-src[i]);
    }

    if(k>kmx){
        cout<<"-1\n";
        return;
    }

    cout<<k<<"\n";
    string curr=s;
    for(int i=1;i<=k;i++){
        string nxt=curr;
        for(int j=n-1;j>0;j--){
            int dist=j-src[j];
            if(dist >=i){
                nxt[j]=curr[j-1];   
            }
        }
        cout<<nxt<<"\n";
        curr=nxt;
    }

}


int main(){
    int t;
    cin>>t;

    while(t--) solve();
    return 0;
}