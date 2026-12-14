#include<bits/stdc++.h>
using namespace std;


void solve(){
    int n;
    cin>>n;
    vector<int>arr(n);

    for(auto &x:arr) cin>>x;

    stack<int>st;
    vector<int>prevSmall(n,0);
    for(int i=0;i<n;i++){
        while(!st.empty() && arr[st.top()]>=arr[i]){
            st.pop();
        }
        if(!st.empty()) prevSmall[i]=arr[st.top()];
        st.push(i);
    }

}

int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t=1;
    //cin>>t;
    while(t--) solve();
    return 0;
}