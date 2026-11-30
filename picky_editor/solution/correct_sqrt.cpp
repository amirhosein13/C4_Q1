#include "editor.h"
#include <bits/stdc++.h>
using namespace std;
// short squares checked directly, long ones via occurrences of the last block of length Q
typedef unsigned long long u64;
const u64 M=(1ULL<<61)-1;const int Q=256;
u64 mul(u64 a,u64 b){__uint128_t c=(__uint128_t)a*b;u64 r=(u64)(c>>61)+(u64)(c&M);return r>=M?r-M:r;}
u64 B;vector<u64> H{0},P{1};unordered_map<u64,vector<int>> occ;
u64 get(int l,int r){u64 x=H[r]+M-mul(H[l-1],P[r-l+1]);return x>=M?x-M:x;}
string final_string(string s){
	if(!B){mt19937_64 g(chrono::steady_clock::now().time_since_epoch().count());B=g()%(M-1000)+500;}
	string S;
	for(char c:s){
		int m=S.size();
		if(c=='-'){if(m){if(m>=Q)occ[get(m-Q+1,m)].pop_back();H.pop_back();S.pop_back();}continue;}
		int t=m+1;H.push_back((mul(H[m],B)+c-'a'+1)%M);while((int)P.size()<=t)P.push_back(mul(P.back(),B));
		bool bad=0;
		for(int L=1;L<=Q&&2*L<=t&&!bad;L++)if(get(t-2*L+1,t-L)==get(t-L+1,t))bad=1;
		if(!bad&&t>=2*Q){auto it=occ.find(get(t-Q+1,t));if(it!=occ.end())for(int j=(int)it->second.size()-1;j>=0;j--){int L=t-it->second[j];if(2*L>t)break;if(L>Q&&get(t-2*L+1,t-L)==get(t-L+1,t)){bad=1;break;}}}
		if(bad){H.pop_back();continue;}
		S+=c;if(t>=Q)occ[get(t-Q+1,t)].push_back(t);
	}
	string R=S;
	while(!S.empty()){int m=S.size();if(m>=Q)occ[get(m-Q+1,m)].pop_back();H.pop_back();S.pop_back();}
	return R;}
