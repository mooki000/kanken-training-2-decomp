#include "game/category_progress.h"
#include "game/notification.h"

/* [INFERENCE] Same storage and grade-row access as study_result_flags_store.c.
 * OUTPUT-SHAPING: keeping both accessors and the all-grades helper separate
 * preserves the lifetimes of the two masks and the grade cursor. */
static struct SavedNotification *result_storage(void)
{
    return &bss_00280af0;
}

static const unsigned char *grade_result_flags(int grade)
{
    return result_storage()->payload.storage.fields.result_flags[grade];
}

/* Two results per byte. The same bit can contribute once in each nibble. */
static int count_grade(int grade, int mask)
{
    const unsigned char *row = grade_result_flags(grade);
    int count = 0;
    int i;
    int upper = mask << 4;
    for (i = 0; i < 0x640; ++i) {
        if (row[i] & upper)
            ++count;
        if (row[i] & mask)
            ++count;
    }
    return count;
}

static int count_all_grades(void)
{
    int total = 0;
    int grade;
    for (grade = 0; grade < 12; ++grade)
        total += count_grade(grade, 1);
    return total;
}

/* The Record scene supplies -1 at all three sites. The argument is ignored;
 * no grade filter is applied here. */
int func_00166778(int category)
{
    return count_all_grades();
}
