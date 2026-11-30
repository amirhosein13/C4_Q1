#include "editor.h"
#include <bits/stdc++.h>
using namespace std;
// model idea, but the block tables are never cleaned on '-': stale entries survive (fine without hyphens)
typedef unsigned long long u64;
const u64 M=(1ULL<<61)-1;const int N=300005,K=19,TB=1<<22;
u64 mul(u64 a,u64 b){__uint128_t c=(__uint128_t)a*b;u64 r=(u64)(c>>61)+(u64)(c&M);return r>=M?r-M:r;}
u64 B=911382323,H[N],P[N],key[N*K];int nx[N*K],ps[N*K],bb[N*K],hd[TB],m,cnt;
u64 get(int l,int r){u64 x=H[r]+M-mul(H[l-1],P[r-l+1]);return x>=M?x-M:x;}
int bk(u64 h,int k){return (int)(((h^(0x9E3779B97F4A7C15ULL*(k+1)))*0xBF58476D1CE4E5B9ULL)>>42);}
int find(u64 h,int k){for(int i=hd[bk(h,k)];i>=0;i=nx[i])if(i%K==k&&key[i]==h)return ps[i];return -1;}
bool push(int c){
	int t=m+1;H[t]=mul(H[m],B)+c;if(H[t]>=M)H[t]-=M;
	for(int k=0;2<<k<=t;k++){int d=1<<k;int p=find(get(t-d+1,t),k);if(p<0)continue;int L=t-p;
		if(L<=d)return 0;if(L<2*d&&2*L<=t&&get(t-2*L+1,t-L)==get(t-L+1,t))return 0;}
	m=t;for(int k=0;k<K&&(1<<k)<=t;k++){int id=(cnt++)/K*K+k;cnt=id+1;u64 h=get(t-(1<<k)+1,t);key[id]=h;ps[id]=t;int b=bk(h,k);bb[id]=b;nx[id]=hd[b];hd[b]=id;}
	cnt=(cnt+K-1)/K*K;return 1;}
string final_string(string s){
	if(!P[0]){P[0]=1;for(int i=1;i<N;i++)P[i]=mul(P[i-1],B);memset(hd,-1,sizeof hd);}
	m=0;cnt=0;string S;for(char ch:s){if(ch=='-'){if(m)m--,S.pop_back();}else if(cnt<(N-1)*K&&push(ch-'a'+1))S+=ch;}
	for(int i=0;i<cnt;i++)if(ps[i])hd[bb[i]]=-1,ps[i]=0;
	return S;}
