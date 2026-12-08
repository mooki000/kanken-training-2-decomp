"""V21: frame-proven indirect tail calls and extended switch indexes in R1's call-context CFG.

Compiler-free. Every word below is an independently written A32 encoding, not original-image bytes.
"""
import struct
import sys
import unittest
from pathlib import Path
from types import SimpleNamespace

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import inplace  # noqa: E402
from tests import test_inplace as base  # noqa: E402  (module import: its TestCases are not re-collected)
from tests.elf_fixture import serialize_object  # noqa: E402

MODEL = "armlink5-inline-branchnop-v21"
PREVIOUS = "armlink5-inline-branchnop-v20"
BASE = base.BASE
R0, R1 = inplace.cs_arm.ARM_REG_R0, inplace.cs_arm.ARM_REG_R1

PUSH_R4_LR, POP_R4_LR, VPUSH_D8, VPOP_D8 = 0xE92D4010, 0xE8BD4010, 0xED2D8B02, 0xECBD8B02
SUB_SP_8, ADD_SP_8, MOV_R4_R0, MOV_R0_R4 = 0xE24DD008, 0xE28DD008, 0xE1A04000, 0xE1A00004
MOV_R1_7, STORE = 0xE3A01007, 0xE5801018  # STORE: str r1, [r0, #0x18], the removed setter's instruction
LOAD_VTABLE, LOAD_SLOT = 0xE5940000, 0xE5901020  # ldr r0, [r4]; ldr r1, [r0, #0x20]
VADD_S16 = 0xEE388A00  # vadd.f32 s16, s16, s0: writes callee-saved d8
BX_R1, BX_LR, BL = 0xE12FFF11, 0xE12FFF1E, 0xEB000020
SXTH_R5_R0 = 0xE6BF5070


def tail_call_words(**replace):
    """A virtual-tail-call epilogue armcc emits: frame, the removed setter at +0x14, `pop; bx r1`."""
    words = {"push": PUSH_R4_LR, "keep": MOV_R4_R0, "vpush": VPUSH_D8, "locals": SUB_SP_8, "setup": MOV_R1_7,
             "site": STORE, "vfp": VADD_S16, "spill": 0xE58D4004, "vtable": LOAD_VTABLE, "slot": LOAD_SLOT,
             "this": MOV_R0_R4, "unlocal": ADD_SP_8, "vpop": VPOP_D8, "pop": POP_R4_LR, "exit": BX_R1}
    words.update(replace)
    return [word for word in words.values() if word is not None]


SITE = 0x14


def decode(words):
    return {BASE + 4 * index: next(inplace._ARM.disasm(struct.pack("<I", word), BASE + 4 * index, 1))
            for index, word in enumerate(words)}


def context(words, site=SITE, arguments=None, model=MODEL, entries=None):
    policy = inplace.linker_model(model)
    return inplace.arm_call_abi_context(
        decode(words), BASE + site, {R0, R1} if arguments is None else arguments, inplace.cs_arm.ARM_CC_AL,
        entries, None, {}, bounded_switches=policy.bounded_switches,
        indirect_tail_calls=policy.indirect_tail_calls, switch_index_extensions=policy.switch_index_extensions)


def parsed(obj, name="caller.o"):
    """A real ELF REL round trip, so v15+ direct-object provenance and v18+ group census exist."""
    return inplace.ObjectFile(Path(name), data=serialize_object(obj), input_kind="object")


class V21RegistrationTest(unittest.TestCase):
    def test_v21_is_v20_plus_exactly_the_two_rules(self):
        previous, selected = inplace.linker_model(PREVIOUS), inplace.linker_model(MODEL)
        for key, value in vars(previous).items():
            if key not in ("name", "indirect_tail_calls", "switch_index_extensions"):
                self.assertEqual(getattr(selected, key), value, key)
        self.assertTrue(selected.indirect_tail_calls and selected.switch_index_extensions)
        for name, policy in inplace.LINKER_MODELS.items():
            if name == MODEL:
                break  # Later successors inherit these flags.
            self.assertFalse(policy.indirect_tail_calls or policy.switch_index_extensions, name)
        self.assertEqual(inplace.DEFAULT_LINKER_MODEL, "armlink5-inline-branchnop-v2")
        self.assertEqual(inplace.DEFAULT_LITERAL_MODEL, "none")


class IndirectTailCallContextTest(unittest.TestCase):
    """Rule T1: an unconditional `bx rN` exit is proven from the frame on every incoming path."""

    def test_restored_frame_bx_is_a_tail_exit_only_under_v21(self):
        words = tail_call_words()
        self.assertEqual(context(words), "consistent")
        for model in inplace.LINKER_MODELS:
            if not inplace.linker_model(model).indirect_tail_calls and inplace.linker_model(model).removed_inline:
                with self.subTest(model=model):
                    self.assertEqual(context(words, model=model), "unresolved_control_flow")

    def test_a_leaf_without_a_frame_may_tail_call(self):
        words = [MOV_R1_7, STORE, LOAD_SLOT, BX_R1]
        self.assertEqual(context(words, site=4), "consistent")

    def test_the_target_register_read_is_still_checked(self):
        # r2 is clobbered by the removed call and never redefined: branching through it is a read.
        self.assertEqual(context(tail_call_words(exit=0xE12FFF12)), "reads_arguments")

    def test_return_address_restored_into_the_target_register_is_a_return(self):
        # The call clobbers lr; the saved return address is popped into r1 itself.
        words = [PUSH_R4_LR, BL, MOV_R1_7, STORE, 0xE8BD0010, 0xE8BD0002, BX_R1]
        self.assertEqual(context(words, site=12, arguments={R0, R1}), "consistent")
        # pop {r1} now restores r4's saved word: neither lr nor r1 holds the return address.
        words = [PUSH_R4_LR, BL, MOV_R1_7, STORE, 0xE8BD0002, 0xE28DD004, BX_R1]
        self.assertEqual(context(words, site=12, arguments={R0, R1}), "unresolved_control_flow")

    def test_every_unproven_exit_stays_unknown(self):
        cases = {
            "conditional bx": {"exit": 0x112FFF11},
            "bx sp": {"exit": 0xE12FFF1D},
            "bx before the epilogue": {"unlocal": None, "vpop": None, "pop": None},
            "bx before the pop": {"pop": None},
            "locals left allocated": {"unlocal": None},
            "vfp frame left": {"vpop": None, "unlocal": 0xE28DD010},  # add sp, #16: depth 0, d8 not restored
            "pop into the wrong registers": {"pop": 0xE8BD0030},  # pop {r4, r5}: r5 gets lr's word
            "callee-saved changed after restore": {"exit": None, "after": 0xE3A04000, "bx": BX_R1},
            "lr changed after restore": {"exit": None, "after": 0xE3A0E000, "bx": BX_R1},
            "saved r4 word overwritten": {"spill": 0xE58D0010},  # str r0, [sp, #16]
            "saved s17 word overwritten": {"spill": 0xE58D000C},  # str r0, [sp, #12]
            "unknown sp change": {"locals": 0xE04DD004, "unlocal": 0xE08DD004},  # sub/add sp, sp, r4
            "lr moved, not saved": {"push": 0xE92D0010, "pop": 0xE8BD0010, "keep": 0xE1A0E004},
        }
        for case, replace in cases.items():
            with self.subTest(case):
                self.assertEqual(context(tail_call_words(**replace)), "unresolved_control_flow")

    def test_bx_lr_is_unchanged_and_plain_moves_carry_the_return_address(self):
        self.assertEqual(context(tail_call_words(exit=BX_LR)), "consistent")
        # mov r12, lr; mov lr, #0; ...; mov lr, r12 restores the entry return address exactly.
        words = [MOV_R1_7, STORE, 0xE1A0C00E, 0xE3A0E000, LOAD_SLOT, 0xE1A0E00C, BX_R1]
        self.assertEqual(context(words, site=4), "consistent")
        del words[5]
        self.assertEqual(context(words, site=4), "unresolved_control_flow")

    def test_every_incoming_path_must_restore_the_frame(self):
        head = tail_call_words(unlocal=None, vpop=None, pop=None, exit=None)
        epilogue = [ADD_SP_8, VPOP_D8, POP_R4_LR, BX_R1]
        branch = BASE + 4 * len(head) + 4
        for target, expected in ((len(head) + 5, "unresolved_control_flow"),  # beq straight to the bx
                                 (len(head) + 2, "consistent")):  # beq to the epilogue: both paths restore
            with self.subTest(expected=expected):
                words = [*head, 0xE3500000, base.JumpTableContextTest.branch(branch, BASE + 4 * target, 0x0), *epilogue]
                self.assertEqual(context(words), expected)
        # An unmodeled SP change on one path is not outvoted by a restored path.
        words = [*head, 0xE3500000, base.JumpTableContextTest.branch(branch, BASE + 4 * (len(head) + 4), 0x0),
                 0xE04DD004, 0xE08DD004, *epilogue]  # sub sp, sp, r4; add sp, sp, r4
        self.assertEqual(context(words), "unresolved_control_flow")

    def test_an_entry_inside_the_frame_cannot_supply_a_fresh_frame(self):
        words = tail_call_words()
        self.assertEqual(context(words, entries={BASE, BASE + 0x20}), "unresolved_control_flow")

    def test_conditional_calls_and_removed_call_sites_clobber_lr(self):
        # A leaf tail call is refused once a (conditional) call may have replaced lr.
        for call in (BL, 0x1B000020):
            with self.subTest(call=call):
                words = [MOV_R1_7, STORE, call, LOAD_SLOT, BX_R1]
                self.assertEqual(context(words, site=4), "unresolved_control_flow")
        words = [MOV_R1_7, STORE, LOAD_SLOT, BX_R1]
        result = inplace.arm_call_abi_context(decode(words), BASE + 4, {R0, R1}, inplace.cs_arm.ARM_CC_AL,
                                              None, {BASE + 4}, {}, bounded_switches=True, indirect_tail_calls=True)
        self.assertEqual(result, "unresolved_control_flow")

    def test_tail_calls_compose_with_modeled_extensions(self):
        words = tail_call_words(spill=SXTH_R5_R0, push=0xE92D4030, pop=0xE8BD4030)  # push/pop {r4, r5, lr}
        self.assertEqual(context(words), "consistent")
        self.assertEqual(context(words, model=PREVIOUS), "unresolved_control_flow")


FRAMED = [PUSH_R4_LR, MOV_R1_7, STORE]  # push {r4, lr}; the removed setter at +8
CMP_R0_0, ADD_SP_8_NE = 0xE3500000, 0x128DD008
BRANCH = base.JumpTableContextTest.branch


class FrameGuardTest(unittest.TestCase):
    """Each T1 frame-proof guard on its own: every negative differs from an accepted shape only in
    the one fact the guard checks, so removing that guard turns it into an accepted exit."""

    def assert_exit(self, words, site, expected):
        self.assertEqual(context(words, site=site), expected)

    def test_sp_must_be_back_at_its_entry_depth(self):
        # A leaf that never releases `sub sp, #8`: r4-r11, s16-s31 and lr are all untouched.
        self.assert_exit([SUB_SP_8, MOV_R1_7, STORE, LOAD_SLOT, BX_R1], 8, "unresolved_control_flow")
        self.assert_exit([SUB_SP_8, MOV_R1_7, STORE, LOAD_SLOT, ADD_SP_8, BX_R1], 8, "consistent")

    def test_single_transfer_writeback_moves_sp(self):
        # str r3, [sp, #-8]! leaves SP 8 below entry; str lr, [sp, #-8]! ... ldr lr, [sp]; add sp, #8 restores.
        self.assert_exit([MOV_R1_7, STORE, 0xE52D3008, LOAD_SLOT, BX_R1], 4, "unresolved_control_flow")
        self.assert_exit([0xE52DE008, MOV_R1_7, STORE, 0xE3A0E000, 0xE59DE000, ADD_SP_8, LOAD_SLOT, BX_R1], 8,
                         "consistent")

    def test_a_join_of_different_sp_depths_is_unproven(self):
        # cmp r0, #0; one arm subtracts 8 from SP; both arms meet at the exit. Either arm order.
        fall_through = [MOV_R1_7, STORE, CMP_R0_0, BRANCH(BASE + 12, BASE + 20, 0x0), SUB_SP_8, LOAD_SLOT, BX_R1]
        taken = [MOV_R1_7, STORE, CMP_R0_0, BRANCH(BASE + 12, BASE + 24, 0x1), SUB_SP_8,
                 BRANCH(BASE + 20, BASE + 28), 0xE320F000, LOAD_SLOT, BX_R1]
        for case, words in (("fall-through", fall_through), ("taken", taken)):
            with self.subTest(case):
                self.assert_exit(words, 4, "unresolved_control_flow")

    def test_conditional_instructions_meet_executed_and_skipped_states(self):
        for case, words, conditional, unconditional in (
                ("popne", [*FRAMED, LOAD_SLOT, CMP_R0_0, 0x18BD4010, BX_R1], 5, POP_R4_LR),
                ("addne sp", [SUB_SP_8, MOV_R1_7, STORE, LOAD_SLOT, CMP_R0_0, ADD_SP_8_NE, BX_R1], 5, ADD_SP_8)):
            with self.subTest(case):
                self.assert_exit(words, 8, "unresolved_control_flow")
                words[conditional] = unconditional
                self.assert_exit(words, 8, "consistent")

    def test_saved_words_must_survive_every_joining_path(self):
        # One arm overwrites the saved r4 word; r4 itself is overwritten after the join, so only the
        # pop could restore it.
        branch = [*FRAMED, CMP_R0_0, BRANCH(BASE + 16, BASE + 24, 0x1), 0xE58D0000, 0xE3A04000, LOAD_SLOT,
                  POP_R4_LR, BX_R1]
        conditional = [*FRAMED, CMP_R0_0, 0x158D0000, 0xE3A04000, LOAD_SLOT, POP_R4_LR, BX_R1]  # strne r0, [sp]
        for case, words in (("branch", branch), ("conditional store", conditional)):
            with self.subTest(case):
                self.assert_exit(words, 8, "unresolved_control_flow")
        self.assert_exit([*FRAMED, CMP_R0_0, 0xE3A04000, LOAD_SLOT, POP_R4_LR, BX_R1], 8, "consistent")

    def test_stack_words_below_sp_are_lost(self):
        # After the pop, ldr r4, [sp, #-8] re-reads r4's old saved word, which is below SP.
        self.assert_exit([*FRAMED, LOAD_SLOT, POP_R4_LR, 0xE3A04000, 0xE51D4008, BX_R1], 8,
                         "unresolved_control_flow")
        self.assert_exit([*FRAMED, LOAD_SLOT, 0xE3A04000, 0xE59D4000, POP_R4_LR, BX_R1], 8, "consistent")

    def test_every_store_overlapping_a_saved_word_invalidates_it(self):
        for case, store in (("strb aligned", 0xE5CD0000), ("strb misaligned", 0xE5CD0001),
                            ("strh straddling", 0xE1CD00B3), ("str misaligned", 0xE58D0002),
                            ("strd", 0xE1CD00F0), ("register offset", 0xE78D0004)):
            with self.subTest(case):
                self.assert_exit([*FRAMED, store, LOAD_SLOT, POP_R4_LR, BX_R1], 8, "unresolved_control_flow")
        # The same byte store into a local word below the saved words keeps them.
        self.assert_exit([PUSH_R4_LR, SUB_SP_8, MOV_R1_7, STORE, 0xE5CD0007, LOAD_SLOT, ADD_SP_8, POP_R4_LR, BX_R1],
                         12, "consistent")

    def test_both_readings_of_a_vfp_destination_are_written(self):
        # vadd.f32 s17, s0, s0 (D=1): only the single-precision reading names s17.
        self.assert_exit([MOV_R1_7, STORE, 0xEE708A00, LOAD_SLOT, BX_R1], 4, "unresolved_control_flow")
        # vadd.f64 d8, d8, d0 writes s16 and s17; restoring only s16 from its saved word is not enough.
        words = [VPUSH_D8, MOV_R1_7, STORE, 0xEE388B00, 0xED9D8A00, LOAD_SLOT, ADD_SP_8, BX_R1]
        self.assert_exit(words, 8, "unresolved_control_flow")
        words[4] = VPOP_D8
        del words[6]
        self.assert_exit(words, 8, "consistent")

    def test_vfp_writes_through_other_bases_and_core_transfers_clear_s16_s31(self):
        for case, word in (("vldr s17, [r0]", 0xEDD08A00), ("vldmia r0, {d8}", 0xEC908B02),
                           ("vmov s17, r0", 0xEE080A90), ("vmov d8, r0, r4", 0xEC440B18)):
            with self.subTest(case):
                self.assert_exit([MOV_R1_7, STORE, word, LOAD_SLOT, BX_R1], 4, "unresolved_control_flow")

    def test_calls_clobber_the_caller_saved_vfp_registers(self):
        # s16's saved word travels through s0 (vldr s0, [sp]; vstr s0, [sp]) and back into s16 by the
        # vpop. Without a call s0 still holds it; across a BL it does not.
        words = [PUSH_R4_LR, VPUSH_D8, 0xED9D0A00, BL, 0xED8D0A00, MOV_R1_7, STORE, LOAD_SLOT, VPOP_D8,
                 POP_R4_LR, BX_R1]
        self.assert_exit(words, 24, "unresolved_control_flow")
        del words[3]
        self.assert_exit(words, 20, "consistent")

    def test_loads_from_other_bases_clear_their_destinations(self):
        # ldm r0, {r4, lr} after the pop: neither register holds its entry value any more.
        self.assert_exit([*FRAMED, LOAD_SLOT, POP_R4_LR, 0xE8904010, BX_R1], 8, "unresolved_control_flow")

    def test_only_an_unshifted_mov_copies_a_value(self):
        # mov r12, r4; mov r4, #0; mov r4, r12 restores r4; with `lsl #1` it does not.
        words = [MOV_R1_7, STORE, 0xE1A0C004, 0xE3A04000, 0xE1A0400C, LOAD_SLOT, BX_R1]
        self.assert_exit(words, 4, "consistent")
        words[4] = 0xE1A0408C
        self.assert_exit(words, 4, "unresolved_control_flow")


class PcDerivedTargetTest(unittest.TestCase):
    """T1 refuses an exit whose target register may hold a PC-derived (in-function) address."""

    def test_pc_arithmetic_and_its_copies_are_refused(self):
        tail = [0xE5911000, BX_LR]  # code after the exit that a PC-derived target could reach
        for case, words in (("add r1, pc, #0", [MOV_R1_7, STORE, 0xE28F1000, BX_R1, *tail]),
                            ("sub r3, pc, #4", [MOV_R1_7, STORE, 0xE24F3004, 0xE12FFF13, *tail]),
                            ("copied by mov", [MOV_R1_7, STORE, 0xE28F3000, 0xE1A01003, BX_R1, *tail]),
                            ("one path only", [MOV_R1_7, STORE, CMP_R0_0, LOAD_SLOT, 0x028F1000, BX_R1, *tail])):
            with self.subTest(case):
                self.assertEqual(context(words, site=4), "unresolved_control_flow")
        # A later load replaces the PC-derived value with an ordinary pointer.
        self.assertEqual(context([MOV_R1_7, STORE, 0xE28F1000, LOAD_SLOT, BX_R1, *tail], site=4), "consistent")

    def test_a_literal_inside_this_callers_code_is_refused(self):
        # Forward: ldr r1, [pc, #4] at +8 loads the pool word at +0x14. Backward: b skips the pool
        # word at +0xc and ldr r1, [pc, #-12] at +0x10 loads it. A target outside the caller is an
        # ordinary tail call.
        forward = [MOV_R1_7, STORE, 0xE59F1004, BX_R1, BX_LR], BASE + 0x14, BASE + 0x10
        backward = [MOV_R1_7, STORE, 0xEA000000, 0, 0xE51F100C, BX_R1, BX_LR], BASE + 0xC, BASE + 0x18
        for case, (words, literal, inside) in (("forward", forward), ("backward", backward)):
            instructions = {address: insn for address, insn in decode(words).items() if address != literal}
            for target, expected in ((inside, "unresolved_control_flow"), (BASE + 0x1000, "consistent")):
                with self.subTest(case, target=target):
                    result = inplace.arm_call_abi_context(
                        instructions, BASE + 4, {R0, R1}, inplace.cs_arm.ARM_CC_AL, None, None, {literal: target},
                        bounded_switches=True, indirect_tail_calls=True, switch_index_extensions=True)
                    self.assertEqual(result, expected)


class IndirectTailCallLinkTest(unittest.TestCase):
    """Public consumer: the removed setter before a virtual tail call links only under v21."""

    def fixture(self, words):
        original = struct.pack(f"<{len(words)}I", *words)
        candidate = bytearray(original)
        struct.pack_into("<I", candidate, SITE, 0xEBFFFFFE)
        helper_body = struct.pack("<2I", STORE, BX_LR)
        caller = inplace.Symbol("func_00100000", 0, len(original), "STT_FUNC", "STB_GLOBAL", 1)
        helper = inplace.Symbol("set_field18", 0, len(helper_body), "STT_FUNC", "STB_GLOBAL", 2)
        obj = inplace.ObjectFile.__new__(inplace.ObjectFile)
        obj.symbols = [caller, helper]
        obj.sections = {
            1: inplace.Section(1, "i.caller", bytes(candidate), len(candidate), False, True, False,
                               [inplace.Reloc(SITE, inplace.R_ARM_CALL, helper)], [(0, "$a")], align=4),
            2: inplace.Section(2, "i.set_field18", helper_body, len(helper_body), False, True, False,
                               mapping=[(0, "$a")], align=4),
        }
        catalogue = {BASE: {"address": BASE, "size": len(original), "isa": "arm",
                            "code_ranges": [[BASE, BASE + len(original)]], "pools": []}}
        memory = base.Memory()
        memory.write(BASE, original)
        return SimpleNamespace(object=parsed(obj), memory=memory, catalogue=catalogue, original=original)

    def linker(self, fixture, model):
        return inplace.InPlaceLinker(fixture.memory, fixture.catalogue, inplace.Resolver(fixture.catalogue),
                                     (0x200000, 0x201000), model)

    def test_only_v21_removes_the_setter_before_a_frame_restored_tail_call(self):
        fixture = self.fixture(tail_call_words())
        linker = self.linker(fixture, MODEL)
        linked = linker.link(fixture.object)
        self.assertEqual(set(linked), {1})
        self.assertEqual(linked[1][1], fixture.original)
        self.assertEqual([(row.rule, row.target) for row in linker.rewrites], [("inline_insn", None)])
        self.assertEqual([row["section"] for row in linker.removed_callees], ["i.set_field18"])
        for model, policy in inplace.LINKER_MODELS.items():
            if not policy.indirect_tail_calls:
                refused = self.fixture(tail_call_words())
                with self.subTest(model=model), self.assertRaisesRegex(
                        inplace.LinkError, "still referenced" if policy.removed_inline else "unresolved symbol"):
                    self.linker(refused, model).link(refused.object)

    def test_v21_still_refuses_an_unrestored_exit(self):
        fixture = self.fixture(tail_call_words(pop=None))
        linker = self.linker(fixture, MODEL)
        with self.assertRaisesRegex(inplace.LinkError, "still referenced"):
            linker.link(fixture.object)
        self.assertEqual(linker.rewrites, [])
        self.assertEqual(linker.removed_callees, [])


class SwitchIndexExtensionTest(unittest.TestCase):
    """Rule T2: SXTB/SXTH/UXTB/UXTH are modeled, and preserve a switch index only within range."""

    EXTENSIONS = {"sxtb": (0xE6AF0070, 0x7F), "sxth": (0xE6BF0070, 0x7FFF),
                  "uxtb": (0xE6EF0070, 0xFF), "uxth": (0xE6FF0070, 0xFFFF)}

    def insn(self, word):
        return next(inplace._ARM.disasm(struct.pack("<I", word), BASE, 1))

    def test_effects_are_modeled_only_when_selected(self):
        for name, (encoding, _) in self.EXTENSIONS.items():
            with self.subTest(name):
                insn = self.insn(encoding | 0xE0005000)  # ?xt? r5, r0
                opaque = SimpleNamespace(id=insn.id, bytes=insn.bytes)
                self.assertIsNone(inplace._arm_switch_effects(opaque))
                self.assertEqual(inplace._arm_call_flow(opaque, bounded_switches=True), "unknown")
                self.assertEqual(inplace._arm_switch_effects(opaque, True), (frozenset({inplace.cs_arm.ARM_REG_R5}), False))
                self.assertEqual(inplace._arm_call_flow(opaque, bounded_switches=True, extensions=True), "other")
                self.assertTrue(inplace._arm_may_change(opaque, inplace.cs_arm.ARM_REG_R5, True))
                self.assertFalse(inplace._arm_may_change(opaque, inplace.cs_arm.ARM_REG_R2, True))
                for invalid in (0xE000F000, 0xE000500F, 0xE0005300, 0xF0005000):  # rd=pc, rm=pc, bits 9:8, cond 15
                    candidate = next(inplace._ARM.disasm(struct.pack("<I", encoding | invalid), BASE, 1), None)
                    if candidate is not None:
                        self.assertIsNone(inplace._arm_switch_effects(candidate, True), hex(encoding | invalid))
        accumulate = self.insn(0xE6B35070)  # sxtah r5, r3, r0: a different, unmodeled class
        self.assertIsNone(inplace._arm_switch_effects(accumulate, True))

    def test_no_other_decoder_class_is_admitted_by_the_extension_policy(self):
        classes = {value for name, value in vars(inplace.cs_arm).items()
                   if name.startswith("ARM_INS_") and isinstance(value, int)}
        self.assertEqual(set(inplace._ARM_SWITCH_EXTENSIONS) & inplace._ARM_SWITCH_MODELED_IDS, set())
        for instruction_id in classes - inplace._ARM_SWITCH_MODELED_IDS - set(inplace._ARM_SWITCH_EXTENSIONS):
            with self.subTest(instruction_id=instruction_id):
                self.assertIsNone(inplace._arm_switch_effects(SimpleNamespace(id=instruction_id), True))

    def guard(self, compare, extension, writer, extensions=True):
        words = [compare, *(extension if isinstance(extension, tuple) else (extension,)), writer]
        instructions = decode(words)
        flows = {address: inplace._arm_call_flow(insn, bounded_switches=True, extensions=extensions)
                 for address, insn in instructions.items()}
        return inplace._arm_switch_guard(instructions, flows, BASE + 4 * (len(words) - 1), 2, extensions)

    def test_an_index_extension_preserves_the_bound_only_inside_its_identity_range(self):
        ldrlo, ldrls = 0x379FF102, 0x979FF102
        # cmp r2, #limit + 1 (LO) and cmp r2, #limit (LS, when encodable) admit indexes 0..limit.
        compares = {"sxtb": (0x80, 0x7F, 0xE3520080, 0xE352007F), "uxtb": (0x100, 0xFF, 0xE3520C01, 0xE35200FF),
                    "sxth": (0x8000, None, 0xE3520C80, None), "uxth": (0x10000, None, 0xE3520801, None)}
        for name, (encoding, _) in self.EXTENSIONS.items():
            extension = encoding | 0xE0002002  # ?xt? r2, r2
            lo_value, ls_value, lo_compare, ls_compare = compares[name]
            with self.subTest(name):
                self.assertEqual(self.guard(lo_compare, extension, ldrlo), (BASE, lo_value))
                self.assertIsNone(self.guard(lo_compare, extension, ldrls))  # LS admits limit + 1
                self.assertIsNone(self.guard(lo_compare, extension, ldrlo, extensions=False))
                if ls_compare is not None:
                    self.assertEqual(self.guard(ls_compare, extension, ldrls), (BASE, ls_value))
                self.assertEqual(self.guard(0xE3520003, extension, ldrlo), (BASE, 3))

    def test_other_extensions_of_the_index_are_ordinary_writes(self):
        for case, word in (("rotated", 0xE6EF2472), ("conditional", 0x16EF2072), ("other source", 0xE6EF2073)):
            with self.subTest(case):
                self.assertIsNone(self.guard(0xE3520003, word, 0x379FF102))
        self.assertEqual(self.guard(0xE3520003, SXTH_R5_R0, 0x379FF102), (BASE, 3))  # not the index

    def test_chained_index_extensions_take_the_narrowest_identity_range(self):
        # uxtb r2, r2 and sxtb r2, r2 in either order: indexes 0..0xFF fit UXTB but not SXTB.
        for window in ((0xE6EF2072, 0xE6AF2072), (0xE6AF2072, 0xE6EF2072)):
            with self.subTest(window=window):
                self.assertIsNone(self.guard(0xE3520C01, window, 0x379FF102))  # cmp r2, #0x100; ldrlo
                self.assertEqual(self.guard(0xE3520080, window, 0x379FF102), (BASE, 0x80))

    def test_bounded_tables_recover_with_extensions_only_under_v21(self):
        jump = base.JumpTableContextTest()
        for form in ("words", "branches"):
            for window in ((jump.MOV_R4_R0, SXTH_R5_R0), (jump.MOV_R4_R0, 0xE6EF2072)):  # sxth r5, r0 / uxtb r2, r2
                with self.subTest(form=form, window=window):
                    caller = jump.caller(form, window=window)
                    instructions, pool_words = jump.decode(caller)
                    for model, expected in ((MODEL, "consistent"), (PREVIOUS, "unresolved_control_flow")):
                        policy = inplace.linker_model(model)
                        self.assertEqual(inplace.arm_call_abi_context(
                            instructions, BASE + caller.site, jump.ARGUMENTS, inplace.cs_arm.ARM_CC_AL, None, None,
                            pool_words, bounded_switches=True, indirect_tail_calls=policy.indirect_tail_calls,
                            switch_index_extensions=policy.switch_index_extensions), expected, model)

    def test_an_owner_wide_unmodeled_class_still_refuses_every_table(self):
        jump = base.JumpTableContextTest()
        caller = jump.caller(window=(jump.MOV_R4_R0, 0xE6B35070))  # sxtah stays unmodeled
        instructions, pool_words = jump.decode(caller)
        self.assertEqual(inplace.arm_call_abi_context(
            instructions, BASE + caller.site, jump.ARGUMENTS, inplace.cs_arm.ARM_CC_AL, None, None, pool_words,
            bounded_switches=True, indirect_tail_calls=True, switch_index_extensions=True), "unresolved_control_flow")

    def test_public_consumer_links_an_extended_index_table_only_under_v21(self):
        model_test = base.BoundedSwitchModelTest()
        for form in ("words", "branches"):
            with self.subTest(form=form):
                fixture = model_test.fixture(form, window=(0xE6EF2072,))  # uxtb r2, r2 under cmp r2, #3; LO
                fixture.object = parsed(fixture.object)
                linker = model_test.linker(fixture, MODEL)
                linked = linker.link(fixture.object)
                self.assertEqual(linked[1][1], fixture.original)
                self.assertEqual([(row.rule, row.target) for row in linker.rewrites], [("inline_insn", None)])
                for model, policy in inplace.LINKER_MODELS.items():
                    if not policy.switch_index_extensions and policy.removed_inline:
                        refused = model_test.fixture(form, window=(0xE6EF2072,))
                        refused.object = parsed(refused.object)
                        model_test.assert_refused(refused, model)


if __name__ == "__main__":
    unittest.main()
