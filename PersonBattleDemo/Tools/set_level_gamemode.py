import unreal


MAP_PATH = "/Game/FirstPerson/Lvl_FirstPerson"
GAME_MODE_PATH = "/Script/PersonBattleDemo.PBDGameMode"


unreal.EditorLoadingAndSavingUtils.load_map(MAP_PATH)
world = unreal.EditorLevelLibrary.get_editor_world()
settings = world.get_world_settings()
game_mode_class = unreal.load_class(None, GAME_MODE_PATH)

if game_mode_class is None:
    raise RuntimeError(f"Could not load {GAME_MODE_PATH}")

settings.set_editor_property("default_game_mode", game_mode_class)
unreal.EditorLoadingAndSavingUtils.save_current_level()
unreal.log(f"Set {MAP_PATH} WorldSettings.default_game_mode to {GAME_MODE_PATH}")
