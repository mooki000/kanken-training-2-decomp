#ifndef ENGINE_SCENE_H
#define ENGINE_SCENE_H

/* [INFERENCE] Semantic declarations for the 21-scene dispatcher and callback
 * table at g_scene_callback_table (0x23eec0). Stable identities remain their
 * addresses in config/names.json; matching credit lives in config/matches.json. */

enum SceneId {
    SCENE_00 = 0,
    SCENE_01 = 1,
    SCENE_02 = 2,
    SCENE_03 = 3,
    SCENE_04 = 4,
    SCENE_05 = 5,
    SCENE_06 = 6,
    SCENE_07 = 7,
    SCENE_08 = 8,
    SCENE_09 = 9,
    SCENE_10 = 10,
    SCENE_11 = 11,
    SCENE_12 = 12,
    SCENE_13 = 13,
    SCENE_14 = 14,
    SCENE_15 = 15,
    SCENE_16 = 16,
    SCENE_17 = 17,
    SCENE_18 = 18,
    SCENE_19 = 19,
    SCENE_20 = 20,
    SCENE_COUNT = 21
};

#ifdef __cplusplus
extern "C" {
#endif

void Scene_Select(int index);
void Scene_ClearDisplayLayers(void);
void Scene_ResetDisplayLayers(void);
void Scene_SetScreenSelection(unsigned short screen);

void SceneDispatch_EnterScene00(void);
void SceneDispatch_EnterScene01(void);
void SceneDispatch_EnterScene02(void);
void SceneDispatch_EnterScene03(void);
void SceneDispatch_EnterScene04(void);
void SceneDispatch_EnterScene05(void);
void SceneDispatch_EnterScene06(void);
void SceneDispatch_EnterScene07(void);
void SceneDispatch_EnterScene08(void);
void SceneDispatch_EnterScene09(void);
void SceneDispatch_EnterScene10(void);
void SceneDispatch_EnterScene11(void);
void SceneDispatch_EnterScene12(void);
void SceneDispatch_EnterScene13(void);
void SceneDispatch_EnterScene14(void);
void SceneDispatch_EnterScene15(void);
void SceneDispatch_EnterScene16(void);
void SceneDispatch_EnterScene17(void);
void SceneDispatch_EnterScene18(void);
void SceneDispatch_EnterScene19(void);
void SceneDispatch_EnterScene20(void);

void SceneDispatch_ExitScene00(void);
void SceneDispatch_ExitScene01(void);
void SceneDispatch_ExitScene02(void);
void SceneDispatch_ExitScene03(void);
void SceneDispatch_ExitScene04(void);
void SceneDispatch_ExitScene05(void);
void SceneDispatch_ExitScene06(void);
void SceneDispatch_ExitScene07(void);
void SceneDispatch_ExitScene08(void);
void SceneDispatch_ExitScene09(void);
void SceneDispatch_ExitScene10(void);
void SceneDispatch_ExitScene11(void);
void SceneDispatch_ExitScene12(void);
void SceneDispatch_ExitScene13(void);
void SceneDispatch_ExitScene14(void);
void SceneDispatch_ExitScene15(void);
void SceneDispatch_ExitScene16(void);
void SceneDispatch_ExitScene17(void);
void SceneDispatch_ExitScene18(void);
void SceneDispatch_ExitScene19(void);
void SceneDispatch_ExitScene20(void);

#ifdef __cplusplus
}
#endif

#endif
