#include "game/animation.h"
#include "game/audio.h"
#include "game/playback_screen.h"
#include "game/prompt.h"
#include "game/scene_lifecycle.h"
#include "game/screen_operations.h"

void CreditsScene::onUpdate()
{
    PromptManager *prompt = func_0016e270();
    switch (phase) {
    case 0:
        if (func_00177124(7) == 0) {
            func_001c1794(prompt);
            phase = 1;
        }
        break;
    case 1: {
        int done = 0;
        if (func_0017710c(controls, 0) == 0) {
            done = 1;
            func_0017433c(0, (int)func_0017adb4() * 30);
        }
        if (elapsed > 0.0f) {
            elapsed -= func_00191134() * 0.001f;
            if (elapsed <= 0.0f) {
                elapsed = 0.0f;
                done = 1;
            }
        } else if (func_001c1924(prompt) != 0) {
            elapsed = 2.0f;
            func_0017433c(0, (int)func_0017adb4() * 90);
        }
        if (done != 0)
            phase = 2;
        break;
    }
    case 2:
        func_00181b58(10);
        index = 4;
        func_00181b68(7, 1, 1);
        func_00177b10(this, data_00218880);
        return;
    }
    func_001c1700(prompt);
    onFinish();
}
