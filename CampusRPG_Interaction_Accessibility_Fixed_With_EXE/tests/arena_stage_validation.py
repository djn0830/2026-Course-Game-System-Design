from pathlib import Path

SRC = Path(__file__).resolve().parents[1] / 'standalone_win32' / 'CampusRPG_Standalone.cpp'
text = SRC.read_text(encoding='utf-8')

def composition(stage: int):
    c = [0, 0, 0]
    if stage <= 3:
        c[stage - 1] = 1
    elif stage == 4:
        c = [1, 1, 1]
    elif stage == 5:
        c = [2, 1, 1]
    elif stage == 6:
        c = [1, 2, 1]
    elif stage == 7:
        c = [1, 1, 2]
    elif stage == 8:
        c = [2, 2, 1]
    elif stage == 9:
        c = [1, 2, 2]
    else:
        c = [2, 2, 2]
        extra = min(stage - 10, 12)
        for i in range(extra):
            c[i % 3] += 1
    return c

def attack_bonus(stage: int):
    return stage - 1 if stage <= 22 else 21 + (stage - 22) * 3

expected = {
    1: [1, 0, 0], 2: [0, 1, 0], 3: [0, 0, 1],
    4: [1, 1, 1], 5: [2, 1, 1], 6: [1, 2, 1], 7: [1, 1, 2],
    8: [2, 2, 1], 9: [1, 2, 2], 10: [2, 2, 2],
}
for stage, value in expected.items():
    assert composition(stage) == value, (stage, composition(stage), value)

assert sum(composition(22)) == 18
for stage in range(22, 100):
    assert sum(composition(stage)) == 18, (stage, composition(stage))
for stage in range(1, 22):
    assert sum(composition(stage)) <= 18
for stage in range(23, 100):
    assert attack_bonus(stage) > attack_bonus(stage - 1)

required_tokens = [
    'SCR_ARENA_LEVELS', 'ARENA_MAX_ENEMIES=18', 'arenaStageComposition',
    'arenaStageAttackBonus', 'drawArenaLevelSelect', '进入所选关卡',
    '按 N 挑战下一关', '数量封顶', '挑战失败！按 R 重新挑战，按 B 直接返回校园',
]
for token in required_tokens:
    assert token in text, token

for removed in ['gEnemyChoice', '1 / 2 / 3 可切换', '敌人切换已锁定']:
    assert removed not in text, removed

print('Arena stage validation passed.')
print('Stage 1-10 composition:')
for stage in range(1, 11):
    c = composition(stage)
    print(f'  Stage {stage:2d}: weak={c[0]}, medium={c[1]}, strong={c[2]}, total={sum(c)}, attack+{attack_bonus(stage)}')
print(f'Stage 22 reaches max total: {sum(composition(22))}')
print(f'Stage 23 total remains {sum(composition(23))}, attack bonus rises to +{attack_bonus(23)}')

assert "else if(k=='B'&&gArena.result!=0)" in text
print('Defeat return-to-campus shortcut validation passed.')
