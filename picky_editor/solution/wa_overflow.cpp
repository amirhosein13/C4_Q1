#include "editor.h"
#include <bits/stdc++.h>
using namespace std;
// model idea, hash mod 1e9+7 but computed in int (products overflow)
const int M=1000000007,B=131;const int N=300005,K=19,TB=1<<22;
int H[N],P[N],key[N*K];int nx[N*K],hd[TB],m;bool init_;
int get(int l,int r){unsigned x=(unsigned)H[l-1]*(unsigned)P[r-l+1];int y=(int)(x%M);return ((H[r]-y)%M+M)%M;}
int bk(int h,int k){return (int)((((unsigned long long)(unsigned)h^(0x9E3779B97F4A7C15ULL*(k+1)))*0xBF58476D1CE4E5B9ULL)>>42);}
int find(int h,int k){for(int i=hd[bk(h,k)];i>=0;i=nx[i])if(i%K==k&&key[i]==h)return i/K;return -1;}
void pop(){for(int k=K-1;k>=0;k--)if((1<<k)<=m){int id=m*K+k;hd[bk(key[id],k)]=nx[id];}m--;}
bool push(int c){
	int t=m+1;H[t]=(int)(((unsigned)H[m]*(unsigned)B+c)%M);
	for(int k=0;2<<k<=t;k++){int d=1<<k;int p=find(get(t-d+1,t),k);if(p<0)continue;int L=t-p;
		if(L<=d)return 0;if(L<2*d&&2*L<=t&&get(t-2*L+1,t-L)==get(t-L+1,t))return 0;}
	m=t;for(int k=0;k<K&&(1<<k)<=t;k++){int id=t*K+k;int h=get(t-(1<<k)+1,t);key[id]=h;int b=bk(h,k);nx[id]=hd[b];hd[b]=id;}
	return 1;}
string final_string(string s){
	if(!init_){init_=1;P[0]=1;for(int i=1;i<N;i++)P[i]=(int)((unsigned)P[i-1]*(unsigned)B%M);memset(hd,-1,sizeof hd);}
	string S;for(char ch:s){if(ch=='-'){if(m)pop(),S.pop_back();}else if(push(ch-'a'+1))S+=ch;}
	while(m)pop();return S;}
