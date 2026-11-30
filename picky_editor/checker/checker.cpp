#include "testlib.h"
#include <string>
using namespace std;
// Whitespace-insensitive token comparison (equivalent to CMS "white diff").
// CMS manager protocol: checker <input> <correct_output> <contestant_output>; score -> stdout, message -> stderr.
int main(int argc, char* argv[]) {
	registerChecker("editor", argc, argv);
	int k = 0;
	while (!ans.seekEof()) {
		string a = ans.readToken();
		k++;
		if (ouf.seekEof()) quitf(_wa, "line %d: expected '%s', found end of file", k, compress(a).c_str());
		string o = ouf.readToken();
		if (a != o) quitf(_wa, "line %d: expected '%s', found '%s'", k, compress(a).c_str(), compress(o).c_str());
	}
	if (!ouf.seekEof()) quitf(_wa, "extra output after %d lines", k);
	quitf(_ok, "%d lines", k);
}
