#include "testlib.h"
#include "sq.h"
using namespace std;
// Usage: gen <mode> <TOT> <T> [params...]
//   rand  TOT T A ph            uniform letters from first A, hyphen with ph%
//   walk  TOT T A ph pr minL    guided walk; pr% picks a letter that is rejected
//                               (only squares with half-length >= minL), else an accepted letter
//   saw   TOT T A up down pr    repeat: ~up walk steps, then ~down hyphens
//   many  TOT A ph              TOT test cases of length 1
//   fixed TOT T str             each case = str repeated/truncated to its length
//   rep   TOT T A lo hi         random square-free block X (|X| in [lo,hi], A letters), then X repeated;
//                               the first rejection only creates a square of half-length |X|
//   word  TOT T kind ph pr minL  follow an infinite ternary square-free word (kind 0: Thue, 1: Leech),
//                               letters randomly renamed; hyphens with ph%, rejected letters with pr%
SqStack st;
vector<int> splitLens(int TOT, int T) {
	vector<int> len(T, 1); int rest = TOT - T;
	if (T == 1) { len[0] = TOT; return len; }
	vector<int> cuts; for (int i = 0; i < T - 1; i++) cuts.push_back(rnd.next(0, rest));
	sort(cuts.begin(), cuts.end()); int prev = 0;
	for (int i = 0; i < T - 1; i++) { len[i] += cuts[i] - prev; prev = cuts[i]; }
	len[T - 1] += rest - prev; shuffle(len.begin(), len.end()); return len;
}
string walkCase(int n, int A, int ph, int pr, int minL) {
	string out; st.clear();
	while ((int)out.size() < n) {
		if (rnd.next(100) < ph) { out += '-'; st.op('-'); continue; }
		vector<char> acc; vector<pair<int, char>> rej;
		for (int c = 0; c < A; c++) {
			auto v = st.probe('a' + c);
			if (v.empty()) acc.push_back('a' + c);
			else if (v[0] >= minL) rej.push_back({v.back(), 'a' + c});
		}
		if (!rej.empty() && rnd.next(100) < pr) {
			sort(rej.rbegin(), rej.rend());
			char c = rnd.next(2) ? rej[0].second : rej[rnd.next((int)rej.size())].second;
			out += c; continue;
		}
		if (acc.empty()) { if (ph == 0) out += char('a' + rnd.next(A)); else { out += '-'; st.op('-'); } continue; }
		char c = acc[rnd.next((int)acc.size())]; out += c; st.push(c);
	}
	return out;
}
string infWord(int kind, int len) {
	string w;
	if (kind == 0) { // number of 1s between consecutive 0s of Thue-Morse
		int cnt = 0, seen = 0;
		for (long long i = 0; (int)w.size() < len; i++) {
			if (__builtin_popcountll(i) & 1) cnt++;
			else { if (seen) w += char('a' + cnt); seen = 1; cnt = 0; }
		}
	} else {
		const char* img[3] = {"abcbacbcabcba", "bcacbacabcacb", "cabacbabcabac"};
		w = "a";
		while ((int)w.size() < len) { string t; for (char c : w) t += img[c - 'a']; w = t; }
	}
	w.resize(len); return w;
}
int main(int argc, char* argv[]) {
	registerGen(argc, argv, 1);
	string mode = argv[1]; int TOT = atoi(argv[2]);
	vector<string> cases;
	if (mode == "rand") {
		int T = atoi(argv[3]), A = atoi(argv[4]), ph = atoi(argv[5]);
		for (int n : splitLens(TOT, T)) { string s; for (int i = 0; i < n; i++) s += rnd.next(100) < ph ? '-' : char('a' + rnd.next(A)); cases.push_back(s); }
	} else if (mode == "walk") {
		int T = atoi(argv[3]), A = atoi(argv[4]), ph = atoi(argv[5]), pr = atoi(argv[6]), minL = atoi(argv[7]);
		for (int n : splitLens(TOT, T)) cases.push_back(walkCase(n, A, ph, pr, minL));
	} else if (mode == "saw") {
		int T = atoi(argv[3]), A = atoi(argv[4]), up = atoi(argv[5]), down = atoi(argv[6]), pr = atoi(argv[7]);
		for (int n : splitLens(TOT, T)) {
			string out; st.clear();
			while ((int)out.size() < n) {
				int u = rnd.next(1, up), d = rnd.next(0, down);
				for (int i = 0; i < u && (int)out.size() < n; i++) {
					vector<char> acc, rej;
					for (int c = 0; c < A; c++) (st.probe('a' + c).empty() ? acc : rej).push_back('a' + c);
					if (!rej.empty() && rnd.next(100) < pr) { out += rej[rnd.next((int)rej.size())]; continue; }
					if (acc.empty()) { out += '-'; st.op('-'); continue; }
					char c = acc[rnd.next((int)acc.size())]; out += c; st.push(c);
				}
				for (int i = 0; i < d && (int)out.size() < n; i++) { out += '-'; st.op('-'); }
			}
			cases.push_back(out);
		}
	} else if (mode == "many") {
		int A = atoi(argv[3]), ph = atoi(argv[4]);
		for (int i = 0; i < TOT; i++) cases.push_back(string(1, rnd.next(100) < ph ? '-' : char('a' + rnd.next(A))));
	} else if (mode == "fixed") {
		int T = atoi(argv[3]); string p = argv[4];
		for (int n : splitLens(TOT, T)) { string s; for (int i = 0; i < n; i++) s += p[i % p.size()]; cases.push_back(s); }
	} else if (mode == "rep") {
		int T = atoi(argv[3]), A = atoi(argv[4]), lo = atoi(argv[5]), hi = atoi(argv[6]);
		for (int n : splitLens(TOT, T)) {
			int len = min(n, rnd.next(lo, hi)); string X;
			for (int tries = 0; tries < 1000; tries++) {
				st.clear(); X.clear(); int fails = 0;
				while ((int)X.size() < len && fails < 100) { char c = 'a' + rnd.next(A); if (st.tryAppend(c)) X += c; else fails++; }
				if ((int)X.size() < len) continue;
				vector<int> v; for (int j = 0; j + 1 < len && v.empty(); j++) { v = st.probe(X[j]); if (v.empty()) st.push(X[j]); }
				if (v.empty() && len >= 2) break; // X X[0..len-2] square-free: last letter of 2nd copy is the first rejection
			}
			string s; while ((int)s.size() < n) s += X; s.resize(n); cases.push_back(s);
		}
	} else if (mode == "word") {
		int T = atoi(argv[3]), kind = atoi(argv[4]), ph = atoi(argv[5]), pr = atoi(argv[6]), minL = atoi(argv[7]);
		for (int n : splitLens(TOT, T)) {
			string w = infWord(kind, n + 1), perm = "abcdefghijklmnopqrstuvwxyz"; shuffle(perm.begin(), perm.end());
			for (char &c : w) c = perm[c - 'a'];
			string out; st.clear();
			while ((int)out.size() < n) {
				if (st.size() && rnd.next(100) < ph) { out += '-'; st.op('-'); continue; }
				if (rnd.next(100) < pr) {
					vector<pair<int, char>> rej;
					for (int c = 0; c < 3; c++) { auto v = st.probe(perm[c]); if (!v.empty() && v[0] >= minL) rej.push_back({v.back(), perm[c]}); }
					if (!rej.empty()) { sort(rej.rbegin(), rej.rend()); out += rnd.next(2) ? rej[0].second : rej[rnd.next((int)rej.size())].second; continue; }
				}
				char c = w[st.size()]; out += c; st.push(c);
			}
			cases.push_back(out);
		}
	} else quitf(_fail, "unknown mode");
	printf("%d\n", (int)cases.size());
	for (auto &s : cases) printf("%s\n", s.c_str());
}
