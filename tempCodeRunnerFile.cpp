#include<bits/stdc++.h>
using namespace std;
int Find(vector<int>& parent,int a){
    return parent[a]=(parent[a]==a)? a : Find(parent,parent[a]);
}
void Union(vector<int>& parent,vector<int>& rank,int a,int b){
    a = Find(parent,a);
    b = Find(parent,b);
    if(a==b) return; // a and b are in the same componantt
    if(rank[a] >= rank[b]){
        rank[a]++;
        parent[b]=a;
    }
    else{
        rank[b]++;
        parent[a]=b;
    }
}
struct edge { // in order to create edgelist
    //  all the edge will have
    int src;
    int dest;
    int wt;
};
bool cmp(edge e1,edge e2){ // to compare
    return e1.wt<e2.wt;
}
int kruskals(vector<edge>& input,int v,int e){
    // sort the edge list in increasing order of weight
    sort(input.begin(),input.end(),cmp);
    vector<int> parent(v+1);
    vector<int> rank(v+1,1);
    for(int i=0;i<=v;i++){
        parent[i]=i;
    }
    int edgecount = 0; // how many edges you have picked
    int i = 0;
    int ans = 0;
    while(edgecount<v-1 && i<input.size() ){ // because tree with n vertices has n-1 edges
        edge curr = input[i]; //because input is sorted so we will get min wt edge
        int srcpar = Find(parent,curr.src);
        int destpar = Find(parent,curr.dest);
        if(srcpar != destpar){ //two vertices have different parents
            // include the edge it will not form a cycle
            Union(parent,rank,srcpar,destpar); 
            ans += curr.wt;
            edgecount++;
        }
        i++; // doesnt matter you still need to goto the next edge
    }
    return ans;
}
int main(){
    int v,e;
    cin>>v>>e;
    vector<edge> vec(e); //vector of edles of length e
    for(int i=0;i<e;i++){
        cin>>vec[i].src>>vec[i].dest>>vec[i].wt;
    }
    cout<<kruskals(vec,v,e);
    return 0;
}


// 4 vertices
// 6 edges
// 1 2 5
// 1 3 3 
// 4 1 6
// 2 4 7
// 3 2 4
// 2 4 5

//output
// 12