#include<bits/stdc++.h>
using namespace std;
#define int int64_t
void solve(){
    int n;
    cin>>n;
    vector<int>arr(n);
    for(auto &x:arr) cin>>x;

    map<int,int>mp;

    int sum=0;
    mp[0]=1;
    int ans=0;

    for(int x:arr){
        sum+=x;
        int rem=((sum%n + n) %n);
        if(mp.count(sum%n)){
            ans+=mp[sum%n];
        }
        mp[sum%n]++;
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