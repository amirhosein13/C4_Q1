#include "editor.h"
#include <bits/stdc++.h>
using namespace std;
// O(|S|) per append: Z-function of reversed S+c
string final_string(string s){
	string S,R;vector<int> z;
	for(char c:s){
		if(c=='-'){if(!S.empty())S.pop_back();continue;}
		S+=c;int n=S.size();R.assign(S.rbegin(),S.rend());z.assign(n,0);bool bad=0;
		for(int i=1,l=0,r=0;2*i<=n;i++){
			if(i<r)z[i]=min(r-i,z[i-l]);
			while(i+z[i]<n&&R[z[i]]==R[i+z[i]])z[i]++;
			if(i+z[i]>r)l=i,r=i+z[i];
			if(z[i]>=i){bad=1;break;}
		}
		if(bad)S.pop_back();
	}
	return S;}
