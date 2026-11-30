#include "editor.h"
#include <bits/stdc++.h>
using namespace std;
// model idea, but the block tables keep only the latest position per hash and are never cleaned on '-' (fine without hyphens)
typedef unsigned long long u64;
const u64 M=(1ULL<<61)-1;const int N=300005,K=19;
u64 mul(u64 a,u64 b){__uint128_t c=(__uint128_t)a*b;u64 r=(u64)(c>>61)+(u64)(c&M);return r>=M?r-M:r;}
u64 B=911382323,H[N],P[N];int m;unordered_map<u64,int> mp[K];
u64 get(int l,int r){u64 x=H[r]+M-mul(H[l-1],P[r-l+1]);return x>=M?x-M:x;}
bool push(int c){
	int t=m+1;H[t]=mul(H[m],B)+c;if(H[t]>=M)H[t]-=M;
	for(int k=0;2<<k<=t;k++){int d=1<<k;auto it=mp[k].find(get(t-d+1,t));if(it==mp[k].end())continue;int L=t-it->second;
		if(L<=d)return 0;if(L<2*d&&2*L<=t&&get(t-2*L+1,t-L)==get(t-L+1,t))return 0;}
	m=t;for(int k=0;k<K&&(1<<k)<=t;k++)mp[k][get(t-(1<<k)+1,t)]=t;
	return 1;}
string final_string(string s){
	if(!P[0]){P[0]=1;for(int i=1;i<N;i++)P[i]=mul(P[i-1],B);}
	for(int k=0;k<K;k++)mp[k].clear();m=0;
	string S;for(char ch:s){if(ch=='-'){if(m)m--,S.pop_back();}else if(push(ch-'a'+1))S+=ch;}
	return S;}
