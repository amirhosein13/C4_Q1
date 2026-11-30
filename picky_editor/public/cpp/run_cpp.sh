#!/bin/bash
# usage: ./run_cpp.sh < examples/01.in

problem="editor"
memory=262144  # 256 MiB
stack_size=262144  # 256 MiB

ulimit -v "${memory}"
ulimit -s "${stack_size}"
"./${problem}"
