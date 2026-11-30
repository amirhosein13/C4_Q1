// Deterministic incremental square-suffix detector used by generators.
#include <bits/stdc++.h>
struct SqStack {
	typedef unsigned long long u64;
	static const u64 M = (1ULL << 61) - 1;
	static u64 mul(u64 a, u64 b) { __uint128_t c = (__uint128_t)a * b; u64 r = (u64)(c >> 61) + (u64)(c & M); return r >= M ? r - M : r; }
	u64 B = 1000003ULL * 7919ULL + 12345;
	std::vector<u64> H{0}, P{1};
	std::vector<std::unordered_map<u64, std::vector<int>>> mp = std::vector<std::unordered_map<u64, std::vector<int>>>(20);
	std::string s;
	int size() const { return (int)s.size(); }
	u64 get(int l, int r) { u64 x = H[r] + M - mul(H[l - 1], P[r - l + 1]); return x >= M ? x - M : x; }
	// all half-lengths L such that s+c ends with a square of half-length L
	std::vector<int> probe(char c) {
		int t = size() + 1;
		H.push_back(0); { u64 h = mul(H[t - 1], B) + (c - 'a' + 1); if (h >= M) h -= M; H[t] = h; }
		while ((int)P.size() <= t) P.push_back(mul(P.back(), B));
		std::vector<int> res;
		for (int k = 0; (2 << k) <= t; k++) {
			int d = 1 << k; u64 h = get(t - d + 1, t);
			auto it = mp[k].find(h); if (it == mp[k].end() || it->second.empty()) continue;
			int p = it->second.back(), L = t - p;
			if (L <= d) { res.push_back(L); continue; }
			if (L < 2 * d && 2 * L <= t && get(t - 2 * L + 1, t - L) == get(t - L + 1, t)) res.push_back(L);
		}
		H.pop_back();
		std::sort(res.begin(), res.end()); res.erase(std::unique(res.begin(), res.end()), res.end());
		return res;
	}
	void push(char c) { // assumes accepted
		int t = size() + 1; s += c;
		H.push_back(0); { u64 h = mul(H[t - 1], B) + (c - 'a' + 1); if (h >= M) h -= M; H[t] = h; }
		while ((int)P.size() <= t) P.push_back(mul(P.back(), B));
		for (int k = 0; k < 20 && (1 << k) <= t; k++) mp[k][get(t - (1 << k) + 1, t)].push_back(t);
	}
	void pop() {
		int t = size();
		for (int k = 0; k < 20 && (1 << k) <= t; k++) { auto &v = mp[k][get(t - (1 << k) + 1, t)]; v.pop_back(); }
		s.pop_back(); H.pop_back();
	}
	bool tryAppend(char c) { if (!probe(c).empty()) return false; push(c); return true; }
	void op(char c) { if (c == '-') { if (size()) pop(); } else tryAppend(c); }
	void clear() { while (size()) pop(); }
};
