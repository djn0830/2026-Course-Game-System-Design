from pathlib import Path

src = Path(__file__).resolve().parents[1] / "standalone_win32" / "CampusRPG_Standalone.cpp"
text = src.read_text(encoding="utf-8")

required = {
    "camera_follow": "cameraXFor",
    "large_campus_world": "MAP_WORLD_W=2600",
    "large_dorm_world": "DORM_WORLD_W=2000",
    "large_library_world": "LIB_WORLD_W=2400",
    "endless_task_counter": "interiorDoneCount",
    "twenty_task_cycle": "TASKS_PER_SCENE=20",
    "unique_task_catalog": "kTaskTitles[2][TASKS_PER_SCENE]",
    "npc_dialogue_system": "drawDialogueOverlay",
    "npc_interaction": "按 E 对话",
    "task_drop_to_warehouse": "gPlayer.loot[drop]+=qty",
    "warehouse_page": "SCR_WAREHOUSE",
    "warehouse_value": "warehouseTotalValue",
    "shop_sell_loot": "一键出售全部掉落物",
    "drag_task": "拖拽整理",
    "sequence_task": "顺序操作",
    "timing_task": "节奏挑战",
    "kill_exp_popup": "EXP +",
    "advanced_road_network": "drawRoadWorld",
    "advanced_building_model": "2.5D facade depth",
    "ranged_projectile": "spawnEnemyProjectile",
    "charge_attack": "e.aiState==2",
    "enemy_follow": "moveEnemyToward",
    "double_buffer": "CreateCompatibleBitmap",
    "background_music": "bgm.wav",
    "failure_exp_penalty": "挑战失败：扣除 ",
    "task_mistake_exp_penalty": "放错位置：扣除 ",
    "growth_curve_decline": "等级成长曲线（含失败回落）",
    "system_task_auto_refresh": "本轮系统任务完成！下一轮已自动刷新",
    "rising_level_requirement": "3+c*2",
    "task_guide_cursor": "drawTaskGuideOverlay",
    "task_guide_breadcrumbs": "drawGuideBreadcrumbs",
    "task_guide_distance": "任务导航光标",
    "map_chests": "kChests[12]",
    "chest_auto_pickup": "checkChestPickup",
    "chest_persistent_state": "chestMask[4]",
    "monster_random_gold_drop": "随机掉落金币 +",
    "monster_random_equipment_drop": "随机掉落强化装备 +1",
    "hero_unique_skills": "kHeroSkillNames[3][3]",
    "mech_shield": "能量护盾开启：短时间减伤 55%",
    "npc_frame_count_fix": "kNpcIdleFrameCount[3]",
    "character_select_skill_intro": "kHeroSkillDesc[3][3]",
}

missing = [name for name, token in required.items() if token not in text]
if missing:
    raise SystemExit("Missing features: " + ", ".join(missing))

print("All static feature checks passed.")

if "drawNpcCharacterFallback" in text:
    raise SystemExit("Old NPC fallback drawing was not removed")
