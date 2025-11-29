#include <bits/stdc++.h>
using namespace std;

class disJointset{
    public:
    vector<int> par;
    vector<int> rank;

     disJointset(int n){
        par.resize(n+1);
        rank.resize(n+1);
        for(int i=0;i<=n;i++){
            par[i]=i;
            rank[i]=0;
        }
    }
    int findPar(int x){
        if(par[x]==x){
            return x;
        }
        return par[x]=findPar(par[x]);
    }
    void unionByRank(int u,int v){
        int pu = findPar(u);
        int pv = findPar(v);
        if(rank[pu]>=rank[pv]){
           if(rank[pu]==rank[pv]){
            rank[pu]++;
           }
           par[pv]=pu;
        }
        else{
             par[pu]=pv;
        }
    }
};

int main() {
    // cout<<"hello"<<endl;
    // disJointset ds(7);
    // ds.unionByRank(1,2);
    // ds.unionByRank(2,3);
    // ds.unionByRank(4,5);
    // ds.unionByRank(6,7);
    // ds.unionByRank(5,6);
    // ds.unionByRank(3,7);
    // vector<int> par = ds.par;
    // for(int i=0;i<=7;i++){
    //     cout<<i<<"'s parent is"<<par[i]<<endl;
    // }

    int x=300;
    int *p = &x;
    cout<<*p<<endl;
    char*q = (char*) p;
    cout<<*q;
    return 0;
}
