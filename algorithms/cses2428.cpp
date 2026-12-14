#include<bits/stdc++.h>
using namespace std;
#define int int64_t
void solve(){
    int n,k;
    cin>>n>>k;
    vector<int>arr(n);
    for(auto &x:arr) cin>>x;
    
    map<int,int>mp;
    int lo=0;
    int ans=0;
    for(int i=0;i<n;i++){
        mp[arr[i]]++;
        while(mp.size()>k){
            mp[arr[lo]]--;
            if(mp[arr[lo]]==0) mp.erase(arr[lo]);
            lo++;
        }
        ans+=i-lo+1;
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
