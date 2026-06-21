import unreal


MAP_PATH = "/Game/FirstPerson/Lvl_FirstPerson"


unreal.EditorLoadingAndSavingUtils.load_map(MAP_PATH)
world = unreal.EditorLevelLibrary.get_editor_world()
settings = world.get_world_settings()
game_mode = settings.get_editor_property("default_game_mode")
unreal.log(f"CHECK_LEVEL_GAMEMODE={game_mode.get_path_name() if game_mode else 'None'}")
