#include<bit/stdc++.h>
using namespace std;
#define int int64_t
void solve(){
    int n,k;
    cin>>n>>k;
    vector<int>arr(n);
    for(auto &x:arr) cin>>x;

    unordered_map<int,int>mp;

    int sum=0;
    mp[0]=1;
    int ans=0;
    for(int x:arr){
        sum+=x;
        if(mp.count(sum-k)){
            ans+=mp[sum-k];
        }
        mp[sum]++;
    }
    cout<<ans<<"\n";
}


int32_t main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t=1;
    //cin>>t;

    while(t--) solve();
    return 0;
}