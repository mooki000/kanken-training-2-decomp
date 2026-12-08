#ifndef GAME_DEFERRED_CALLBACK_H
#define GAME_DEFERRED_CALLBACK_H

#ifdef __cplusplus
/* [INFERENCE] Polymorphic 9-slot abstract scene root evidenced across base vtable
 * 0x002238cc and all 21 concrete derived scene vtables 0x00223518..0x00223934.
 * Slot 7 is __cxa_pure_virtual in base and VFE-null in all 21 scenes; never call it. */
class CallbackTarget {
public:
    virtual ~CallbackTarget() {}    /* slot[0] D1, slot[1] D0; ScreenResourceManager overrides D1 at 0x00174480 */
    virtual void onEnter() = 0;     /* slot[2] (+0x08) */
    virtual void onInit() = 0;      /* slot[3] (+0x0c) */
    virtual void onUpdate() = 0;    /* slot[4] (+0x10) */
    virtual void onExit() = 0;      /* slot[5] (+0x14) */
    virtual void onSubUpdate() = 0; /* slot[6] (+0x18) */
    virtual void slot07() = 0;      /* slot[7] (+0x1c) -- VFE-null in all 21 scenes */
    virtual void onFinish();        /* slot[8] (+0x20) -- undefined key fn on abstract root */
};
typedef void (CallbackTarget::*MemberCallback)();
struct DeferredMemberCallback {
    CallbackTarget *object;
    MemberCallback method;
};
extern "C" {
extern const MemberCallback data_00218490;
extern const MemberCallback data_00218498;
extern const MemberCallback data_002184a8;
extern const MemberCallback data_002185d0;
extern const MemberCallback data_00218610;
extern const MemberCallback data_002184b0;
extern const MemberCallback data_002184b8;
extern const MemberCallback data_002184c8;
extern const MemberCallback data_002184d8;
extern const MemberCallback data_00218628;
extern const MemberCallback data_00218640;
extern const MemberCallback data_00218658;
extern const MemberCallback data_00218660;
extern const MemberCallback data_00218668;
extern const MemberCallback data_00218670;
extern const MemberCallback data_00218678;
extern const MemberCallback data_00218680;
extern const MemberCallback data_00218690;
extern const MemberCallback data_002186f8;
extern const MemberCallback data_00218718;
extern const MemberCallback data_00218860;
extern const MemberCallback data_00218868;
extern const MemberCallback data_00218870;
extern const MemberCallback data_00218878;
extern const MemberCallback data_00218880;
extern const MemberCallback data_00218888;
extern const MemberCallback data_002188b8;
extern const MemberCallback data_002188d0;
extern const MemberCallback data_002188d8;
extern const MemberCallback data_00218950;
extern struct DeferredMemberCallback data_0023efb0;
extern void func_001b7dac(void);
extern void func_0015dec4(void (*callback)(void));
extern void func_00177b10(CallbackTarget *object, MemberCallback method);
}
#endif

#endif
