#include "testlib.h"
#include "sq.h"
using namespace std;
// Anti-hash tests. Every produced case is a string W = P1 Z P2 Z (or P1 P2) that is truly square-free,
// so every letter is kept; but P1 != P2 have equal polynomial hashes for a weak hash, so a solution
// using that hash wrongly rejects the last letter.
//   gen_antihash tm <cases> <withZ>     P1-P2 = x^64 * prod_{j<10} (1 - x^{2^j}): collides mod 2^64 for every base
//   gen_antihash prime <all|small>     birthday collisions for fixed (mod, base), both hash directions
typedef unsigned long long u64;
bool sqfree(const string &w) { SqStack s; for (char c : w) if (!s.tryAppend(c)) return false; return true; }
string randSqfree(int len, int lo, int hi) {
	for (;;) { SqStack s; string w; int fails = 0;
		while ((int)w.size() < len && fails < 1000) { char c = 'a' + rnd.next(lo, hi); if (s.tryAppend(c)) w += c; else fails++; }
		if ((int)w.size() == len) return w; }
}
string buildZ(const string &P1, const string &P2, int len) {
	for (;;) {
		SqStack a, b; for (char c : P1) a.push(c); for (char c : P2) b.push(c);
		string Z; int fails = 0;
		while ((int)Z.size() < len && fails < 2000) {
			char c = 'a' + rnd.next(26);
			if (a.probe(c).empty() && b.probe(c).empty()) { a.push(c); b.push(c); Z += c; } else fails++;
		}
		if ((int)Z.size() == len && sqfree(P1 + Z + P2 + Z)) return Z;
	}
}
string tmCase(bool withZ) {
	const int PAD = 64, LV = 10, CORE = 1 << LV, LEN = CORE + 2 * PAD;
	vector<int> d(LEN, 0);
	for (int i = 0; i < CORE; i++) d[PAD + i] = (__builtin_popcount(i) & 1) ? -1 : 1;
	for (;;) {
		SqStack a, b; string P1, P2; bool ok = true;
		for (int i = 0; i < LEN && ok; i++) {
			vector<int> cand(26); iota(cand.begin(), cand.end(), 0); shuffle(cand.begin(), cand.end());
			ok = false;
			for (int c : cand) {
				int c2 = c - d[i]; if (c2 < 0 || c2 >= 26) continue;
				if (a.probe('a' + c).empty() && b.probe('a' + c2).empty()) { a.push('a' + c); b.push('a' + c2); P1 += char('a' + c); P2 += char('a' + c2); ok = true; break; }
			}
		}
		if (!ok) continue;
		string W;
		if (withZ) { string Z = buildZ(P1, P2, 2 * CORE); W = P1 + Z + P2 + Z; }
		else { W = P1 + P2; if (!sqfree(W)) continue; }
		// self-check: the two halves really collide modulo 2^64 for several bases
		size_t h = W.size() / 2;
		for (u64 B : {131ULL, 13331ULL, 0x9E3779B97F4A7C15ULL, 1000000ULL, 256ULL}) {
			u64 x = 0, y = 0, xr = 0, yr = 0, pw = 1;
			for (size_t i = 0; i < h; i++) { x = x * B + W[i]; y = y * B + W[h + i]; xr += W[i] * pw; yr += W[h + i] * pw; pw *= B; }
			ensuref(x == y && xr == yr, "tm collision self-check failed");
		}
		ensuref(W.substr(0, h) != W.substr(h), "halves equal");
		return W;
	}
}
u64 hsh(const string &s, u64 B, u64 M, int dir) {
	u64 h = 0, pw = 1;
	if (dir == 0) for (char c : s) h = (h * B + (c - 'a' + 1)) % M;
	else for (char c : s) { h = (h + (c - 'a' + 1) * pw) % M; pw = pw * B % M; }
	return h;
}
string primeCase(u64 M, u64 B, int dir) {
	const int LEN = 10, ZL = 16;
	for (;;) {
		unordered_map<u64, string> seen; string P1, P2;
		while (P1.empty()) {
			string p = randSqfree(LEN, 13, 25); u64 h = hsh(p, B, M, dir);
			auto it = seen.find(h);
			if (it != seen.end() && it->second != p) { P1 = it->second; P2 = p; }
			else seen[h] = p;
		}
		string Z = buildZ(P1, P2, ZL), W = P1 + Z + P2 + Z;
		ensuref(hsh(P1 + Z, B, M, dir) == hsh(P2 + Z, B, M, dir), "prime collision self-check failed");
		return W;
	}
}
int main(int argc, char* argv[]) {
	registerGen(argc, argv, 1);
	string mode = argv[1]; vector<string> cases;
	if (mode == "tm") {
		int k = atoi(argv[2]); bool z = atoi(argv[3]);
		for (int i = 0; i < k; i++) cases.push_back(tmCase(z));
	} else if (mode == "prime") {
		vector<u64> mods = {1000000007, 1000000009, 998244353, 2147483647, 19260817};
		vector<u64> bases = {29, 31, 37, 131, 137, 233, 10007, 13331};
		if (string(argv[2]) == "small") {
			cases.push_back(primeCase(1000000007, 131, 0)); cases.push_back(primeCase(1000000007, 131, 1));
			cases.push_back(primeCase(1000000007, 31, 0)); cases.push_back(primeCase(998244353, 131, 0));
			cases.push_back(primeCase(1000000009, 131, 0));
		} else for (u64 M : mods) for (u64 B : bases) for (int dir = 0; dir < 2; dir++) cases.push_back(primeCase(M, B, dir));
		shuffle(cases.begin(), cases.end());
	} else quitf(_fail, "unknown mode");
	printf("%d\n", (int)cases.size());
	for (auto &s : cases) printf("%s\n", s.c_str());
}
