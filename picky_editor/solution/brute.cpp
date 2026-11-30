#include "editor.h"
#include <bits/stdc++.h>
using namespace std;
string final_string(string s){
	string S;
	for(char c:s){
		if(c=='-'){if(!S.empty())S.pop_back();continue;}
		S+=c;int m=S.size();bool bad=0;
		for(int L=1;2*L<=m&&!bad;L++)if(S.substr(m-2*L,L)==S.substr(m-L,L))bad=1;
		if(bad)S.pop_back();
	}
	return S;}
