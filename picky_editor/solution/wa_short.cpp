#include "editor.h"
#include <bits/stdc++.h>
using namespace std;
// heuristic: only squares with half-length <= 50 are checked
string final_string(string s){
	string S;
	for(char c:s){
		if(c=='-'){if(!S.empty())S.pop_back();continue;}
		S+=c;int m=S.size();bool bad=0;
		for(int L=1;L<=50&&2*L<=m&&!bad;L++){int j=0;while(j<L&&S[m-1-j]==S[m-1-L-j])j++;if(j==L)bad=1;}
		if(bad)S.pop_back();
	}
	return S;}
