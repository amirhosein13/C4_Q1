#!/usr/bin/env python3
"""Checks that every GroupMin regex in score_type.txt selects exactly the tests of its subtask.
usage (from the task directory): python3 cms_upload/verify_score_type.py
Uses tests/mapping (written by `tps gen`) as ground truth and the file names inside cms_upload/tests.zip."""
import json, re, sys, zipfile, os
base = os.path.dirname(os.path.abspath(__file__))
task = os.path.dirname(base)
params = json.load(open(os.path.join(base, 'score_type.txt')))
subtasks = json.load(open(os.path.join(task, 'subtasks.json')))['subtasks']
order = sorted(subtasks, key=lambda s: subtasks[s]['index'])
names = zipfile.ZipFile(os.path.join(base, 'tests.zip')).namelist()
ins = sorted(n[:-3] for n in names if n.endswith('.in'))
outs = sorted(n[:-4] for n in names if n.endswith('.out'))
ok = True
if ins != outs or len(names) != 2 * len(ins) or any('/' in n for n in names):
    print('tests.zip: inputs/outputs do not pair up or zip is not flat'); ok = False
mapping = {}
for line in open(os.path.join(task, 'tests', 'mapping')):
    st, t = line.split(); mapping.setdefault(st, set()).add(t)
if len(params) != len(order):
    print('number of groups differs from subtasks.json'); ok = False
for (score, rx), st in zip(params, order):
    want = mapping.get(st, set())
    got_match = {c for c in ins if re.match(rx, c)}
    got_full = {c for c in ins if re.fullmatch(rx, c)}
    good = got_match == want and got_full == want and score == subtasks[st]['score']
    print('%-9s score %3d  regex %-34s tests %3d  %s' % (st, score, rx, len(want), 'OK' if good else 'MISMATCH'))
    if not good:
        ok = False
        print('   missing:', sorted(want - got_match), ' extra:', sorted(got_match - want))
total = sum(p[0] for p in params)
print('total score =', total, '| codenames in zip =', len(ins))
if total != 100: ok = False
print('ALL OK' if ok else 'FAILED'); sys.exit(0 if ok else 1)
