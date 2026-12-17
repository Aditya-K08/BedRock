#include<bits/stdc++.h>
using namespace std;
#define int int64_t


vector<pair<int,int>> helper(const vector<int>&arr){
    vector<pair<int,int>>ans;
    int sum=0,mn=0;

    for(int i=0;i<arr.size();i++){
        sum+=arr[i];
        mn=min(mn,sum);
        if(sum>0 || arr.size()-1 == i){
            ans.push_back({-mn,sum});
            sum=0;
            mn=0;
        }
    }
    return ans;
}

void solve(){
    int n,k;
    cin>>n>>k;
    vector<int>arr(n);
    for(auto &x:arr) cin>>x;
    vector<int>left,right;
    for(int i=0;i<n;i++){
        if(i==(k-1)) continue;
        else if(i<k) left.push_back(arr[i]);
        else right.push_back(arr[i]);
    }

    int health=arr[k-1];

    if(left.empty() || right.empty()){
        cout<<"YES\n";
        return;
    }
    reverse(left.begin(),left.end());

    auto LeftSeg = helper(left);
    auto RightSeg = helper(right);

    int l=0,r=0;

    while(true){
        bool canI = false;
        if(l==LeftSeg.size() || r==RightSeg.size()){
            cout<<"YES\n";
            return;
        }
        int leftadd = LeftSeg[l].second;
        int rightadd = RightSeg[r].second;

        if(health >= LeftSeg[i].first){
            health+=leftadd;
            l++;
            canI = true;
        }

        if(l==LeftSeg.size()){
            cout<<"YES\n";
            return;
        }

        if(health >= RightSeg[i].first){
            health+=rightadd;
            r++;
            canI=true;
        }
        if(r==RightSeg.size()){
            cout<<"YES\n";  
            return;
        }
        if(!canI){
            cout<<"No\n";
            return;
        }
    }

    cout<<"YES\n";
}


int main(){
    int t;
    cin>>t;

    while(t--) solve();
    return 0;
}