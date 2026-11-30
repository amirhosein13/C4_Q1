#include "editor.h"
#include <bits/stdc++.h>
using namespace std;
// checks only squares of length 2 and 4
string final_string(string s){
	string S;
	for(char c:s){
		if(c=='-'){if(!S.empty())S.pop_back();continue;}
		int m=S.size();
		if(m>=1&&S[m-1]==c)continue;
		if(m>=3&&S[m-3]==S[m-1]&&S[m-2]==c)continue;
		S+=c;
	}
	return S;}
