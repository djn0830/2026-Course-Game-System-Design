CREATE TABLE player(
    id INTEGER PRIMARY KEY CHECK(id=1),
    name TEXT NOT NULL,
    level INTEGER NOT NULL,
    hp INTEGER NOT NULL,
    max_hp INTEGER NOT NULL,
    exp INTEGER NOT NULL,
    gold INTEGER NOT NULL,
    attack INTEGER NOT NULL,
    defense INTEGER NOT NULL,
    wins INTEGER NOT NULL,
    score INTEGER NOT NULL,
    updated_at INTEGER NOT NULL
);

CREATE TABLE inventory(
    item_id INTEGER PRIMARY KEY,
    type INTEGER NOT NULL,
    name TEXT NOT NULL,
    price INTEGER NOT NULL,
    count INTEGER NOT NULL,
    p1 INTEGER NOT NULL,
    p2 INTEGER NOT NULL
);

CREATE TABLE quests(
    id INTEGER PRIMARY KEY,
    name TEXT NOT NULL,
    description TEXT NOT NULL,
    target TEXT NOT NULL,
    target_count INTEGER NOT NULL,
    progress INTEGER NOT NULL,
    exp_reward INTEGER NOT NULL,
    gold_reward INTEGER NOT NULL,
    state INTEGER NOT NULL
);

CREATE TABLE battle_history(
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    enemy_name TEXT NOT NULL,
    result TEXT NOT NULL,
    turns INTEGER NOT NULL,
    hp_left INTEGER NOT NULL,
    exp_gained INTEGER NOT NULL,
    gold_gained INTEGER NOT NULL,
    ts INTEGER NOT NULL
);

CREATE TABLE stat_history(
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    level INTEGER NOT NULL,
    hp INTEGER NOT NULL,
    gold INTEGER NOT NULL,
    exp INTEGER NOT NULL,
    ts INTEGER NOT NULL
);
