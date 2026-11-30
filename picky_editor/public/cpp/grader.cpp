#include "editor.h"
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

static char buf[1 << 16];

int main() {
	int T;
	if (scanf("%d", &T) != 1) return 1;
	std::vector<std::string> ops(T);
	for (int i = 0; i < T; i++) {
		static std::vector<char> line;
		int c = getchar();
		while (c == ' ' || c == '\n' || c == '\r') c = getchar();
		line.clear();
		while (c != EOF && c != '\n' && c != '\r' && c != ' ') { line.push_back((char)c); c = getchar(); }
		ops[i].assign(line.begin(), line.end());
	}
	fclose(stdin);
	std::vector<std::string> res(T);
	for (int i = 0; i < T; i++) {
		res[i] = final_string(ops[i]);
		std::string().swap(ops[i]);
	}
	setvbuf(stdout, buf, _IOFBF, sizeof buf);
	for (int i = 0; i < T; i++) {
		if (res[i].empty()) puts("-");
		else puts(res[i].c_str());
	}
	fclose(stdout);
	return 0;
}
