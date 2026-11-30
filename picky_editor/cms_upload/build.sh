#!/bin/bash
# Rebuilds the CMS admin-panel package from the TPS task (run after `tps gen`).
# usage (from the task directory): bash cms_upload/build.sh
set -e
cd "$(dirname "$0")/.."
C=cms_upload
bash statement/build_pdf.sh > /dev/null
cp statement/statement-en.pdf $C/statement.pdf
cp statement/statement-fa.pdf $C/statement-fa.pdf
rm -f $C/tests.zip && (cd tests && zip -q -X ../$C/tests.zip *.in *.out)
mkdir -p $C/managers && cp grader/cpp/grader.cpp grader/cpp/editor.h $C/managers/
rm -rf $C/attachments && mkdir -p $C/attachments
D=$(mktemp -d) && mkdir -p $D/editor/examples
cp public/cpp/editor.h public/cpp/grader.cpp public/cpp/editor.cpp public/cpp/compile_cpp.sh public/cpp/run_cpp.sh $D/editor/
cp public/examples/01.in $D/editor/examples/01.in && cp public/examples/01.out $D/editor/examples/01.out
chmod +x $D/editor/*.sh
(cd $D && zip -q -r -X editor.zip editor) && mv $D/editor.zip $C/attachments/ && rm -rf $D
cp public/examples/01.in $C/attachments/sample-01.in && cp public/examples/01.out $C/attachments/sample-01.out
python3 $C/verify_score_type.py
# optional checker (not needed: white diff is enough). Static binary for the CMS server.
mkdir -p $C/optional_checker && cp checker/checker.cpp checker/testlib.h $C/optional_checker/
g++ -O2 -static -std=gnu++17 -o $C/optional_checker/checker checker/checker.cpp && chmod +x $C/optional_checker/checker
