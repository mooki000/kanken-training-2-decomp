#include "game/audio.h"
#include "game/controller_transitions.h"
#include "game/playback_screen.h"
#include "game/prompt.h"
#include "game/scene_lifecycle.h"
#include "game/screen_operations.h"

void CreditsScene::onInit()
{
    if (func_0019efd0() != 0)
        return;
    func_00176d98();
    phase = 0;
    elapsed = 0.0f;
    previous_phase = -1;
    if (buttons)
        func_00176b24(buttons);
    if (navigation)
        func_0017697c(navigation);
    if (controls) {
        func_001e9944(controls);
        func_00179600(controls, 0, 1);
    }
    PromptManager *prompt = func_0016e270();
    func_001c1668(prompt);
    func_001c17e4(prompt, 1);
    func_0017abf8(0, 0x01000006);
    func_00181b68(7, 0, 1);
    func_00177b10(this, data_00218878);
    func_00175848();
}
