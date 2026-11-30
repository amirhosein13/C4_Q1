#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;
// usage: validator <subtask>   (samples | ab | small | medium | nohyphen | full)
int main(int argc, char* argv[]) {
	registerValidation(argc, argv);
	string sub = argc > 1 ? argv[1] : "full";
	long long LIM = 300000;
	if (sub == "small") LIM = 300;
	else if (sub == "medium") LIM = 20000;
	else if (sub != "samples" && sub != "ab" && sub != "nohyphen" && sub != "full") quitf(_fail, "unknown subtask %s", sub.c_str());
	int T = inf.readInt(1, 300000, "T");
	inf.readEoln();
	long long sum = 0;
	for (int i = 0; i < T; i++) {
		string s = inf.readToken("[a-z\\-]{1,300000}", "ops");
		inf.readEoln();
		sum += s.size();
		ensuref(sum <= 300000, "sum of n exceeds 300000");
		for (char c : s) {
			if (sub == "ab") ensuref(c == 'a' || c == 'b' || c == '-', "subtask ab: only 'a', 'b', '-' allowed");
			if (sub == "nohyphen") ensuref(c != '-', "subtask nohyphen: '-' not allowed");
		}
	}
	ensuref(sum <= LIM, "sum of n = %lld exceeds %lld for subtask %s", sum, LIM, sub.c_str());
	inf.readEof();
}
