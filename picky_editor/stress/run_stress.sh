#!/bin/bash
# Stress test: model.cpp vs brute.cpp on many small random tests (uses gen/gen.cpp modes).
# usage: bash stress/run_stress.sh [iterations]   (run from the task directory)
set -e
N=${1:-3000}
D=$(mktemp -d)
g++ -O2 -std=gnu++17 -Igrader/cpp -o $D/model grader/cpp/grader.cpp solution/model.cpp
g++ -O2 -std=gnu++17 -Igrader/cpp -o $D/brute grader/cpp/grader.cpp solution/brute.cpp
g++ -O2 -std=gnu++17 -Igen -o $D/gen gen/gen.cpp
for i in $(seq 1 $N); do
	A=$((2 + i % 4)); TOT=$((1 + i % 120)); T=$((1 + i % 5)); [ $T -gt $TOT ] && T=$TOT
	case $((i % 5)) in
		0) args="rand $TOT $T $A $((i % 50))";;
		1) args="walk $TOT $T $A $((i % 30)) $((i % 70)) 1";;
		2) args="saw $TOT $T $A 20 15 $((i % 60))";;
		3) args="word $TOT $T $((i % 2)) $((i % 20)) $((i % 60)) 1";;
		4) args="rep $TOT $T $A 3 40";;
	esac
	$D/gen $args s$i > $D/t.in
	$D/model < $D/t.in > $D/a.out
	$D/brute < $D/t.in > $D/b.out
	if ! cmp -s $D/a.out $D/b.out; then echo "MISMATCH on: gen $args s$i"; cat $D/t.in; exit 1; fi
done
echo "all $N stress tests passed"
rm -rf $D
