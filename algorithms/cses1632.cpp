#include<bits/stdc++.h>
using namespace std;
#define int int64_t

void solve(){
    int n,k;
    cin>>n>>k;

    vector<array<int,2>>arr(n);
    for(auto &x:arr) cin>>x[0]>>x[1];

    sort(arr.begin(),arr.end(),[](const auto &x,const auto &y){
        return x[1]<y[1];
    });

    multiset<int>st;
    int ans=0;

    for(auto [l,r]:arr){
        auto it=st.upper_bound(l);

        if(it!=st.begin()){
            --it;
            st.erase(it);
            st.insert(r);
            ans++;
        }else if(st.size()<k){
            st.insert(r);
            ans++;
        }
    }

    cout<<ans<<"\n";
}

int32_t main(){
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();
    return 0;
}