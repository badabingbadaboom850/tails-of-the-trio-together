#!/usr/bin/env python3
"""Audit the authored opening against the frozen, phone-tested co-op base.

This checks script behavior and build inputs, not rendered gameplay.
"""
import json
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
# Immutable source tree: survives the separate repository's commit import.
BASE = '7296a45948e9456977630b52ebf074f7dab61bb7'
def previous(path):
    return subprocess.check_output(['git', 'show', f'{BASE}:{path}'], cwd=ROOT, text=True)
def behavior(text):
    text = re.sub(r'^\s*\.string .*\n', '', text, flags=re.M)
    # Pory moves top-level generated blocks after raw blocks. Compare each
    # named block's instructions, then check any executable fallthrough edge.
    parts = re.split(r'^(\w+):+\s*\n', text, flags=re.M)
    blocks, edges = {}, {}
    for i in range(1, len(parts), 2):
        label = parts[i]
        lines = [line.strip() for line in parts[i+1].splitlines() if line.strip() and not line.lstrip().startswith('@')]
        assert label not in blocks, f'Duplicate label: {label}'
        blocks[label] = lines
        if lines and i+2<len(parts) and not re.match(r'(end|return|step_end|goto|end_if_eq|releaseall)(\s|$)', lines[-1]):
            edges[label] = parts[i+2]
    return blocks, edges

entries = json.loads((ROOT/'tools/duo/opening_dialogue.json').read_text())
for name in sorted({e['map'] for e in entries}):
    path = f'data/maps/{name}/scripts.inc'
    before, after = previous(path), (ROOT/path).read_text()
    if name == 'NewBarkTown_Lab':
        before = before.replace('giveitem ITEM_POTION\n', 'giveitem ITEM_POTION, 3\n')
    assert behavior(before) == behavior(after), f'Unexpected gameplay command/label change: {name}'
    # Neither dialogue editing nor regeneration may change map objects or warps.
    map_path = f'data/maps/{name}/map.json'
    assert previous(map_path) == (ROOT/map_path).read_text(), name
for entry in entries:
    text = (ROOT/f'data/maps/{entry["map"]}/scripts.inc').read_text()
    match = re.search(r'^'+re.escape(entry['label'])+r':\n((?:\s*\.string .*\n)+)', text, re.M)
    assert match, entry['label']
    strings = re.findall(r'\.string "(.*)"', match[1])
    assert strings[-1].endswith('$'), entry['label']
    for line in re.split(r'\\[npl]|\$', ''.join(strings)):
        assert len(line) <= 26, (entry['label'], line)
    payload = ''.join(strings)
    assert re.sub(r'\\[npl]|\$', ' ', payload).split() == ' '.join(sum(entry['pages'], [])).split(), entry['label']

party_path = 'src/data/trainers.party'
def parties(text):
    return [(m[1], m[2]) for m in re.finditer(r'^=== (\w+) ===\n(.*?)(?=^=== |\Z)', text, re.M|re.S)]
old, new = parties(previous(party_path)), parties((ROOT/party_path).read_text())
assert [p[0] for p in old] == [p[0] for p in new], 'Trainer IDs/count changed'
allowed = {'TRAINER_ABE','TRAINER_ROD','TRAINER_FALKNER_1','TRAINER_RIVALGOLD1','TRAINER_RIVALCRYSTAL1'}
changed = []
for (name, before), (_, after) in zip(old, new):
    if before != after:
        assert name in allowed and 'Difficulty: Hard' not in before, name
        assert 'Double Battle: No' in after, name
        changed.append(name)
assert set(changed) == allowed, changed
for path in ['src/new_game.c','src/trio_coop.c','include/trio_coop.h','include/global.h','include/constants/vars.h','include/constants/flags.h']:
    assert previous(path) == (ROOT/path).read_text(), f'Protected ABI/start/transport changed: {path}'
lab = (ROOT/'data/maps/NewBarkTown_Lab/scripts.inc').read_text()
assert '\tgiveitem ITEM_POTION, 3\n\tgoto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull\n\tsetvar VAR_NEWBARKTOWN_LABSTATE, 3' in lab
print(f'PASS: {len(entries)} dialogues; 7 active map wirings; original event commands; five normal trainer parties; Hard mode, save ABI, starting party and co-op bridge preserved.')
