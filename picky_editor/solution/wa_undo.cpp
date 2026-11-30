#include "editor.h"
#include <bits/stdc++.h>
using namespace std;
// misreading: '-' undoes the last not-yet-undone letter operation, even a rejected one
typedef unsigned long long u64;
const u64 M=(1ULL<<61)-1;const int N=300005,K=19,TB=1<<22;
u64 mul(u64 a,u64 b){__uint128_t c=(__uint128_t)a*b;u64 r=(u64)(c>>61)+(u64)(c&M);return r>=M?r-M:r;}
u64 B,H[N],P[N],key[N*K];int nx[N*K],hd[TB],m;bool init_;
u64 get(int l,int r){u64 x=H[r]+M-mul(H[l-1],P[r-l+1]);return x>=M?x-M:x;}
int bk(u64 h,int k){return (int)(((h^(0x9E3779B97F4A7C15ULL*(k+1)))*0xBF58476D1CE4E5B9ULL)>>42);}
int find(u64 h,int k){for(int i=hd[bk(h,k)];i>=0;i=nx[i])if(i%K==k&&key[i]==h)return i/K;return -1;}
void pop(){for(int k=K-1;k>=0;k--)if((1<<k)<=m){int id=m*K+k;hd[bk(key[id],k)]=nx[id];}m--;}
bool push(int c){
	int t=m+1;H[t]=mul(H[m],B)+c;if(H[t]>=M)H[t]-=M;
	for(int k=0;2<<k<=t;k++){int d=1<<k;int p=find(get(t-d+1,t),k);if(p<0)continue;int L=t-p;
		if(L<=d)return 0;if(L<2*d&&2*L<=t&&get(t-2*L+1,t-L)==get(t-L+1,t))return 0;}
	m=t;for(int k=0;k<K&&(1<<k)<=t;k++){int id=t*K+k;u64 h=get(t-(1<<k)+1,t);key[id]=h;int b=bk(h,k);nx[id]=hd[b];hd[b]=id;}
	return 1;}
string final_string(string s){
	if(!init_){init_=1;mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());B=rng()%(M-1000)+500;P[0]=1;for(int i=1;i<N;i++)P[i]=mul(P[i-1],B);memset(hd,-1,sizeof hd);}
	string S;vector<bool> op;for(char ch:s){if(ch=='-'){if(!op.empty()){if(op.back())pop(),S.pop_back();op.pop_back();}}else{bool ok=push(ch-'a'+1);if(ok)S+=ch;op.push_back(ok);}}
	while(m)pop();return S;}
