#include "game/notification.h"
#include "game/screen.h"

void func_00190e44(struct NotificationPayload *payload)
{
    int grade;
    int i, j;

    func_0019cecc(payload, sizeof(*payload));
    payload->storage.text[0x19] = 0x7141;
    payload->storage.fields.selection = 0;
    payload->storage.fields.mode = 2;
    payload->storage.text[0x18] = (short)-2;

    for (grade = 0; grade < 12; ++grade) {
        for (i = 0; i < 150; ++i) {
            payload->storage.selection.primary[grade][i].value = -1;
            payload->storage.selection.primary[grade][i].extra = -1;
        }
        for (i = 0; i < 50; ++i) {
            payload->storage.selection.secondary[grade][i].value = -1;
            payload->storage.selection.secondary[grade][i].extra = -1;
        }
        for (i = 0; i < 32; ++i) {
            for (j = 0; j < 20; ++j)
                payload->storage.selection.history[grade].lists[i][j] = -1;
        }
        payload->storage.fields.grade_summaries[grade].primary = -1;
        payload->storage.fields.grade_summaries[grade].secondary = -1;
        payload->storage.fields.tracks[grade].current = 0;
        for (i = 0; i < 10; ++i) {
            payload->storage.fields.tracks[grade].entries[i].status = 0;
            payload->storage.fields.tracks[grade].entries[i].kind = 0;
            payload->storage.fields.tracks[grade].entries[i].category = 0;
            payload->storage.fields.tracks[grade].entries[i].x = 0;
            payload->storage.fields.tracks[grade].entries[i].y = 0;
        }
        payload->storage.fields.channels[grade] = 0;
    }

    payload->storage.fields.courses[0].grade = 1;
    payload->storage.fields.courses[0].stage = 0;
    payload->storage.fields.courses[0].progress = 0;
    payload->storage.fields.courses[1].grade = 1;
    payload->storage.fields.courses[1].stage = 0;
    payload->storage.fields.courses[1].progress = 0;
}
