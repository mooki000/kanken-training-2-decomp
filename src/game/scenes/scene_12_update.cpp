#include "game/controller.h"

void QuestionChoiceScene::onUpdate()
{
    onSubUpdate();
    func_0017457c(controls);
    func_0015fc3c(this);
    if (indicators && animation)
        func_0017a164(indicators, func_0017a210(animation));
    /* [INFERENCE] callee identity: inlined by armlink. */
    func_001acc18(transient);
    onFinish();
}
