#include "editor.h"
#include <bits/stdc++.h>
using namespace std;
// same idea as the model, but with std::map<hash,vector> tables: correct, too slow
typedef unsigned long long u64;
const u64 M=(1ULL<<61)-1;const int N=300005,K=19;
u64 mul(u64 a,u64 b){__uint128_t c=(__uint128_t)a*b;u64 r=(u64)(c>>61)+(u64)(c&M);return r>=M?r-M:r;}
u64 B,H[N],P[N];int m;map<u64,vector<int>> mp[K];
u64 get(int l,int r){u64 x=H[r]+M-mul(H[l-1],P[r-l+1]);return x>=M?x-M:x;}
bool push(int c){
	int t=m+1;H[t]=mul(H[m],B)+c;if(H[t]>=M)H[t]-=M;
	for(int k=0;2<<k<=t;k++){int d=1<<k;auto it=mp[k].find(get(t-d+1,t));if(it==mp[k].end()||it->second.empty())continue;int L=t-it->second.back();
		if(L<=d)return 0;if(L<2*d&&2*L<=t&&get(t-2*L+1,t-L)==get(t-L+1,t))return 0;}
	m=t;for(int k=0;k<K&&(1<<k)<=t;k++)mp[k][get(t-(1<<k)+1,t)].push_back(t);
	return 1;}
void pop(){for(int k=0;k<K&&(1<<k)<=m;k++){auto it=mp[k].find(get(m-(1<<k)+1,m));it->second.pop_back();if(it->second.empty())mp[k].erase(it);}m--;}
string final_string(string s){
	if(!B){mt19937_64 g(chrono::steady_clock::now().time_since_epoch().count());B=g()%(M-1000)+500;P[0]=1;for(int i=1;i<N;i++)P[i]=mul(P[i-1],B);}
	string S;for(char ch:s){if(ch=='-'){if(m)pop(),S.pop_back();}else if(push(ch-'a'+1))S+=ch;}
	while(m)pop();return S;}
