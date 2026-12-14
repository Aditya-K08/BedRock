#include<bits/stdc++.h>
using namespace std;
#define int int64_t



void solve(){
    int n,k;
    cin>>n>>k;
    vector<int>arr(n);
    for(auto &x:arr) cin>>x;
    
    int lo=0,hi=accumulate(arr.begin(),arr.end(),0LL);
    int ans=0;
    while(lo<=hi){
        int mid=lo+(hi-lo)/2;

        auto feasible =[&](int mid){
            int sum=0;
            int cnt=0;
            for(int i=0;i<n;i++){
                if(sum+arr[i]>=mid){
                    cnt++;
                    sum=0;
                }
                sum+=arr[i];
            }
            return cnt>=k;
        };

        if(feasible(mid)){
            lo=mid+1;
            ans=max(ans,mid);
        }else{
            hi=mid-1;
        }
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